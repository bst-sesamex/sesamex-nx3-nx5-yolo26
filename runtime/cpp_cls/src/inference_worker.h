#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "bsnn_model.h"
#include "yolo26_cls_processor.h"

struct InferenceOutput {
  std::vector<int16_t> logits;
};

class InferenceWorker {
 public:
  InferenceWorker(const std::string& model_path, bool dwh16);
  bool valid() const;
  bool run(const std::vector<uint8_t>& input, InferenceOutput& output);
  float logits_scale() const;

 private:
  std::vector<uint8_t> input_;
  std::vector<int16_t> logits_;
  BsnnModel model_;
};
