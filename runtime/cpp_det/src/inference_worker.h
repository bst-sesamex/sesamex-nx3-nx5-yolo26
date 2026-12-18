#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include "bsnn_model.h"
#include "yolo26m_processor.h"

struct InferenceOutput {
  std::vector<int16_t> box;
  std::vector<int16_t> logits;
};

// Runs one package, or a 2-part split (part1 -> part2) when part2_path is given.
// For the split, each part2 input is filled from the part1 output with the same ONNX
// tensor name, re-quantized from the part1 output scale/dtype to the part2 input
// scale/dtype (shift with rounding for power-of-two ratios).
class InferenceWorker {
 public:
  // dwh16 = true: the model takes the 16-byte-stride input (640*640*16).
  // dwh16 = false: the model takes the compact 3-channel input (640*640*3, WHD/planar).
  InferenceWorker(const std::string& model_path, bool dwh16, const std::string& part2_path = "");
  bool valid() const;
  bool run(const std::vector<uint8_t>& input, InferenceOutput& output);
  float box_scale() const;
  float class_scale() const;

 private:
  struct Link {
    int src = -1;  // part1 output index
    int dst = -1;  // part2 input index
  };
  const BsnnModel& head() const { return part2_ ? *part2_ : *model_; }
  bool link_parts();
  void transfer(const Link& link);
  size_t input_bytes_;
  std::unique_ptr<BsnnModel> model_;
  std::unique_ptr<BsnnModel> part2_;
  std::vector<Link> links_;
  bool valid_ = false;
};
