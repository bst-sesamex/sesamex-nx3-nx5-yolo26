#pragma once
#include <bsnn.h>
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

class BsnnModel {
 public:
  BsnnModel(const std::string& meta_path, size_t input_bytes) {
    if (!check(bsnn_init(&ctx_, meta_path.c_str(),
                         BSNN_FLAG_ENABLE_BUFFER_OUTSIDE,
                         0, BSNN_CORE_MASK_AUTO), "bsnn_init")) return;
    int inputs = 0, outputs = 0;
    if (!check(bsnn_query(ctx_, BSNN_QUERY_MODEL_INPUTS_NUMS, &inputs,
                          sizeof(inputs)), "query inputs") ||
        !check(bsnn_query(ctx_, BSNN_QUERY_MODEL_OUTPUTS_NUMS, &outputs,
                          sizeof(outputs)), "query outputs") ||
        inputs != 1 || outputs < 3) {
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
    size_t internal_size = 0;
    if (!check(bsnn_query(ctx_, BSNN_QUERY_MODEL_INTERNAL_SIZE,
                          &internal_size, sizeof(internal_size)),
               "query internal size") || internal_size == 0) return;
    internal_mem_ = bsnn_mem_create(ctx_, internal_size);
    if (!internal_mem_ ||
        !check(bsnn_set_internal_mem(ctx_, 0, internal_mem_),
               "set internal mem")) return;

    if (input_attrs_[0].size > input_bytes) {
      std::cerr << "input buffer too small: " << input_bytes << "/" << input_attrs_[0].size << std::endl;
      return;
    }
    input_mem_ = bsnn_mem_create(ctx_, input_bytes);
    box_mem_ = bsnn_mem_create(ctx_, output_attrs_[0].size);
    cls_mem_ = bsnn_mem_create(ctx_, output_attrs_[1].size);
    kpts_mem_ = bsnn_mem_create(ctx_, output_attrs_[2].size);
    if (!input_mem_ || !box_mem_ || !cls_mem_ || !kpts_mem_) {
      std::cerr << "create BSNN memory failed" << std::endl;
      return;
    }
    if (!check(bsnn_set_input_mem(ctx_, 0, 0, input_mem_), "set input") ||
        !check(bsnn_set_output_mem(ctx_, 0, 0, box_mem_), "set box output") ||
        !check(bsnn_set_output_mem(ctx_, 1, 0, cls_mem_), "set class output") ||
        !check(bsnn_set_output_mem(ctx_, 2, 0, kpts_mem_), "set kpts output")) return;
    input_ = static_cast<uint8_t*>(input_mem_->va);
    box_ = static_cast<int16_t*>(box_mem_->va);
    cls_ = static_cast<int16_t*>(cls_mem_->va);
    kpts_ = static_cast<int16_t*>(kpts_mem_->va);
    data_unit_ = bsnn_get_dataunit(ctx_);
    if (!data_unit_) {
      std::cerr << "get BSNN data unit failed" << std::endl;
      return;
    }
    initialized_ = true;
  }

  ~BsnnModel() {
    if (data_unit_) bsnn_put_dataunit(ctx_, data_unit_);
    if (input_mem_) bsnn_mem_destroy(ctx_, input_mem_);
    if (box_mem_) bsnn_mem_destroy(ctx_, box_mem_);
    if (cls_mem_) bsnn_mem_destroy(ctx_, cls_mem_);
    if (kpts_mem_) bsnn_mem_destroy(ctx_, kpts_mem_);
    if (internal_mem_) bsnn_mem_destroy(ctx_, internal_mem_);
    if (ctx_) bsnn_deinit(ctx_);
  }

  bool valid() const { return initialized_; }

  bool set_input(const std::vector<uint8_t>& input) {
    if (!initialized_ || input.size() > input_mem_->size) return false;
    std::memcpy(input_, input.data(), input.size());
    return true;
  }

  bool copy_output(std::vector<int16_t>& box, std::vector<int16_t>& cls,
                   std::vector<int16_t>& kpts) const {
    if (!initialized_) return false;
    box.resize(box_mem_->size / sizeof(int16_t));
    cls.resize(cls_mem_->size / sizeof(int16_t));
    kpts.resize(kpts_mem_->size / sizeof(int16_t));
    std::memcpy(box.data(), box_, box_mem_->size);
    std::memcpy(cls.data(), cls_, cls_mem_->size);
    std::memcpy(kpts.data(), kpts_, kpts_mem_->size);
    return true;
  }

  int box_pitch() const { return pitch0(0, 16); }
  int class_pitch() const { return pitch0(1, 16); }
  int kpts_pitch() const { return pitch0(2, 64); }

  float box_scale() const { return scale(0, 1.0f / 1024.0f); }
  float class_scale() const { return scale(1, 1.0f / 512.0f); }
  float kpts_scale() const { return scale(2, 1.0f / 1024.0f); }

  bool run() {
    if (!initialized_) return false;
    if (!check(bsnn_mem_sync(ctx_, input_mem_, BSNN_MEM_SYNC_TO_DEVICE),
               "sync input")) return false;
    bsnn_infer infer{};
    infer.timeout_ms = 5000;
    infer.dataunit = data_unit_;
    if (!check(bsnn_run(ctx_, &infer), "bsnn_run") ||
        !check(bsnn_wait(ctx_, &infer), "bsnn_wait")) return false;
    return check(bsnn_mem_sync(ctx_, box_mem_, BSNN_MEM_SYNC_FROM_DEVICE), "sync box") &&
           check(bsnn_mem_sync(ctx_, cls_mem_, BSNN_MEM_SYNC_FROM_DEVICE), "sync class") &&
           check(bsnn_mem_sync(ctx_, kpts_mem_, BSNN_MEM_SYNC_FROM_DEVICE), "sync kpts");
  }

 private:
  bool check(BSNN_RET ret, const char* name) {
    if (ret != BSNN_SUCCESS) {
      std::cerr << name << " failed: " << ret << std::endl;
      return false;
    }
    return true;
  }

  float scale(size_t idx, float fallback) const {
    if (idx >= output_attrs_.size() ||
        !output_attrs_[idx].quant ||
        !output_attrs_[idx].quant->quantized ||
        output_attrs_[idx].quant->channel_count <= 0) return fallback;
    return output_attrs_[idx].quant->quant_infos[0].scale;
  }

  int pitch0(size_t idx, int fallback) const {
    if (idx >= output_attrs_.size()) return fallback;
    int p = output_attrs_[idx].pitches[0];
    return p > 0 ? p : fallback;
  }

  BSNN_CTX ctx_ = nullptr;
  BSNN_DATAUNIT data_unit_ = nullptr;
  BSNN_MEM internal_mem_ = nullptr;
  BSNN_MEM input_mem_ = nullptr;
  BSNN_MEM box_mem_ = nullptr;
  BSNN_MEM cls_mem_ = nullptr;
  BSNN_MEM kpts_mem_ = nullptr;
  uint8_t* input_ = nullptr;
  int16_t* box_ = nullptr;
  int16_t* cls_ = nullptr;
  int16_t* kpts_ = nullptr;
  std::vector<bsnn_tensor_attr> input_attrs_;
  std::vector<bsnn_tensor_attr> output_attrs_;
  bool initialized_ = false;
};
