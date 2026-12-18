#pragma once
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <string>
#include <vector>
#include "../../common/neon_pack.h"

struct ClsPrediction {
  int class_id;
  float prob;
  float logit;
};

class Yolo26ClsProcessor {
 public:
  static constexpr int kSize = 224;
  static constexpr int kClasses = 1000;
  static constexpr int kInputPixelStride = 3;
  static constexpr size_t kInputBytes = kSize * kSize * kInputPixelStride;

  bool load_labels(const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open()) return false;
    labels_.clear();
    std::string line;
    while (std::getline(in, line)) {
      if (!line.empty() && line.back() == '\r') line.pop_back();
      labels_.push_back(line);
    }
    return !labels_.empty();
  }

  std::string label_name(int class_id) const {
    if (class_id >= 0 && static_cast<size_t>(class_id) < labels_.size()) {
      return labels_[class_id];
    }
    return "class_" + std::to_string(class_id);
  }

  bool prepare(const cv::Mat& image, std::vector<uint8_t>& input,
               size_t input_bytes = kInputBytes, bool planar = true,
               int mode = 0, int pixel_stride = kInputPixelStride) {
    if (image.empty()) return false;
    const float scale = static_cast<float>(kSize) / std::min(image.rows, image.cols);
    const int nw = std::max(kSize, static_cast<int>(std::lround(image.cols * scale)));
    const int nh = std::max(kSize, static_cast<int>(std::lround(image.rows * scale)));
    cv::Mat resized;
    cv::resize(image, resized, cv::Size(nw, nh), 0, 0, cv::INTER_LINEAR);
    const int x0 = (nw - kSize) / 2;
    const int y0 = (nh - kSize) / 2;
    cv::Mat crop = resized(cv::Rect(x0, y0, kSize, kSize));
    yolo26_neon::pack_bgr_quant(crop, input, input_bytes, planar, mode, pixel_stride);
    return true;
  }

  std::vector<ClsPrediction> decode(const int16_t* logits_q, size_t count,
                                    float scale, int topk = 5) const {
    const int n = std::min<int>(kClasses, static_cast<int>(count));
    std::vector<float> vals(n);
    float max_v = -1e30f;
    int i = 0;
#if defined(__ARM_NEON) || defined(__aarch64__)
    float32x4_t v_max = vdupq_n_f32(-1e30f);
    for (; i + 4 <= n; i += 4) {
      float32x4_t vf = vmulq_n_f32(vcvtq_f32_s32(vmovl_s16(vld1_s16(logits_q + i))), scale);
      vst1q_f32(&vals[i], vf);
      v_max = vmaxq_f32(v_max, vf);
    }
    max_v = vmaxvq_f32(v_max);
#endif
    for (; i < n; ++i) {
      vals[i] = logits_q[i] * scale;
      max_v = std::max(max_v, vals[i]);
    }
    double sum_exp = 0.0;
    for (int i = 0; i < n; ++i) sum_exp += std::exp(vals[i] - max_v);

    std::vector<int> idx(n);
    for (int i = 0; i < n; ++i) idx[i] = i;
    const int k = std::min(topk, n);
    std::partial_sort(idx.begin(), idx.begin() + k, idx.end(),
                      [&](int a, int b) { return vals[a] > vals[b]; });

    std::vector<ClsPrediction> out;
    out.reserve(k);
    for (int i = 0; i < k; ++i) {
      int c = idx[i];
      float p = static_cast<float>(std::exp(vals[c] - max_v) / sum_exp);
      out.push_back({c, p, vals[c]});
    }
    return out;
  }

  void draw(cv::Mat& image, const std::vector<ClsPrediction>& preds) const {
    const int lines = std::min<int>(3, static_cast<int>(preds.size()));
    for (int i = 0; i < lines; ++i) {
      char buf[128];
      std::snprintf(buf, sizeof(buf), "#%d %s (%.1f%%)", i + 1,
                    label_name(preds[i].class_id).c_str(), preds[i].prob * 100.0f);
      cv::putText(image, buf, cv::Point(10, 26 + i * 24),
                  cv::FONT_HERSHEY_SIMPLEX, 0.65, cv::Scalar(0, 255, 0), 2);
    }
  }

 private:
  std::vector<std::string> labels_;
};
