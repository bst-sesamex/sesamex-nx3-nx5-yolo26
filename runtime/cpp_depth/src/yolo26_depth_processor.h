#pragma once
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>
#include "../../common/neon_pack.h"

class Yolo26DepthProcessor {
 public:
  static constexpr int kWidth = 640;
  static constexpr int kHeight = 640;
  static constexpr int kOutWidth = 640;
  static constexpr int kOutHeight = 640;
  static constexpr int kChannels = 1;
  static constexpr int kInputPixelStride = 3;
  static constexpr size_t kInputBytes = kWidth * kHeight * kInputPixelStride;

  bool prepare(const cv::Mat& image, std::vector<uint8_t>& input,
               size_t input_bytes = kInputBytes, bool planar = true,
               int mode = 0, int pixel_stride = kInputPixelStride) {
    if (image.empty()) return false;
    cv::Mat resized;
    cv::resize(image, resized, cv::Size(kWidth, kHeight), 0, 0, cv::INTER_LINEAR);
    yolo26_neon::pack_bgr_quant(resized, input, input_bytes, planar, mode, pixel_stride);
    return true;
  }

  cv::Mat decode(const int16_t* depth_q, float scale,
                 bool is_dwh, int pitch0, int pitch1) const {
    cv::Mat depth(kOutHeight, kOutWidth, CV_32FC1);
    if (is_dwh) {
      for (int y = 0; y < kOutHeight; ++y) {
        float* dst = depth.ptr<float>(y);
        for (int x = 0; x < kOutWidth; ++x) {
          const int16_t* p = depth_q + (static_cast<size_t>(y) * pitch1 + x) * pitch0;
          dst[x] = static_cast<float>(p[0]) * scale;
        }
      }
    } else {
      for (int y = 0; y < kOutHeight; ++y) {
        float* dst = depth.ptr<float>(y);
        const int16_t* src = depth_q + static_cast<size_t>(y) * pitch0;
        int x = 0;
#if defined(__ARM_NEON) || defined(__aarch64__)
        for (; x + 8 <= kOutWidth; x += 8) {
          int16x8_t q = vld1q_s16(src + x);
          vst1q_f32(dst + x, vmulq_n_f32(vcvtq_f32_s32(vmovl_s16(vget_low_s16(q))), scale));
          vst1q_f32(dst + x + 4, vmulq_n_f32(vcvtq_f32_s32(vmovl_s16(vget_high_s16(q))), scale));
        }
#endif
        for (; x < kOutWidth; ++x) {
          dst[x] = static_cast<float>(src[x]) * scale;
        }
      }
    }
    return depth;
  }

  void draw(cv::Mat& image, const cv::Mat& depth) const {
    double min_val = 0.0, max_val = 0.0;
    cv::minMaxLoc(depth, &min_val, &max_val);
    cv::Mat norm;
    if (max_val > min_val) {
      depth.convertTo(norm, CV_8UC1, 255.0 / (max_val - min_val),
                      -min_val * 255.0 / (max_val - min_val));
    } else {
      norm = cv::Mat::zeros(depth.size(), CV_8UC1);
    }
    cv::Mat color;
    cv::applyColorMap(norm, color, cv::COLORMAP_INFERNO);
    cv::resize(color, image, image.size(), 0, 0, cv::INTER_LINEAR);
  }
};
