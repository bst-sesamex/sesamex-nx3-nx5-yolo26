#pragma once
#include <opencv2/opencv.hpp>
#include <opencv2/dnn.hpp>
#include <bsnn.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
#include "../../common/neon_pack.h"

struct SegDetection {
  float x1, y1, x2, y2, score;
  int class_id;
  cv::Mat mask;  // CV_8UC1 in original image size (0 or 255)
};

class Yolo26SegProcessor {
 public:
  static constexpr int kSize = 640;
  static constexpr int kProtoSize = 160;
  static constexpr int kClasses = 80;
  static constexpr int kMasks = 32;
  static constexpr int kAnchors = 8400;
  static constexpr int kMaxDet = 300;
  static constexpr int kInputPixelStride = 3;
  static constexpr size_t kInputBytes = kSize * kSize * kInputPixelStride;
  static constexpr float kConfidence = 0.25f;
  static constexpr float kNmsIou = 0.45f;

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

  std::vector<SegDetection> decode(const int16_t* box, const int16_t* logits,
                                   const int16_t* mask_coeffs, const int16_t* proto,
                                   float box_scale, float class_scale,
                                   float mask_scale, float proto_scale,
                                   const cv::Size& original) const {
    std::vector<std::pair<int16_t, int>> by_logit(kAnchors);
    for (int anchor = 0; anchor < kAnchors; ++anchor) {
      const int16_t* row = logits + anchor * kClasses;
      by_logit[anchor] = {yolo26_neon::max_int16_80(row), anchor};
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
      int class_id;
      int anchor;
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
      if (max_score < kConfidence) break;

      int class_id = 0;
      const int16_t* row = logits + anchor * kClasses;
      int16_t best_val = row[0];
      for (int cls = 1; cls < kClasses; ++cls) {
        if (row[cls] > best_val) {
          best_val = row[cls];
          class_id = cls;
        }
      }
      int stride = anchor < 6400 ? 8 : (anchor < 8000 ? 16 : 32);
      int local = anchor < 6400 ? anchor : (anchor < 8000 ? anchor - 6400 : anchor - 8000);
      int grid_width = kSize / stride;
      int gx = local % grid_width, gy = local / grid_width;
      const int16_t* box_pixel = box + anchor * 16;
      float x1 = (gx + 0.5f - box_pixel[0] * box_scale) * stride;
      float y1 = (gy + 0.5f - box_pixel[1] * box_scale) * stride;
      float x2 = (gx + 0.5f + box_pixel[2] * box_scale) * stride;
      float y2 = (gy + 0.5f + box_pixel[3] * box_scale) * stride;

      double offset = static_cast<double>(class_id) * 7680.0;
      cv::Rect2d nb(x1 + offset, y1 + offset, std::max(0.0f, x2 - x1), std::max(0.0f, y2 - y1));
      candidates.push_back({nb, x1, y1, x2, y2, max_score, class_id, anchor});
      nms_boxes.push_back(nb);
      nms_scores.push_back(max_score);
    }

    std::vector<int> keep_indices;
    cv::dnn::NMSBoxes(nms_boxes, nms_scores, kConfidence, kNmsIou, keep_indices);
    if (keep_indices.empty()) return {};

    const int uw = std::lround(original.width * ratio_);
    const int uh = std::lround(original.height * ratio_);
    const int ipx = static_cast<int>(pad_x_);
    const int ipy = static_cast<int>(pad_y_);
    const float coeff_proto_scale = mask_scale * proto_scale;

    const int unpad_x0 = std::clamp(ipx, 0, kSize - 1);
    const int unpad_y0 = std::clamp(ipy, 0, kSize - 1);
    const int unpad_w = std::max(1, std::min(uw, kSize - ipx));
    const int unpad_h = std::max(1, std::min(uh, kSize - ipy));
    constexpr float kProtoRatio = static_cast<float>(kProtoSize) / static_cast<float>(kSize);
    const float sx = (static_cast<float>(unpad_w) / original.width) * kProtoRatio;
    const float sy = (static_cast<float>(unpad_h) / original.height) * kProtoRatio;

    std::vector<SegDetection> results;
    results.reserve(keep_indices.size());
    for (int idx : keep_indices) {
      const auto& c = candidates[idx];
      float bx1 = std::clamp((c.x1_640 - pad_x_) / ratio_, 0.0f, float(original.width));
      float by1 = std::clamp((c.y1_640 - pad_y_) / ratio_, 0.0f, float(original.height));
      float bx2 = std::clamp((c.x2_640 - pad_x_) / ratio_, 0.0f, float(original.width));
      float by2 = std::clamp((c.y2_640 - pad_y_) / ratio_, 0.0f, float(original.height));
      if (bx2 <= bx1 || by2 <= by1) continue;

      const int ix1 = std::clamp(int(std::round(bx1)), 0, original.width);
      const int iy1 = std::clamp(int(std::round(by1)), 0, original.height);
      const int ix2 = std::clamp(int(std::round(bx2)), 0, original.width);
      const int iy2 = std::clamp(int(std::round(by2)), 0, original.height);
      cv::Mat bin_mask = cv::Mat::zeros(original, CV_8UC1);
      if (ix2 > ix1 && iy2 > iy1) {
        const float px1_f = sx * (ix1 + 0.5f) + unpad_x0 * kProtoRatio - 0.5f;
        const float py1_f = sy * (iy1 + 0.5f) + unpad_y0 * kProtoRatio - 0.5f;
        const float px2_f = sx * (ix2 - 0.5f) + unpad_x0 * kProtoRatio - 0.5f;
        const float py2_f = sy * (iy2 - 0.5f) + unpad_y0 * kProtoRatio - 0.5f;
        const int px1 = std::max(0, static_cast<int>(std::floor(px1_f)) - 1);
        const int py1 = std::max(0, static_cast<int>(std::floor(py1_f)) - 1);
        const int px2 = std::min(kProtoSize, static_cast<int>(std::ceil(px2_f)) + 2);
        const int py2 = std::min(kProtoSize, static_cast<int>(std::ceil(py2_f)) + 2);

        const int cw = std::max(1, px2 - px1), ch = std::max(1, py2 - py1);
        const int16_t* mc = mask_coeffs + c.anchor * kMasks;
        cv::Mat crop_logit(ch, cw, CV_32FC1);
        for (int py = 0; py < ch; ++py) {
          float* dst_row = crop_logit.ptr<float>(py);
          const int16_t* p_row = proto + (py1 + py) * kProtoSize * kMasks + px1 * kMasks;
          for (int px = 0; px < cw; ++px) {
            dst_row[px] = static_cast<float>(yolo26_neon::dot_i16_32(mc, p_row + px * kMasks)) * coeff_proto_scale;
          }
        }

        const int rw = ix2 - ix1, rh = iy2 - iy1;
        cv::Mat M = (cv::Mat_<double>(2, 3) <<
            sx, 0.0, sx * (ix1 + 0.5) + unpad_x0 * kProtoRatio - 0.5 - px1,
            0.0, sy, sy * (iy1 + 0.5) + unpad_y0 * kProtoRatio - 0.5 - py1);
        cv::Mat roi_logit;
        cv::warpAffine(crop_logit, roi_logit, M, cv::Size(rw, rh),
                       cv::INTER_LINEAR | cv::WARP_INVERSE_MAP, cv::BORDER_REPLICATE);

        for (int dy = 0; dy < rh; ++dy) {
          const float* src = roi_logit.ptr<float>(dy);
          uint8_t* dst = bin_mask.ptr<uint8_t>(iy1 + dy) + ix1;
          for (int dx = 0; dx < rw; ++dx) {
            if (src[dx] > 0.0f) dst[dx] = 255;
          }
        }
      }

      results.push_back({bx1, by1, bx2, by2, c.score, c.class_id, std::move(bin_mask)});
    }
    return results;
  }

