#include <opencv2/opencv.hpp>
#include <bsnn.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "../../common/neon_pack.h"

struct Detection {
  float x1, y1, x2, y2, score;
  int class_id;
};

#pragma once
class Yolo26mProcessor {
 public:
  static constexpr int kSize = 640;
  static constexpr int kClasses = 80;
  static constexpr int kAnchors = 8400;
  static constexpr int kMaxDet = 300;
  static constexpr int kInputPixelStride = 3;
  static constexpr size_t kInputBytes = kSize * kSize * kInputPixelStride;
  static constexpr float kConfidence = 0.5f;

  bool prepare(const cv::Mat& image, std::vector<uint8_t>& input, size_t input_bytes = kInputBytes, bool planar = false, int mode = 0, int pixel_stride = kInputPixelStride) {
    if (image.empty()) return false;
    ratio_ = std::min(float(kSize) / image.rows, float(kSize) / image.cols);
    int width = std::lround(image.cols * ratio_);
    int height = std::lround(image.rows * ratio_);
    int dw = kSize - width, dh = kSize - height;
    pad_x_ = std::round(dw / 2.0f - 0.1f);
    pad_y_ = std::round(dh / 2.0f - 0.1f);
    cv::Mat resized, padded;
    cv::resize(image, resized, cv::Size(width, height), 0, 0, cv::INTER_LINEAR);
    cv::copyMakeBorder(resized, padded, int(pad_y_), std::round(dh / 2.0f + 0.1f),
                       int(pad_x_), std::round(dw / 2.0f + 0.1f),
                       cv::BORDER_CONSTANT, cv::Scalar(114, 114, 114));
    yolo26_neon::pack_bgr_quant(padded, input, input_bytes, planar, mode, pixel_stride);
    return true;
  }

  std::vector<Detection> decode(const int16_t* box, const int16_t* logits,
                                float box_scale, float class_scale,
                                const cv::Size& original) const {
    // The anchor score is sigmoid(max_c logit_c * class_scale). class_scale is positive
    // (1/256 by default, taken from the model meta), and sigmoid is monotonic, so the
    // anchors can be ranked by their largest raw int16 logit. That ranking needs no exp().
    // Only the selected anchors get the 80 sigmoid evaluations.
    std::vector<std::pair<int16_t, int>> by_logit(kAnchors);
    for (int anchor = 0; anchor < kAnchors; ++anchor) {
      by_logit[anchor] = {yolo26_neon::max_int16_80(logits + anchor * kClasses), anchor};
    }
    const size_t top = std::min<size_t>(kMaxDet, by_logit.size());
    std::partial_sort(by_logit.begin(), by_logit.begin() + top, by_logit.end(),
                      [](const auto& a, const auto& b) {
                        return a.first != b.first ? a.first > b.first : a.second < b.second;
                      });
    struct Candidate {
      float score;
      int class_id;
      int anchor;
    };
    std::vector<Candidate> candidates;
    candidates.reserve(top);
    for (size_t i = 0; i < top; ++i) {
      const int anchor = by_logit[i].second;
      float score = -1.0f;
      int class_id = 0;
      for (int cls = 0; cls < kClasses; ++cls) {
        float value = sigmoid(logits[anchor * kClasses + cls] * class_scale);
        if (value > score) score = value, class_id = cls;
      }
      candidates.push_back({score, class_id, anchor});
    }
    std::sort(candidates.begin(), candidates.end(),
              [](const Candidate& a, const Candidate& b) { return a.score > b.score; });
    std::vector<Detection> result;
    for (const auto& candidate : candidates) {
      const int anchor = candidate.anchor;
      const float score = candidate.score;
      const int class_id = candidate.class_id;
      int stride = anchor < 6400 ? 8 : (anchor < 8000 ? 16 : 32);
      int local = anchor < 6400 ? anchor : (anchor < 8000 ? anchor - 6400 : anchor - 8000);
      int grid_width = kSize / stride;
      int gx = local % grid_width, gy = local / grid_width;
      const int16_t* box_pixel = box + anchor * 16;
      float x1 = (gx + 0.5f - box_pixel[0] * box_scale) * stride;
      float y1 = (gy + 0.5f - box_pixel[1] * box_scale) * stride;
      float x2 = (gx + 0.5f + box_pixel[2] * box_scale) * stride;
      float y2 = (gy + 0.5f + box_pixel[3] * box_scale) * stride;
      x1 = std::clamp((x1 - pad_x_) / ratio_, 0.0f, float(original.width));
      x2 = std::clamp((x2 - pad_x_) / ratio_, 0.0f, float(original.width));
      y1 = std::clamp((y1 - pad_y_) / ratio_, 0.0f, float(original.height));
      y2 = std::clamp((y2 - pad_y_) / ratio_, 0.0f, float(original.height));
      if (score >= kConfidence && x2 > x1 && y2 > y1)
        result.push_back({x1, y1, x2, y2, score, class_id});
    }
    return result;
  }

  void draw(cv::Mat& image, const std::vector<Detection>& detections) const {
    for (const auto& d : detections) {
      cv::rectangle(image, {int(d.x1), int(d.y1)}, {int(d.x2), int(d.y2)},
                    cv::Scalar(37, 97, 151), 2);
      std::string label = std::to_string(d.class_id) + ":" +
                          std::to_string(d.score).substr(0, 4);
      cv::putText(image, label, {int(d.x1), std::max(15, int(d.y1) - 3)},
                  cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(37, 97, 151), 1);
    }
  }

 private:
  static float sigmoid(float value) {
    return value >= 0 ? 1.0f / (1.0f + std::exp(-value))
                      : std::exp(value) / (1.0f + std::exp(value));
  }
  float ratio_ = 1.0f, pad_x_ = 0.0f, pad_y_ = 0.0f;
};

