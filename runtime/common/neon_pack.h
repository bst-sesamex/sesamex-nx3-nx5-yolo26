#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <vector>
#include <opencv2/core.hpp>

#if defined(__ARM_NEON) || defined(__aarch64__)
#include <arm_neon.h>
#endif

namespace yolo26_neon {

inline void pack_bgr_quant(const cv::Mat& img, std::vector<uint8_t>& input,
                           size_t input_bytes, bool planar, int mode, int pixel_stride) {
  const int width = img.cols;
  const int height = img.rows;
  input.assign(input_bytes, 0);
  const int qscale = (mode == 2) ? 127 : ((mode == 3) ? 1 : 128);
  const int red_ch = (mode == 1) ? 0 : 2;
  const int blue_ch = (mode == 1) ? 2 : 0;
  const size_t plane = static_cast<size_t>(width) * static_cast<size_t>(height);

  uint8_t lut[256];
  for (int v = 0; v < 256; ++v) {
    lut[v] = static_cast<uint8_t>(std::lround(v * qscale / 255.0));
  }

  uint8_t* p0 = input.data();
  uint8_t* p1 = p0 + plane;
  uint8_t* p2 = p0 + 2 * plane;

  for (int y = 0; y < height; ++y) {
    const uint8_t* row = img.ptr<uint8_t>(y);
    const size_t row_off = static_cast<size_t>(y) * static_cast<size_t>(width);
    int x = 0;
#if defined(__ARM_NEON) || defined(__aarch64__)
    for (; x + 16 <= width; x += 16) {
      uint8x16x3_t v = vld3q_u8(row + 3 * x);
      uint8x16_t vr = v.val[red_ch];
      uint8x16_t vg = v.val[1];
      uint8x16_t vb = v.val[blue_ch];
      if (qscale == 128) {
        vr = vrshrq_n_u8(vr, 1);
        vg = vrshrq_n_u8(vg, 1);
        vb = vrshrq_n_u8(vb, 1);
      } else if (qscale == 127) {
        vr = vshrq_n_u8(vr, 1);
        vg = vshrq_n_u8(vg, 1);
        vb = vshrq_n_u8(vb, 1);
      } else {
        vr = vshrq_n_u8(vr, 7);
        vg = vshrq_n_u8(vg, 7);
        vb = vshrq_n_u8(vb, 7);
      }
      if (planar) {
        vst1q_u8(p0 + row_off + x, vr);
        vst1q_u8(p1 + row_off + x, vg);
        vst1q_u8(p2 + row_off + x, vb);
      } else if (pixel_stride == 3) {
        uint8x16x3_t out3;
        out3.val[0] = vr;
        out3.val[1] = vg;
        out3.val[2] = vb;
        vst3q_u8(p0 + (row_off + x) * 3, out3);
      } else {
        uint8_t br[16], bg[16], bb[16];
        vst1q_u8(br, vr);
        vst1q_u8(bg, vg);
        vst1q_u8(bb, vb);
        for (int k = 0; k < 16; ++k) {
          uint8_t* dst = p0 + (row_off + x + k) * pixel_stride;
          dst[0] = br[k];
          dst[1] = bg[k];
          dst[2] = bb[k];
        }
      }
    }
#endif
    for (; x < width; ++x) {
      const uint8_t* pixel = row + 3 * x;
      const uint8_t r = lut[pixel[red_ch]];
      const uint8_t g = lut[pixel[1]];
      const uint8_t b = lut[pixel[blue_ch]];
      if (planar) {
        p0[row_off + x] = r;
        p1[row_off + x] = g;
        p2[row_off + x] = b;
      } else {
        uint8_t* dst = p0 + (row_off + x) * pixel_stride;
        dst[0] = r;
        dst[1] = g;
        dst[2] = b;
      }
    }
  }
}

inline int16_t max_int16_80(const int16_t* row) {
#if defined(__ARM_NEON) || defined(__aarch64__)
  int16x8_t m = vmaxq_s16(vld1q_s16(row + 0), vld1q_s16(row + 8));
  m = vmaxq_s16(m, vld1q_s16(row + 16));
  m = vmaxq_s16(m, vld1q_s16(row + 24));
  m = vmaxq_s16(m, vld1q_s16(row + 32));
  m = vmaxq_s16(m, vld1q_s16(row + 40));
  m = vmaxq_s16(m, vld1q_s16(row + 48));
  m = vmaxq_s16(m, vld1q_s16(row + 56));
  m = vmaxq_s16(m, vld1q_s16(row + 64));
  m = vmaxq_s16(m, vld1q_s16(row + 72));
  return vmaxvq_s16(m);
#else
  int16_t mx = row[0];
  for (int c = 1; c < 80; ++c) mx = std::max(mx, row[c]);
  return mx;
#endif
}

inline int16_t max_int16_n(const int16_t* row, int n) {
#if defined(__ARM_NEON) || defined(__aarch64__)
  int16_t mx = INT16_MIN;
  int i = 0;
  if (n >= 8) {
    int16x8_t m = vld1q_s16(row);
    for (i = 8; i + 8 <= n; i += 8) m = vmaxq_s16(m, vld1q_s16(row + i));
    mx = vmaxvq_s16(m);
  } else if (n > 0) {
    mx = row[0];
    i = 1;
  }
  for (; i < n; ++i) mx = std::max(mx, row[i]);
  return mx;
#else
  int16_t mx = row[0];
  for (int i = 1; i < n; ++i) mx = std::max(mx, row[i]);
  return mx;
#endif
}

inline int32_t dot_i16_32(const int16_t* a, const int16_t* b) {
#if defined(__ARM_NEON) || defined(__aarch64__)
  int32x4_t s0 = vmull_s16(vld1_s16(a + 0), vld1_s16(b + 0));
  s0 = vmlal_s16(s0, vld1_s16(a + 4), vld1_s16(b + 4));
  s0 = vmlal_s16(s0, vld1_s16(a + 8), vld1_s16(b + 8));
  s0 = vmlal_s16(s0, vld1_s16(a + 12), vld1_s16(b + 12));
  s0 = vmlal_s16(s0, vld1_s16(a + 16), vld1_s16(b + 16));
  s0 = vmlal_s16(s0, vld1_s16(a + 20), vld1_s16(b + 20));
  s0 = vmlal_s16(s0, vld1_s16(a + 24), vld1_s16(b + 24));
  s0 = vmlal_s16(s0, vld1_s16(a + 28), vld1_s16(b + 28));
  return vaddvq_s32(s0);
#else
  int32_t acc = 0;
  for (int m = 0; m < 32; ++m) acc += static_cast<int32_t>(a[m]) * static_cast<int32_t>(b[m]);
  return acc;
#endif
}

}  // namespace yolo26_neon
