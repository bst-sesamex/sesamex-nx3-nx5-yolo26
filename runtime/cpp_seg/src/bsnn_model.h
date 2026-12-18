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
class BsnnModel {
 public:
  BsnnModel(const std::string& meta_path, size_t box_bytes,
            size_t cls_bytes, size_t mask_bytes, size_t proto_bytes,
            size_t input_bytes) {
    if (!check(bsnn_init(&ctx_, meta_path.c_str(),
                         BSNN_FLAG_ENABLE_BUFFER_OUTSIDE,
                         0, BSNN_CORE_MASK_AUTO), "bsnn_init")) return;
    int inputs = 0, outputs = 0;
    if (!check(bsnn_query(ctx_, BSNN_QUERY_MODEL_INPUTS_NUMS, &inputs,
                          sizeof(inputs)), "query inputs") ||
        !check(bsnn_query(ctx_, BSNN_QUERY_MODEL_OUTPUTS_NUMS, &outputs,
                          sizeof(outputs)), "query outputs") ||
        inputs != 1 || outputs < 4) {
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

    if (input_attrs_[0].size > input_bytes ||
        output_attrs_[0].size > box_bytes ||
        output_attrs_[1].size > cls_bytes ||
        output_attrs_[2].size > mask_bytes ||
        output_attrs_[3].size > proto_bytes) {
      std::cerr << "tensor buffer too small: input=" << input_bytes
                << "/" << input_attrs_[0].size
                << ", box=" << box_bytes << "/" << output_attrs_[0].size
                << ", cls=" << cls_bytes << "/" << output_attrs_[1].size
                << ", mask=" << mask_bytes << "/" << output_attrs_[2].size
                << ", proto=" << proto_bytes << "/" << output_attrs_[3].size
                << std::endl;
      return;
    }
    input_mem_ = bsnn_mem_create(ctx_, input_bytes);
    box_mem_ = bsnn_mem_create(ctx_, box_bytes);
    cls_mem_ = bsnn_mem_create(ctx_, cls_bytes);
    mask_mem_ = bsnn_mem_create(ctx_, mask_bytes);
    proto_mem_ = bsnn_mem_create(ctx_, proto_bytes);
    if (!input_mem_ || !box_mem_ || !cls_mem_ || !mask_mem_ || !proto_mem_) {
      std::cerr << "create BSNN memory failed" << std::endl;
      return;
    }
    if (!check(bsnn_set_input_mem(ctx_, 0, 0, input_mem_), "set input") ||
        !check(bsnn_set_output_mem(ctx_, 0, 0, box_mem_), "set box output") ||
        !check(bsnn_set_output_mem(ctx_, 1, 0, cls_mem_), "set class output") ||
        !check(bsnn_set_output_mem(ctx_, 2, 0, mask_mem_), "set mask output") ||
        !check(bsnn_set_output_mem(ctx_, 3, 0, proto_mem_), "set proto output")) return;
    input_ = static_cast<uint8_t*>(input_mem_->va);
    box_ = static_cast<int16_t*>(box_mem_->va);
    cls_ = static_cast<int16_t*>(cls_mem_->va);
    mask_ = static_cast<int16_t*>(mask_mem_->va);
    proto_ = static_cast<int16_t*>(proto_mem_->va);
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
    if (mask_mem_) bsnn_mem_destroy(ctx_, mask_mem_);
    if (proto_mem_) bsnn_mem_destroy(ctx_, proto_mem_);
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
                   std::vector<int16_t>& mask, std::vector<int16_t>& proto) const {
    if (!initialized_ ||
        box.size() * sizeof(int16_t) > box_mem_->size ||
        cls.size() * sizeof(int16_t) > cls_mem_->size ||
        mask.size() * sizeof(int16_t) > mask_mem_->size ||
        proto.size() * sizeof(int16_t) > proto_mem_->size) return false;
    std::memcpy(box.data(), box_, box.size() * sizeof(int16_t));
    std::memcpy(cls.data(), cls_, cls.size() * sizeof(int16_t));
    std::memcpy(mask.data(), mask_, mask.size() * sizeof(int16_t));
    std::memcpy(proto.data(), proto_, proto.size() * sizeof(int16_t));
    return true;
  }

  float box_scale() const { return scale(0, 1.0f / 1024.0f); }
  float class_scale() const { return scale(1, 1.0f / 512.0f); }
  float mask_scale() const { return scale(2, 1.0f / 2048.0f); }
  float proto_scale() const { return scale(3, 1.0f / 4096.0f); }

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
           check(bsnn_mem_sync(ctx_, mask_mem_, BSNN_MEM_SYNC_FROM_DEVICE), "sync mask") &&
           check(bsnn_mem_sync(ctx_, proto_mem_, BSNN_MEM_SYNC_FROM_DEVICE), "sync proto");
  }

 private:
  bool check(BSNN_RET ret, const char* name) {
    if (ret != BSNN_SUCCESS) {
      std::cerr << name << " failed: " << ret << std::endl;
      return false;
    }
    return true;
  }

  float scale(int index, float fallback) const {
    if (index >= static_cast<int>(output_attrs_.size()) ||
        !output_attrs_[index].quant ||
        !output_attrs_[index].quant->quantized ||
        output_attrs_[index].quant->channel_count <= 0) return fallback;
    return output_attrs_[index].quant->quant_infos[0].scale;
  }

  BSNN_CTX ctx_ = nullptr;
  BSNN_DATAUNIT data_unit_ = nullptr;
  BSNN_MEM input_mem_ = nullptr, box_mem_ = nullptr, cls_mem_ = nullptr;
  BSNN_MEM mask_mem_ = nullptr, proto_mem_ = nullptr;
  BSNN_MEM internal_mem_ = nullptr;
  std::vector<bsnn_tensor_attr> input_attrs_;
  std::vector<bsnn_tensor_attr> output_attrs_;
  int16_t *box_ = nullptr, *cls_ = nullptr, *mask_ = nullptr, *proto_ = nullptr;
  uint8_t* input_ = nullptr;
  bool initialized_ = false;
};
