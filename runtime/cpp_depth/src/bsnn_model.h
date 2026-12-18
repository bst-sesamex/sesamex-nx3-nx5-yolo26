#pragma once
#include <bsnn.h>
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
        inputs != 1 || outputs < 1) {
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
    logits_mem_ = bsnn_mem_create(ctx_, output_attrs_[0].size);
    if (!input_mem_ || !logits_mem_) {
      std::cerr << "create BSNN memory failed" << std::endl;
      return;
    }
    if (!check(bsnn_set_input_mem(ctx_, 0, 0, input_mem_), "set input") ||
        !check(bsnn_set_output_mem(ctx_, 0, 0, logits_mem_), "set logits output")) return;
    input_ = static_cast<uint8_t*>(input_mem_->va);
    logits_ = static_cast<int8_t*>(logits_mem_->va);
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
    if (logits_mem_) bsnn_mem_destroy(ctx_, logits_mem_);
    if (internal_mem_) bsnn_mem_destroy(ctx_, internal_mem_);
    if (ctx_) bsnn_deinit(ctx_);
  }

  bool valid() const { return initialized_; }

  bool set_input(const std::vector<uint8_t>& input) {
    if (!initialized_ || input.size() > input_mem_->size) return false;
    std::memcpy(input_, input.data(), input.size());
    return true;
  }

  bool copy_output(std::vector<int8_t>& logits) const {
    if (!initialized_) return false;
    logits.resize(logits_mem_->size);
    std::memcpy(logits.data(), logits_, logits_mem_->size);
    return true;
  }

  bool is_dwh() const {
    return !output_attrs_.empty() && output_attrs_[0].dims[0] == 1 && output_attrs_[0].dims[1] == 640;
  }

  int pitch0() const {
    if (output_attrs_.empty()) return 32;
    int p = output_attrs_[0].pitches[0];
    return p > 0 ? p : 32;
  }

  int pitch1() const {
    if (output_attrs_.empty()) return 128;
    int p = output_attrs_[0].pitches[1];
    return p > 0 ? p : 128;
  }

  std::vector<float> channel_scales(int nc) const {
    std::vector<float> s(nc, 1.0f);
    if (!output_attrs_.empty() && output_attrs_[0].quant && output_attrs_[0].quant->quantized) {
      int cnt = output_attrs_[0].quant->channel_count;
      for (int c = 0; c < nc; ++c) {
        int idx = (c < cnt) ? c : 0;
        if (cnt > 0) s[c] = output_attrs_[0].quant->quant_infos[idx].scale;
      }
    }
    return s;
  }

  bool run() {
    if (!initialized_) return false;
    if (!check(bsnn_mem_sync(ctx_, input_mem_, BSNN_MEM_SYNC_TO_DEVICE),
               "sync input")) return false;
    bsnn_infer infer{};
    infer.timeout_ms = 5000;
    infer.dataunit = data_unit_;
    if (!check(bsnn_run(ctx_, &infer), "bsnn_run") ||
        !check(bsnn_wait(ctx_, &infer), "bsnn_wait")) return false;
    return check(bsnn_mem_sync(ctx_, logits_mem_, BSNN_MEM_SYNC_FROM_DEVICE), "sync logits");
  }

 private:
  bool check(BSNN_RET ret, const char* name) {
    if (ret != BSNN_SUCCESS) {
      std::cerr << name << " failed: " << ret << std::endl;
      return false;
    }
    return true;
  }

  BSNN_CTX ctx_ = nullptr;
  BSNN_DATAUNIT data_unit_ = nullptr;
  BSNN_MEM internal_mem_ = nullptr;
  BSNN_MEM input_mem_ = nullptr;
  BSNN_MEM logits_mem_ = nullptr;
  uint8_t* input_ = nullptr;
  int8_t* logits_ = nullptr;
  std::vector<bsnn_tensor_attr> input_attrs_;
  std::vector<bsnn_tensor_attr> output_attrs_;
  bool initialized_ = false;
};
