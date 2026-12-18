#include <opencv2/opencv.hpp>
#include <bsnn.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#pragma once
// BSNN wrapper for one YOLO26-OBB package. A single package has 1 input (uint8 WHD) and
// 3 INT16 outputs (box_dist, class_logits, angle). The 2-part split packages
// (yolo26l/x-obb-part1/-part2) use the same class: part1 has 1 input and 3 feature outputs
// (p3/p4/p5), part2 has 3 feature inputs and the 3 head outputs. Buffers are sized from the
// runtime tensor attributes so padded pitches (e.g. 16 int16 per anchor) are handled
// transparently.
class BsnnModel {
 public:
  // min_input0_bytes: lower bound for the size of input 0 (0 = use the tensor size).
  // defer_internal: 若为 true，则暂不分配内部激活缓冲，待外部通过 create_internal/attach_internal 共享。
  BsnnModel(const std::string& meta_path, size_t min_input0_bytes, bool defer_internal = false) {
    if (!check(bsnn_init(&ctx_, meta_path.c_str(),
                         BSNN_FLAG_ENABLE_BUFFER_OUTSIDE,
                         0, BSNN_CORE_MASK_AUTO), "bsnn_init")) return;
    int inputs = 0, outputs = 0;
    if (!check(bsnn_query(ctx_, BSNN_QUERY_MODEL_INPUTS_NUMS, &inputs,
                          sizeof(inputs)), "query inputs") ||
        !check(bsnn_query(ctx_, BSNN_QUERY_MODEL_OUTPUTS_NUMS, &outputs,
                          sizeof(outputs)), "query outputs") ||
        inputs < 1 || outputs < 1) {
      std::cerr << "unexpected tensor count: " << inputs << ", " << outputs << std::endl;
      return;
    }
    input_attrs_.resize(inputs);
    output_attrs_.resize(outputs);
    if (!check(bsnn_query(ctx_, BSNN_QUERY_MODEL_INPUTS_ATTR,
                          input_attrs_.data(),
                          input_attrs_.size() * sizeof(bsnn_tensor_attr)),
               "query input attr") ||
        !check(bsnn_query(ctx_, BSNN_QUERY_MODEL_OUTPUTS_ATTR,
                          output_attrs_.data(),
                          output_attrs_.size() * sizeof(bsnn_tensor_attr)),
               "query output attr")) return;
    if (!check(bsnn_query(ctx_, BSNN_QUERY_MODEL_INTERNAL_SIZE,
                          &internal_size_, sizeof(internal_size_)),
               "query internal size") || internal_size_ == 0) return;
    in_mem_.assign(inputs, nullptr);
    for (int i = 0; i < inputs; ++i) {
      size_t bytes = input_attrs_[i].size;
      if (i == 0) bytes = std::max(bytes, min_input0_bytes);
      in_mem_[i] = bsnn_mem_create(ctx_, bytes);
      if (!in_mem_[i] || !check(bsnn_set_input_mem(ctx_, i, 0, in_mem_[i]), "set input")) return;
    }
    out_mem_.assign(outputs, nullptr);
    for (int i = 0; i < outputs; ++i) {
      out_mem_[i] = bsnn_mem_create(ctx_, output_attrs_[i].size);
      if (!out_mem_[i] || !check(bsnn_set_output_mem(ctx_, i, 0, out_mem_[i]), "set output")) return;
    }
    loaded_ = true;
    if (!defer_internal) create_internal(internal_size_);
  }
  size_t internal_size() const { return internal_size_; }
  bool loaded() const { return loaded_; }
  BSNN_MEM create_internal(size_t size) {
    if (!loaded_) return nullptr;
    internal_mem_ = bsnn_mem_create(ctx_, size);
    if (!internal_mem_ || !check(bsnn_set_internal_mem(ctx_, 0, internal_mem_), "set internal mem"))
      return nullptr;
    data_unit_ = bsnn_get_dataunit(ctx_);
    if (!data_unit_) {
      std::cerr << "get BSNN data unit failed" << std::endl;
      return nullptr;
    }
    initialized_ = true;
    return internal_mem_;
  }
  bool attach_internal(BSNN_MEM base) {
    if (!loaded_ || !base) return false;
    internal_mem_ = bsnn_mem_create_from_mem(ctx_, base, 0, internal_size_);
    if (!internal_mem_ || !check(bsnn_set_internal_mem(ctx_, 0, internal_mem_), "set internal mem"))
      return false;
    data_unit_ = bsnn_get_dataunit(ctx_);
    if (!data_unit_) {
      std::cerr << "get BSNN data unit failed" << std::endl;
      return false;
    }
    initialized_ = true;
    return true;
  }
  ~BsnnModel() {
    if (data_unit_) bsnn_put_dataunit(ctx_, data_unit_);
    for (auto& mem : in_mem_)
      if (mem) bsnn_mem_destroy(ctx_, mem);
    for (auto& mem : out_mem_)
      if (mem) bsnn_mem_destroy(ctx_, mem);
    if (internal_mem_) bsnn_mem_destroy(ctx_, internal_mem_);
    if (ctx_) bsnn_deinit(ctx_);
  }
  BsnnModel(const BsnnModel&) = delete;
  BsnnModel& operator=(const BsnnModel&) = delete;
  bool valid() const { return initialized_; }
  int num_inputs() const { return static_cast<int>(input_attrs_.size()); }
  int num_outputs() const { return static_cast<int>(output_attrs_.size()); }
  const bsnn_tensor_attr& input_attr(int index) const { return input_attrs_[index]; }
  const bsnn_tensor_attr& output_attr(int index) const { return output_attrs_[index]; }
  void* input_ptr(int index) const { return in_mem_[index]->va; }
  const void* output_ptr(int index) const { return out_mem_[index]->va; }
  // Number of int16 elements of output |index| (including pitch padding).
  size_t output_elems(int index) const { return output_attrs_[index].size / sizeof(int16_t); }
  bool set_input(const std::vector<uint8_t>& input) {
    if (!initialized_ || input.size() > in_mem_[0]->size) return false;
    std::memcpy(in_mem_[0]->va, input.data(), input.size());
    return true;
  }
  bool copy_output(int index, std::vector<int16_t>& dst) const {
    if (!initialized_ || index >= num_outputs()) return false;
    dst.resize(output_elems(index));
    std::memcpy(dst.data(), out_mem_[index]->va, dst.size() * sizeof(int16_t));
    return true;
  }
  float input_scale(int index) const { return attr_scale(input_attrs_[index], 1.0f); }
  float output_scale(int index, float fallback = 1.0f) const {
    if (index >= num_outputs()) return fallback;
    return attr_scale(output_attrs_[index], fallback);
  }
  float box_scale() const { return output_scale(0, 1.0f / 2048.0f); }
  float class_scale() const { return output_scale(1, 1.0f / 512.0f); }
  float angle_scale() const { return output_scale(2, 1.0f / 16384.0f); }
  bool run() {
    if (!initialized_) return false;
    for (auto& mem : in_mem_)
      if (!check(bsnn_mem_sync(ctx_, mem, BSNN_MEM_SYNC_TO_DEVICE), "sync input")) return false;
    bsnn_infer infer{};
    infer.timeout_ms = 5000;
    infer.dataunit = data_unit_;
    if (!check(bsnn_run(ctx_, &infer), "bsnn_run") ||
        !check(bsnn_wait(ctx_, &infer), "bsnn_wait")) return false;
    for (auto& mem : out_mem_)
      if (!check(bsnn_mem_sync(ctx_, mem, BSNN_MEM_SYNC_FROM_DEVICE), "sync output")) return false;
    return true;
  }
 private:
  bool check(BSNN_RET ret, const char* name) const {
    if (ret != BSNN_SUCCESS) {
      std::cerr << name << " failed: " << ret << std::endl;
      return false;
    }
    return true;
  }
  static float attr_scale(const bsnn_tensor_attr& attr, float fallback) {
    if (!attr.quant || !attr.quant->quantized || attr.quant->channel_count <= 0) return fallback;
    return attr.quant->quant_infos[0].scale;
  }
  BSNN_CTX ctx_ = nullptr;
  BSNN_DATAUNIT data_unit_ = nullptr;
  std::vector<BSNN_MEM> in_mem_;
  std::vector<BSNN_MEM> out_mem_;
  BSNN_MEM internal_mem_ = nullptr;
  size_t internal_size_ = 0;
  std::vector<bsnn_tensor_attr> input_attrs_;
  std::vector<bsnn_tensor_attr> output_attrs_;
  bool loaded_ = false;
  bool initialized_ = false;
};
