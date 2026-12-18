#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "bsnn_model.h"
#include "yolo26_depth_processor.h"

struct InferenceOutput {
  std::vector<int8_t> logits;
};

class InferenceWorker {
 public:
  InferenceWorker(const std::string& model_path, bool dwh16);
  bool valid() const;
  bool run(const std::vector<uint8_t>& input, InferenceOutput& output);
  bool is_dwh() const;
  int pitch0() const;
  int pitch1() const;
  std::vector<float> channel_scales() const;

 private:
  std::vector<uint8_t> input_;
  std::vector<int8_t> logits_;
  BsnnModel model_;
};
