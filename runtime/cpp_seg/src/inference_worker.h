#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "bsnn_model.h"
#include "yolo26_seg_processor.h"

struct InferenceOutput {
  std::vector<int16_t> box;
  std::vector<int16_t> logits;
  std::vector<int16_t> mask_coeffs;
  std::vector<int16_t> proto;
};

class InferenceWorker {
 public:
  InferenceWorker(const std::string& model_path, bool dwh16);
  bool valid() const;
  bool run(const std::vector<uint8_t>& input, InferenceOutput& output);
  float box_scale() const;
  float class_scale() const;
  float mask_scale() const;
  float proto_scale() const;

 private:
  std::vector<uint8_t> input_;
  std::vector<int16_t> box_;
  std::vector<int16_t> logits_;
  std::vector<int16_t> mask_coeffs_;
  std::vector<int16_t> proto_;
  BsnnModel model_;
};