  void draw(cv::Mat& image, const std::vector<SegDetection>& detections) const {
    static const cv::Scalar kPalette[] = {
        {56, 56, 255}, {151, 157, 255}, {31, 112, 255}, {29, 178, 255},
        {49, 210, 207}, {10, 249, 72}, {23, 204, 146}, {134, 219, 61},
        {52, 147, 26}, {187, 212, 0}, {168, 153, 44}, {255, 194, 0},
    };
    constexpr int kNumColors = sizeof(kPalette) / sizeof(kPalette[0]);
    for (const auto& det : detections) {
      const cv::Scalar& color = kPalette[det.class_id % kNumColors];
      if (!det.mask.empty()) {
        const int ix1 = std::clamp(int(std::floor(det.x1)), 0, image.cols);
        const int iy1 = std::clamp(int(std::floor(det.y1)), 0, image.rows);
        const int ix2 = std::clamp(int(std::ceil(det.x2)), 0, image.cols);
        const int iy2 = std::clamp(int(std::ceil(det.y2)), 0, image.rows);
        const uint8_t c0 = static_cast<uint8_t>(0.5 * color[0]);
        const uint8_t c1 = static_cast<uint8_t>(0.5 * color[1]);
        const uint8_t c2 = static_cast<uint8_t>(0.5 * color[2]);
        for (int y = iy1; y < iy2; ++y) {
          const uint8_t* m = det.mask.ptr<uint8_t>(y);
          cv::Vec3b* px = image.ptr<cv::Vec3b>(y);
          for (int x = ix1; x < ix2; ++x) {
            if (m[x]) {
              px[x][0] = static_cast<uint8_t>((px[x][0] >> 1) + c0);
              px[x][1] = static_cast<uint8_t>((px[x][1] >> 1) + c1);
              px[x][2] = static_cast<uint8_t>((px[x][2] >> 1) + c2);
            }
          }
        }
      }
      cv::rectangle(image, cv::Point(int(det.x1), int(det.y1)),
                    cv::Point(int(det.x2), int(det.y2)), color, 2);
      std::string label = std::to_string(det.class_id) + ":" + cv::format("%.2f", det.score);
      cv::putText(image, label, cv::Point(int(det.x1), std::max(15, int(det.y1) - 3)),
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
