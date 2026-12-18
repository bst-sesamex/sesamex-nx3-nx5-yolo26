#include "inference_worker.h"
#include <algorithm>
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

// dst = clamp(floor(src * src_scale / dst_scale + 0.5)); a power-of-two ratio <= 1 becomes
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

InferenceWorker::InferenceWorker(const std::string& model_path, bool dwh16,
                                 const std::string& part2_path)
    : input_bytes_(dwh16 ? Yolo26mProcessor::kSize * Yolo26mProcessor::kSize * 16
                         : Yolo26mProcessor::kInputBytes),
      model_(std::make_unique<BsnnModel>(model_path, input_bytes_)) {
  if (!model_->valid()) return;
  if (!part2_path.empty()) {
    part2_ = std::make_unique<BsnnModel>(part2_path, 0);
    if (!part2_->valid() || !link_parts()) return;
  }
  // The decoder reads box_dist with 16 int16 per anchor and class_logits with 80 per anchor.
  const BsnnModel& h = head();
  const size_t anchors = Yolo26mProcessor::kAnchors;
  if (h.num_outputs() < 2 || h.output_elems(0) < 16 * anchors ||
      h.output_elems(1) < Yolo26mProcessor::kClasses * anchors) {
    std::cerr << "unexpected output sizes: " << (h.num_outputs() > 0 ? h.output_elems(0) : 0)
              << ", " << (h.num_outputs() > 1 ? h.output_elems(1) : 0) << std::endl;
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

void InferenceWorker::transfer(const Link& link) {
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
}

bool InferenceWorker::valid() const {
  return valid_;
}

bool InferenceWorker::run(const std::vector<uint8_t>& input,
                          InferenceOutput& output) {
  if (!valid() || input.size() != input_bytes_) return false;
  if (!model_->set_input(input) || !model_->run()) return false;
  if (part2_) {
    for (const auto& link : links_) transfer(link);
    if (!part2_->run()) return false;
  }
  const BsnnModel& h = head();
  output.box.resize(h.output_elems(0));
  output.logits.resize(h.output_elems(1));
  return h.copy_output(0, output.box) && h.copy_output(1, output.logits);
}

float InferenceWorker::box_scale() const {
  return head().box_scale();
}

float InferenceWorker::class_scale() const {
  return head().class_scale();
}
