#include "inference_worker.h"
#include <cmath>
#include <iostream>
#include <limits>
namespace {
size_t dtype_bytes(bsnn_tensor_dtype t) {
  switch (t) {
    case BSNN_TENSOR_INT8:
    case BSNN_TENSOR_UINT8: return 1;
    case BSNN_TENSOR_INT16:
    case BSNN_TENSOR_UINT16: return 2;
    default: return 0;
  }
}
template <typename Dst>
Dst saturate(int32_t v) {
  const int32_t lo = std::numeric_limits<Dst>::min();
  const int32_t hi = std::numeric_limits<Dst>::max();
  return static_cast<Dst>(v < lo ? lo : (v > hi ? hi : v));
}
// dst = clamp(floor(src * src_scale / dst_scale + 0.5)); a power-of-two ratio >= 1 becomes
// an arithmetic shift with rounding, which is exact and matches the Python demo.
template <typename Src, typename Dst>
void requant(const Src* src, Dst* dst, size_t n, float src_scale, float dst_scale) {
  const float ratio = src_scale / dst_scale;
  const float inv = dst_scale / src_scale;
  const int shift = static_cast<int>(std::lround(std::log2(inv)));
  if (std::fabs(ratio - 1.0f) < 1e-12f) {
    for (size_t i = 0; i < n; ++i) dst[i] = saturate<Dst>(src[i]);
  } else if (shift > 0 && std::fabs(std::ldexp(1.0f, shift) - inv) < 1e-6f * inv) {
    const int32_t half = 1 << (shift - 1);
    for (size_t i = 0; i < n; ++i) dst[i] = saturate<Dst>((static_cast<int32_t>(src[i]) + half) >> shift);
  } else {
    for (size_t i = 0; i < n; ++i)
      dst[i] = saturate<Dst>(static_cast<int32_t>(std::floor(src[i] * ratio + 0.5f)));
  }
}
}  // namespace
InferenceWorker::InferenceWorker(const std::string& model_path, const std::string& part2_path)
    : model_(std::make_unique<BsnnModel>(model_path, Yolo26ObbProcessor::kInputBytes, !part2_path.empty())) {
  if (part2_path.empty()) {
    if (!model_->valid()) return;
  } else {
    if (!model_->loaded()) return;
    part2_ = std::make_unique<BsnnModel>(part2_path, 0, true);
    if (!part2_->loaded()) return;
    // 两段串行执行：共享同一块最大尺寸的 NPU 内部激活缓冲，避免超出 A1000 928 MiB CMA
    const size_t shared_bytes = std::max(model_->internal_size(), part2_->internal_size());
    BSNN_MEM base = model_->create_internal(shared_bytes);
    if (!base || !part2_->attach_internal(base) || !link_parts()) return;
  }
  const BsnnModel& h = head();
  const int anchors = Yolo26ObbProcessor::kAnchors;
  if (h.num_outputs() < 3 || box_pitch() < 4 || class_pitch() < Yolo26ObbProcessor::kClasses ||
      angle_pitch() < 1 || h.output_elems(0) % anchors || h.output_elems(1) % anchors ||
      h.output_elems(2) % anchors) {
    std::cerr << "unexpected output sizes (anchors=" << anchors << ")" << std::endl;
    return;
  }
  valid_ = true;
}
bool InferenceWorker::link_parts() {
  for (int dst = 0; dst < part2_->num_inputs(); ++dst) {
    const auto& in = part2_->input_attr(dst);
    Link link;
    link.dst = dst;
    for (int src = 0; src < model_->num_outputs(); ++src) {
      const auto& out = model_->output_attr(src);
      if (in.tensor_name && out.tensor_name && std::string(in.tensor_name) == out.tensor_name)
        link.src = src;
    }
    if (link.src < 0) {
      std::cerr << "part2 input " << (in.tensor_name ? in.tensor_name : "?")
                << " has no matching part1 output" << std::endl;
      return false;
    }
    const auto& out = model_->output_attr(link.src);
    const size_t sb = dtype_bytes(out.dtype), db = dtype_bytes(in.dtype);
    if (!sb || !db || out.size / sb != in.size / db || out.dorder != in.dorder) {
      std::cerr << "part1/part2 tensor " << in.tensor_name << " layout mismatch" << std::endl;
      return false;
    }
    links_.push_back(link);
  }
  return true;
}
bool InferenceWorker::transfer(const Link& link) {
  const auto& out = model_->output_attr(link.src);
  const auto& in = part2_->input_attr(link.dst);
  const size_t n = in.size / dtype_bytes(in.dtype);
  const float ss = model_->output_scale(link.src), ds = part2_->input_scale(link.dst);
  const void* s = model_->output_ptr(link.src);
  void* d = part2_->input_ptr(link.dst);
  const bool s16 = dtype_bytes(out.dtype) == 2, d16 = dtype_bytes(in.dtype) == 2;
  if (!s16 && !d16) requant(static_cast<const int8_t*>(s), static_cast<int8_t*>(d), n, ss, ds);
  else if (s16 && !d16) requant(static_cast<const int16_t*>(s), static_cast<int8_t*>(d), n, ss, ds);
  else if (!s16 && d16) requant(static_cast<const int8_t*>(s), static_cast<int16_t*>(d), n, ss, ds);
  else requant(static_cast<const int16_t*>(s), static_cast<int16_t*>(d), n, ss, ds);
  return true;
}
bool InferenceWorker::valid() const { return valid_; }
bool InferenceWorker::run(const std::vector<uint8_t>& input, InferenceOutput& output) {
  if (!valid() || input.size() != Yolo26ObbProcessor::kInputBytes) return false;
  if (!model_->set_input(input) || !model_->run()) return false;
  if (part2_) {
    for (const auto& link : links_)
      if (!transfer(link)) return false;
    if (!part2_->run()) return false;
  }
  const BsnnModel& h = head();
  return h.copy_output(0, output.box) && h.copy_output(1, output.logits) &&
         h.copy_output(2, output.angle);
}
int InferenceWorker::box_pitch() const {
  return static_cast<int>(head().output_elems(0) / Yolo26ObbProcessor::kAnchors);
}
int InferenceWorker::class_pitch() const {
  return static_cast<int>(head().output_elems(1) / Yolo26ObbProcessor::kAnchors);
}
int InferenceWorker::angle_pitch() const {
  return static_cast<int>(head().output_elems(2) / Yolo26ObbProcessor::kAnchors);
}
float InferenceWorker::box_scale() const { return head().box_scale(); }
float InferenceWorker::class_scale() const { return head().class_scale(); }
float InferenceWorker::angle_scale() const { return head().angle_scale(); }
