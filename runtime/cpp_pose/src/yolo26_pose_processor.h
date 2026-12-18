#pragma once
#include <opencv2/opencv.hpp>
#include <opencv2/dnn.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>
#include "../../common/neon_pack.h"

struct Keypoint {
  float x, y, conf;
};

struct PoseDetection {
  float x1, y1, x2, y2, score;
  std::array<Keypoint, 17> kpts;
};

class Yolo26PoseProcessor {
 public:
  static constexpr int kSize = 640;
  static constexpr int kClasses = 1;
  static constexpr int kNumKpts = 17;
  static constexpr int kKptDims = 3;
  static constexpr int kAnchors = 8400;
  static constexpr int kMaxDet = 300;
  static constexpr int kInputPixelStride = 3;
  static constexpr size_t kInputBytes = kSize * kSize * kInputPixelStride;
  static constexpr float kConfidence = 0.25f;
  static constexpr float kNmsIou = 0.45f;
  static constexpr float kKptConf = 0.25f;

  bool prepare(const cv::Mat& image, std::vector<uint8_t>& input,
               size_t input_bytes = kInputBytes, bool planar = true,
               int mode = 0, int pixel_stride = kInputPixelStride) {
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

  std::vector<PoseDetection> decode(const int16_t* box, const int16_t* logits,
                                    const int16_t* kpts,
                                    int box_pitch, int class_pitch, int kpts_pitch,
                                    float box_scale, float class_scale, float kpts_scale,
                                    const cv::Size& original,
                                    float conf_thres = kConfidence,
                                    float iou_thres = kNmsIou,
                                    int max_det = 100) const {
    std::vector<std::pair<int16_t, int>> by_logit(kAnchors);
    for (int anchor = 0; anchor < kAnchors; ++anchor) {
      by_logit[anchor] = {logits[anchor * class_pitch], anchor};
    }
    const size_t top = std::min<size_t>(kMaxDet, by_logit.size());
    std::partial_sort(by_logit.begin(), by_logit.begin() + top, by_logit.end(),
                      [](const auto& a, const auto& b) {
                        return a.first != b.first ? a.first > b.first : a.second < b.second;
                      });

    struct Candidate {
      cv::Rect2d nms_box;
      float x1_640, y1_640, x2_640, y2_640;
      float score;
      int anchor;
      int gx, gy, stride;
    };
    std::vector<Candidate> candidates;
    std::vector<cv::Rect2d> nms_boxes;
    std::vector<float> nms_scores;
    candidates.reserve(top);
    nms_boxes.reserve(top);
    nms_scores.reserve(top);

    for (size_t i = 0; i < top; ++i) {
      const int anchor = by_logit[i].second;
      const float max_score = sigmoid(by_logit[i].first * class_scale);
      if (max_score < conf_thres) break;

      int stride = anchor < 6400 ? 8 : (anchor < 8000 ? 16 : 32);
      int local = anchor < 6400 ? anchor : (anchor < 8000 ? anchor - 6400 : anchor - 8000);
      int grid_width = kSize / stride;
      int gx = local % grid_width, gy = local / grid_width;

      const int16_t* box_pixel = box + anchor * box_pitch;
      float x1 = (gx + 0.5f - box_pixel[0] * box_scale) * stride;
      float y1 = (gy + 0.5f - box_pixel[1] * box_scale) * stride;
      float x2 = (gx + 0.5f + box_pixel[2] * box_scale) * stride;
      float y2 = (gy + 0.5f + box_pixel[3] * box_scale) * stride;

      cv::Rect2d nb(x1, y1, std::max(0.0f, x2 - x1), std::max(0.0f, y2 - y1));
      candidates.push_back({nb, x1, y1, x2, y2, max_score, anchor, gx, gy, stride});
      nms_boxes.push_back(nb);
      nms_scores.push_back(max_score);
    }

    std::vector<int> keep_indices;
    cv::dnn::NMSBoxes(nms_boxes, nms_scores, conf_thres, iou_thres, keep_indices);
    if (keep_indices.empty()) return {};
    if (static_cast<int>(keep_indices.size()) > max_det) keep_indices.resize(max_det);

    std::vector<PoseDetection> results;
    results.reserve(keep_indices.size());
    for (int idx : keep_indices) {
      const auto& c = candidates[idx];
      float bx1 = std::clamp((c.x1_640 - pad_x_) / ratio_, 0.0f, float(original.width));
      float by1 = std::clamp((c.y1_640 - pad_y_) / ratio_, 0.0f, float(original.height));
      float bx2 = std::clamp((c.x2_640 - pad_x_) / ratio_, 0.0f, float(original.width));
      float by2 = std::clamp((c.y2_640 - pad_y_) / ratio_, 0.0f, float(original.height));
      if (bx2 <= bx1 || by2 <= by1) continue;

      PoseDetection det{};
      det.x1 = bx1; det.y1 = by1; det.x2 = bx2; det.y2 = by2; det.score = c.score;
      const int16_t* kp = kpts + c.anchor * kpts_pitch;
      const float ax = c.gx + 0.5f;
      const float ay = c.gy + 0.5f;
      for (int k = 0; k < kNumKpts; ++k) {
        float kx = ((kp[k * 3 + 0] * kpts_scale + ax) * c.stride - pad_x_) / ratio_;
        float ky = ((kp[k * 3 + 1] * kpts_scale + ay) * c.stride - pad_y_) / ratio_;
        float kv = sigmoid(kp[k * 3 + 2] * kpts_scale);
        det.kpts[k] = {
            std::clamp(kx, 0.0f, float(original.width)),
            std::clamp(ky, 0.0f, float(original.height)),
            kv,
        };
      }
      results.push_back(det);
    }
    return results;
  }

  void draw(cv::Mat& image, const std::vector<PoseDetection>& detections) const {
    static const int skeleton[19][2] = {
        {15, 13}, {13, 11}, {16, 14}, {14, 12}, {11, 12}, {5, 11}, {6, 12},
        {5, 6}, {5, 7}, {6, 8}, {7, 9}, {8, 10}, {1, 2}, {0, 1}, {0, 2},
        {1, 3}, {2, 4}, {3, 5}, {4, 6},
    };
    const cv::Scalar box_color(0, 200, 255);
    const cv::Scalar limb_color(255, 128, 0);
    const cv::Scalar kpt_color(0, 255, 128);
    for (const auto& d : detections) {
      cv::rectangle(image, cv::Point(int(d.x1), int(d.y1)),
                    cv::Point(int(d.x2), int(d.y2)), box_color, 2);
      char buf[64];
      std::snprintf(buf, sizeof(buf), "person %.2f", d.score);
      cv::putText(image, buf, cv::Point(int(d.x1), std::max(15, int(d.y1) - 4)),
                  cv::FONT_HERSHEY_SIMPLEX, 0.55, box_color, 2);
      for (const auto& edge : skeleton) {
        const auto& p1 = d.kpts[edge[0]];
        const auto& p2 = d.kpts[edge[1]];
        if (p1.conf >= kKptConf && p2.conf >= kKptConf) {
          cv::line(image, cv::Point(int(p1.x), int(p1.y)),
                   cv::Point(int(p2.x), int(p2.y)), limb_color, 2);
        }
      }
      for (int k = 0; k < kNumKpts; ++k) {
        if (d.kpts[k].conf >= kKptConf) {
          cv::circle(image, cv::Point(int(d.kpts[k].x), int(d.kpts[k].y)),
                     3, kpt_color, -1);
        }
      }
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
