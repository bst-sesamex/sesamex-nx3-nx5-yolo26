#include "inference_worker.h"

InferenceWorker::InferenceWorker(const std::string& model_path, bool dwh16)
    : input_(dwh16 ? Yolo26ClsProcessor::kSize * Yolo26ClsProcessor::kSize * 16
                   : Yolo26ClsProcessor::kInputBytes),
      model_(model_path, input_.size()) {}

bool InferenceWorker::valid() const { return model_.valid(); }

bool InferenceWorker::run(const std::vector<uint8_t>& input, InferenceOutput& output) {
  if (!valid() || input.size() != input_.size()) return false;
  if (!model_.set_input(input)) return false;
  if (!model_.run()) return false;
  if (!model_.copy_output(logits_)) return false;
  output.logits = logits_;
  return true;
}

float InferenceWorker::logits_scale() const { return model_.logits_scale(); }
