#pragma once
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>
#include "../../common/neon_pack.h"

class Yolo26SemProcessor {
 public:
  static constexpr int kWidth = 1024;
  static constexpr int kHeight = 512;
  static constexpr int kOutWidth = 128;
  static constexpr int kOutHeight = 64;
  static constexpr int kClasses = 19;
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

  cv::Mat decode(const int8_t* logits_q, const std::vector<float>& scales,
                 bool is_dwh, int pitch0, int pitch1) const {
    cv::Mat mask(kOutHeight, kOutWidth, CV_8UC1);
    bool uniform_scale = true;
    for (int c = 1; c < kClasses; ++c) {
      if (scales[c] != scales[0]) { uniform_scale = false; break; }
    }
    if (is_dwh) {
      for (int y = 0; y < kOutHeight; ++y) {
        uint8_t* dst = mask.ptr<uint8_t>(y);
        for (int x = 0; x < kOutWidth; ++x) {
          const int8_t* p = logits_q + (y * pitch1 + x) * pitch0;
          int best_c = 0;
          float best_v = p[0] * scales[0];
          for (int c = 1; c < kClasses; ++c) {
            float v = p[c] * scales[c];
            if (v > best_v) { best_v = v; best_c = c; }
          }
          dst[x] = static_cast<uint8_t>(best_c);
        }
      }
    } else {
      const size_t ch_stride = static_cast<size_t>(pitch1) * pitch0;
      for (int y = 0; y < kOutHeight; ++y) {
        uint8_t* dst = mask.ptr<uint8_t>(y);
        const size_t row_off = static_cast<size_t>(y) * pitch0;
        int x = 0;
#if defined(__ARM_NEON) || defined(__aarch64__)
        if (uniform_scale) {
          for (; x + 16 <= kOutWidth; x += 16) {
            int8x16_t bv = vld1q_s8(logits_q + row_off + x);
            uint8x16_t bc = vdupq_n_u8(0);
            for (int c = 1; c < kClasses; ++c) {
              int8x16_t v = vld1q_s8(logits_q + c * ch_stride + row_off + x);
              uint8x16_t gt = vcgtq_s8(v, bv);
              bv = vbslq_s8(gt, v, bv);
              bc = vbslq_u8(gt, vdupq_n_u8(static_cast<uint8_t>(c)), bc);
            }
            vst1q_u8(dst + x, bc);
          }
        } else {
          for (; x + 4 <= kOutWidth; x += 4) {
            float32x4_t bv = vmulq_n_f32(vcvtq_f32_s32(vmovl_s16(vget_low_s16(vmovl_s8(vld1_s8(logits_q + row_off + x))))), scales[0]);
            uint32x4_t bc = vdupq_n_u32(0);
            for (int c = 1; c < kClasses; ++c) {
              float32x4_t v = vmulq_n_f32(vcvtq_f32_s32(vmovl_s16(vget_low_s16(vmovl_s8(vld1_s8(logits_q + c * ch_stride + row_off + x))))), scales[c]);
              uint32x4_t gt = vcgtq_f32(v, bv);
              bv = vbslq_f32(gt, v, bv);
              bc = vbslq_u32(gt, vdupq_n_u32(static_cast<uint32_t>(c)), bc);
            }
            uint32_t bc4[4];
            vst1q_u32(bc4, bc);
            for (int k = 0; k < 4; ++k) dst[x + k] = static_cast<uint8_t>(bc4[k]);
          }
        }
#endif
        for (; x < kOutWidth; ++x) {
          int best_c = 0;
          float best_v = logits_q[row_off + x] * scales[0];
          for (int c = 1; c < kClasses; ++c) {
            float v = logits_q[c * ch_stride + row_off + x] * scales[c];
            if (v > best_v) { best_v = v; best_c = c; }
          }
          dst[x] = static_cast<uint8_t>(best_c);
        }
      }
    }
    return mask;
  }

  void draw(cv::Mat& image, const cv::Mat& mask_lowres) const {
    // Official Cityscapes 19-class BGR palette
    static const uint8_t palette[19][3] = {
        {128, 64, 128},  {232, 35, 244}, {70, 70, 70},   {156, 102, 102},
        {153, 153, 190}, {153, 153, 153},{30, 170, 250}, {0, 220, 220},
        {35, 142, 107},  {152, 251, 152},{180, 130, 70}, {60, 20, 220},
        {0, 0, 255},     {142, 0, 0},    {70, 0, 0},     {100, 60, 0},
        {100, 80, 0},    {230, 0, 0},    {32, 11, 119},
    };
    cv::Mat mask_full;
    cv::resize(mask_lowres, mask_full, image.size(), 0, 0, cv::INTER_NEAREST);
    for (int y = 0; y < image.rows; ++y) {
      uint8_t* row = image.ptr<uint8_t>(y);
      const uint8_t* mrow = mask_full.ptr<uint8_t>(y);
      for (int x = 0; x < image.cols; ++x) {
        uint8_t c = mrow[x] < 19 ? mrow[x] : 0;
        row[3 * x + 0] = static_cast<uint8_t>((row[3 * x + 0] + palette[c][0]) >> 1);
        row[3 * x + 1] = static_cast<uint8_t>((row[3 * x + 1] + palette[c][1]) >> 1);
        row[3 * x + 2] = static_cast<uint8_t>((row[3 * x + 2] + palette[c][2]) >> 1);
      }
    }
  }
};
