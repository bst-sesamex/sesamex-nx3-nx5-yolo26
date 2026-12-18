#pragma once
#include <opencv2/opencv.hpp>
#include <opencv2/dnn.hpp>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
#include "../../common/neon_pack.h"
struct ObbDetection {
  float cx, cy, w, h;  // original image pixels
  float angle;         // radians, clockwise in image coordinates (ultralytics xywhr)
  float score;
  int class_id;
};
class Yolo26ObbProcessor {
 public:
  static constexpr int kSize = 1024;
  static constexpr int kClasses = 15;
  static constexpr int kAnchors = (kSize / 8) * (kSize / 8) + (kSize / 16) * (kSize / 16) +
                                  (kSize / 32) * (kSize / 32);  // 21504
  static constexpr int kPreNmsTopK = 1000;
  static constexpr int kMaxDet = 300;
  static constexpr int kInputPixelStride = 3;
  static constexpr size_t kInputBytes = static_cast<size_t>(kSize) * kSize * kInputPixelStride;
  static constexpr float kConfidence = 0.25f;
  static constexpr float kNmsIou = 0.45f;
  static const char* class_name(int id) {
    static const char* kNames[kClasses] = {
        "plane", "ship", "storage tank", "baseball diamond", "tennis court",
        "basketball court", "ground track field", "harbor", "bridge", "large vehicle",
        "small vehicle", "helicopter", "roundabout", "soccer ball field", "swimming pool"};
    return (id >= 0 && id < kClasses) ? kNames[id] : "?";
  }
  // Letterbox to 1024x1024 (pad 114), BGR->RGB, uint8 quantization round(v * 128 / 255),
  // planar CHW (WHD compact 3-channel input of the compiled package).
  bool prepare(const cv::Mat& image, std::vector<uint8_t>& input) {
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
    yolo26_neon::pack_bgr_quant(padded, input, kInputBytes, true, 0, kInputPixelStride);
    return true;
  }
  // box/logits/angle are the raw INT16 output buffers; *_pitch is the number of int16
  // elements between consecutive anchors (derived from the runtime tensor size).
  std::vector<ObbDetection> decode(const int16_t* box, int box_pitch,
                                   const int16_t* logits, int cls_pitch,
                                   const int16_t* angle, int ang_pitch,
                                   float box_scale, float class_scale, float angle_scale,
                                   const cv::Size& original, float conf = kConfidence) const {
    // Rank anchors by max int16 logit (monotonic with sigmoid), keep the top kPreNmsTopK.
    std::vector<std::pair<int16_t, int>> by_logit(kAnchors);
    for (int anchor = 0; anchor < kAnchors; ++anchor) {
      const int16_t* row = logits + static_cast<size_t>(anchor) * cls_pitch;
      by_logit[anchor] = {yolo26_neon::max_int16_n(row, kClasses), anchor};
    }
    const size_t top = std::min<size_t>(kPreNmsTopK, by_logit.size());
    std::partial_sort(by_logit.begin(), by_logit.begin() + top, by_logit.end(),
                      [](const auto& a, const auto& b) {
                        return a.first != b.first ? a.first > b.first : a.second < b.second;
                      });
    std::vector<ObbDetection> candidates;
    std::vector<cv::RotatedRect> nms_boxes;
    std::vector<float> nms_scores;
    candidates.reserve(top);
    nms_boxes.reserve(top);
    nms_scores.reserve(top);
    for (size_t i = 0; i < top; ++i) {
      const int anchor = by_logit[i].second;
      const float score = sigmoid(by_logit[i].first * class_scale);
      if (score < conf) break;
      const int16_t* row = logits + static_cast<size_t>(anchor) * cls_pitch;
      int class_id = 0;
      for (int cls = 1; cls < kClasses; ++cls)
        if (row[cls] > row[class_id]) class_id = cls;
      const int n8 = (kSize / 8) * (kSize / 8), n16 = n8 + (kSize / 16) * (kSize / 16);
      const int stride = anchor < n8 ? 8 : (anchor < n16 ? 16 : 32);
      const int local = anchor < n8 ? anchor : (anchor < n16 ? anchor - n8 : anchor - n16);
      const int grid_width = kSize / stride;
      const float ax = local % grid_width + 0.5f, ay = local / grid_width + 0.5f;
      const int16_t* b = box + static_cast<size_t>(anchor) * box_pitch;
      const float l = b[0] * box_scale, t = b[1] * box_scale;
      const float r = b[2] * box_scale, btm = b[3] * box_scale;
      const float theta = angle[static_cast<size_t>(anchor) * ang_pitch] * angle_scale;
      // dist2rbox: rotate the (ltrb) center offset by theta around the anchor point.
      const float xf = (r - l) * 0.5f, yf = (btm - t) * 0.5f;
      const float c = std::cos(theta), s = std::sin(theta);
      const float cx = (xf * c - yf * s + ax) * stride;
      const float cy = (xf * s + yf * c + ay) * stride;
      const float w = (l + r) * stride, h = (t + btm) * stride;
      ObbDetection det{(cx - pad_x_) / ratio_, (cy - pad_y_) / ratio_, w / ratio_, h / ratio_,
                       theta, score, class_id};
      candidates.push_back(det);
      // Class-aware rotated NMS: shift centers by class_id so classes never overlap.
      const float offset = class_id * 10.0f * kSize;
      nms_boxes.emplace_back(cv::Point2f(cx + offset, cy + offset), cv::Size2f(w, h),
                             theta * 180.0f / static_cast<float>(CV_PI));
      nms_scores.push_back(score);
    }
    // NMS over all candidates (OpenCV's top_k caps the *input* list), then keep kMaxDet.
    std::vector<int> keep;
    cv::dnn::NMSBoxes(nms_boxes, nms_scores, conf, kNmsIou, keep);
    (void)original;
    std::vector<ObbDetection> results;
    results.reserve(std::min<size_t>(keep.size(), kMaxDet));
    for (int idx : keep) {
      if (results.size() >= static_cast<size_t>(kMaxDet)) break;
      results.push_back(candidates[idx]);
    }
    return results;
  }
  void draw(cv::Mat& image, const std::vector<ObbDetection>& detections) const {
    static const cv::Scalar kPalette[] = {
        {56, 56, 255}, {151, 157, 255}, {31, 112, 255}, {29, 178, 255},
        {49, 210, 207}, {10, 249, 72}, {23, 204, 146}, {134, 219, 61},
        {52, 147, 26}, {187, 212, 0}, {168, 153, 44}, {255, 194, 0},
        {147, 69, 52}, {255, 115, 100}, {236, 24, 0},
    };
    constexpr int kNumColors = sizeof(kPalette) / sizeof(kPalette[0]);
    for (const auto& det : detections) {
      const cv::Scalar& color = kPalette[det.class_id % kNumColors];
      cv::RotatedRect rect(cv::Point2f(det.cx, det.cy), cv::Size2f(det.w, det.h),
                           det.angle * 180.0f / static_cast<float>(CV_PI));
      cv::Point2f pts[4];
      rect.points(pts);
      std::vector<cv::Point> poly(4);
      for (int k = 0; k < 4; ++k) poly[k] = cv::Point(cvRound(pts[k].x), cvRound(pts[k].y));
      cv::polylines(image, poly, true, color, 2);
      const auto top = *std::min_element(poly.begin(), poly.end(),
                                         [](const cv::Point& a, const cv::Point& b) { return a.y < b.y; });
      std::string label = std::string(class_name(det.class_id)) + cv::format(" %.2f", det.score);
      cv::putText(image, label, cv::Point(top.x, std::max(15, top.y - 4)),
                  cv::FONT_HERSHEY_SIMPLEX, 0.5, color, 1);
    }
  }
 private:
  static float sigmoid(float x) {
    return 1.0f / (1.0f + std::exp(-std::clamp(x, -88.0f, 88.0f)));
  }
  float ratio_ = 1.0f;
  float pad_x_ = 0.0f;
  float pad_y_ = 0.0f;
};
