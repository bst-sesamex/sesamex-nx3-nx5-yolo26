#include "inference_worker.h"

InferenceWorker::InferenceWorker(const std::string& model_path, bool dwh16)
    : input_(dwh16 ? Yolo26PoseProcessor::kSize * Yolo26PoseProcessor::kSize * 16
                   : Yolo26PoseProcessor::kInputBytes),
      model_(model_path, input_.size()) {}

bool InferenceWorker::valid() const { return model_.valid(); }

bool InferenceWorker::run(const std::vector<uint8_t>& input, InferenceOutput& output) {
  if (!valid() || input.size() != input_.size()) return false;
  if (!model_.set_input(input)) return false;
  if (!model_.run()) return false;
  if (!model_.copy_output(box_, logits_, kpts_)) return false;
  output.box = box_;
  output.logits = logits_;
  output.kpts = kpts_;
  return true;
}

int InferenceWorker::box_pitch() const { return model_.box_pitch(); }
int InferenceWorker::class_pitch() const { return model_.class_pitch(); }
int InferenceWorker::kpts_pitch() const { return model_.kpts_pitch(); }
float InferenceWorker::box_scale() const { return model_.box_scale(); }
float InferenceWorker::class_scale() const { return model_.class_scale(); }
float InferenceWorker::kpts_scale() const { return model_.kpts_scale(); }
