#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "bsnn_model.h"
#include "yolo26_pose_processor.h"

struct InferenceOutput {
  std::vector<int16_t> box;
  std::vector<int16_t> logits;
  std::vector<int16_t> kpts;
};

class InferenceWorker {
 public:
  InferenceWorker(const std::string& model_path, bool dwh16);
  bool valid() const;
  bool run(const std::vector<uint8_t>& input, InferenceOutput& output);
  int box_pitch() const;
  int class_pitch() const;
  int kpts_pitch() const;
  float box_scale() const;
  float class_scale() const;
  float kpts_scale() const;

 private:
  std::vector<uint8_t> input_;
  std::vector<int16_t> box_;
  std::vector<int16_t> logits_;
  std::vector<int16_t> kpts_;
  BsnnModel model_;
};
