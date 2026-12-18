#include "inference_worker.h"

InferenceWorker::InferenceWorker(const std::string& model_path, bool dwh16)
    : input_(dwh16 ? Yolo26SegProcessor::kSize * Yolo26SegProcessor::kSize * 16
                   : Yolo26SegProcessor::kInputBytes),
      box_(16 * Yolo26SegProcessor::kAnchors),
      logits_(Yolo26SegProcessor::kClasses * Yolo26SegProcessor::kAnchors),
      mask_coeffs_(Yolo26SegProcessor::kMasks * Yolo26SegProcessor::kAnchors),
      proto_(Yolo26SegProcessor::kMasks * Yolo26SegProcessor::kProtoSize * Yolo26SegProcessor::kProtoSize),
      model_(model_path,
             box_.size() * sizeof(int16_t),
             logits_.size() * sizeof(int16_t),
             mask_coeffs_.size() * sizeof(int16_t),
             proto_.size() * sizeof(int16_t),
             input_.size()) {}

bool InferenceWorker::valid() const { return model_.valid(); }

bool InferenceWorker::run(const std::vector<uint8_t>& input, InferenceOutput& output) {
  if (!valid() || input.size() != input_.size()) return false;
  if (!model_.set_input(input)) return false;
  if (!model_.run()) return false;
  if (!model_.copy_output(box_, logits_, mask_coeffs_, proto_)) return false;
  output.box = box_;
  output.logits = logits_;
  output.mask_coeffs = mask_coeffs_;
  output.proto = proto_;
  return true;
}

float InferenceWorker::box_scale() const { return model_.box_scale(); }
float InferenceWorker::class_scale() const { return model_.class_scale(); }
float InferenceWorker::mask_scale() const { return model_.mask_scale(); }
float InferenceWorker::proto_scale() const { return model_.proto_scale(); }
