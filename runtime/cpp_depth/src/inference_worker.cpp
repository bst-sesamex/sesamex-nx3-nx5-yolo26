#include "inference_worker.h"

InferenceWorker::InferenceWorker(const std::string& model_path, bool dwh16)
    : input_(dwh16 ? Yolo26DepthProcessor::kWidth * Yolo26DepthProcessor::kHeight * 16
                   : Yolo26DepthProcessor::kInputBytes),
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

bool InferenceWorker::is_dwh() const { return model_.is_dwh(); }
int InferenceWorker::pitch0() const { return model_.pitch0(); }
int InferenceWorker::pitch1() const { return model_.pitch1(); }
std::vector<float> InferenceWorker::channel_scales() const {
  return model_.channel_scales(Yolo26DepthProcessor::kChannels);
}
