// Per-frame stage benchmark and optional COCO keypoints prediction dump.
// Usage: yolo26_pose_bench -m <.meta> --layout whd --list <image list> [-w 10] [--eval-out <preds.json>] [--conf 0.01] [--iou 0.7]
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include "inference_worker.h"
#include "timing.h"
#include "yolo26_pose_processor.h"

static double median(std::vector<double> v) {
  std::sort(v.begin(), v.end());
  const size_t n = v.size();
  return n % 2 ? v[n / 2] : 0.5 * (v[n / 2 - 1] + v[n / 2]);
}

static int parse_image_id(const std::string& path) {
  size_t slash = path.find_last_of("/\\");
  std::string fname = (slash == std::string::npos) ? path : path.substr(slash + 1);
  size_t dot = fname.find_last_of('.');
  if (dot != std::string::npos) fname = fname.substr(0, dot);
  return std::stoi(fname);
}

int main(int argc, char** argv) {
  std::string model_path, list_path, eval_out, layout = "whd";
  int warmup = 10;
  float conf_thres = Yolo26PoseProcessor::kConfidence;
  float iou_thres = Yolo26PoseProcessor::kNmsIou;
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "-m" && i + 1 < argc) model_path = argv[++i];
    else if (arg == "--list" && i + 1 < argc) list_path = argv[++i];
    else if (arg == "--layout" && i + 1 < argc) layout = argv[++i];
    else if (arg == "-w" && i + 1 < argc) warmup = std::stoi(argv[++i]);
    else if (arg == "--eval-out" && i + 1 < argc) eval_out = argv[++i];
    else if (arg == "--conf" && i + 1 < argc) conf_thres = std::stof(argv[++i]);
    else if (arg == "--iou" && i + 1 < argc) iou_thres = std::stof(argv[++i]);
  }
  if (model_path.empty() || list_path.empty()) {
    std::cerr << "usage: yolo26_pose_bench -m <.meta> --layout whd --list <image list> [-w 10] [--eval-out <preds.json>]" << std::endl;
    return 1;
  }
  std::vector<std::string> images;
  {
    std::ifstream in(list_path);
    std::string line;
    while (std::getline(in, line))
      if (!line.empty()) images.push_back(line);
  }
  InferenceWorker worker(model_path, false);
  if (!worker.valid()) {
    std::cerr << "model initialization failed" << std::endl;
    return 4;
  }
  Yolo26PoseProcessor processor;
  Timing timer;
  std::vector<double> pre_ms, inf_ms, post_ms;
  std::vector<uint8_t> input;
  InferenceOutput output;
  std::ofstream json_out;
  bool first_pred = true;
  if (!eval_out.empty()) {
    json_out.open(eval_out);
    json_out << "[" << std::fixed << std::setprecision(4);
  }
  size_t frames = 0;
  for (size_t i = 0; i < images.size(); ++i) {
    cv::Mat image = cv::imread(images[i]);
    if (image.empty()) {
      std::cerr << "cannot read " << images[i] << std::endl;
      return 2;
    }
    timer.start();
    if (!processor.prepare(image, input, Yolo26PoseProcessor::kInputBytes, true, 0, 3)) return 3;
    const double pre = timer.elapsed_ms();

    timer.start();
    if (!worker.run(input, output)) return 5;
    const double inf = timer.elapsed_ms();

    cv::Mat canvas;
    if (eval_out.empty()) canvas = image.clone();
    timer.start();
    const auto detections = processor.decode(
        output.box.data(), output.logits.data(), output.kpts.data(),
        worker.box_pitch(), worker.class_pitch(), worker.kpts_pitch(),
        worker.box_scale(), worker.class_scale(), worker.kpts_scale(),
        image.size(), conf_thres, iou_thres, 100);
    if (eval_out.empty()) processor.draw(canvas, detections);
    const double post = timer.elapsed_ms();

    if (!eval_out.empty()) {
      int img_id = parse_image_id(images[i]);
      for (const auto& d : detections) {
        if (!first_pred) json_out << ",\n";
        first_pred = false;
        json_out << "{\"image_id\":" << img_id
                 << ",\"category_id\":1"
                 << ",\"bbox\":[" << d.x1 << "," << d.y1 << "," << (d.x2 - d.x1) << "," << (d.y2 - d.y1) << "]"
                 << ",\"score\":" << d.score
                 << ",\"keypoints\":[";
        for (int k = 0; k < 17; ++k) {
          if (k > 0) json_out << ",";
          json_out << d.kpts[k].x << "," << d.kpts[k].y << "," << d.kpts[k].conf;
        }
        json_out << "]}";
      }
    }

    if (static_cast<int>(i) < warmup) continue;
    pre_ms.push_back(pre);
    inf_ms.push_back(inf);
    post_ms.push_back(post);
    ++frames;
  }
  if (!eval_out.empty()) {
    json_out << "\n]\n";
    json_out.close();
  }
  if (frames > 0) {
    std::vector<double> total_ms(frames);
    for (size_t i = 0; i < frames; ++i) total_ms[i] = pre_ms[i] + inf_ms[i] + post_ms[i];
    std::cout << "frames: " << frames << std::endl;
    std::cout << "preprocess_median_ms: " << median(pre_ms) << std::endl;
    std::cout << "inference_median_ms: " << median(inf_ms) << std::endl;
    std::cout << "postprocess_median_ms: " << median(post_ms) << std::endl;
    std::cout << "total_median_ms: " << median(total_ms) << std::endl;
  }
  return 0;
}
