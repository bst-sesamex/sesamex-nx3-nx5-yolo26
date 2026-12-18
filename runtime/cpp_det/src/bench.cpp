// Per-frame stage benchmark: preprocess, inference (run + wait), postprocess (decode + draw).
// One image per frame, single thread. Image decoding and saving are not timed.
// Usage: yolo26_bench -m <.meta> [--m2 <part2.meta>] --layout whd --list <image list> [-w 10]
// With --m2, -m is part1 of a 2-part split; inference covers part1, the inter-part copy and part2.
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "inference_worker.h"
#include "timing.h"
#include "yolo26m_processor.h"

static double median(std::vector<double> v) {
  std::sort(v.begin(), v.end());
  const size_t n = v.size();
  return n % 2 ? v[n / 2] : 0.5 * (v[n / 2 - 1] + v[n / 2]);
}

int main(int argc, char** argv) {
  std::string model_path, part2_path, list_path, layout = "whd";
  int warmup = 10;
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "-m" && i + 1 < argc) model_path = argv[++i];
    else if (arg == "--m2" && i + 1 < argc) part2_path = argv[++i];
    else if (arg == "--list" && i + 1 < argc) list_path = argv[++i];
    else if (arg == "--layout" && i + 1 < argc) layout = argv[++i];
    else if (arg == "-w" && i + 1 < argc) warmup = std::stoi(argv[++i]);
  }
  if (model_path.empty() || list_path.empty()) {
    std::cerr << "usage: yolo26_bench -m <.meta> [--m2 <part2.meta>] --layout whd --list <image list> [-w 10]" << std::endl;
    return 1;
  }
  if (layout != "whd") {
    std::cerr << "only --layout whd is supported by this benchmark" << std::endl;
    return 1;
  }
  std::vector<std::string> images;
  {
    std::ifstream in(list_path);
    std::string line;
    while (std::getline(in, line))
      if (!line.empty()) images.push_back(line);
  }
  InferenceWorker worker(model_path, false, part2_path);
  if (!worker.valid()) {
    std::cerr << "model initialization failed" << std::endl;
    return 4;
  }
  Yolo26mProcessor processor;
  Timing timer;
  std::vector<double> pre_ms, inf_ms, post_ms;
  std::vector<uint8_t> input;
  InferenceOutput output;
  size_t frames = 0;
  for (size_t i = 0; i < images.size(); ++i) {
    cv::Mat image = cv::imread(images[i]);
    if (image.empty()) {
      std::cerr << "cannot read " << images[i] << std::endl;
      return 2;
    }
    timer.start();
    if (!processor.prepare(image, input, Yolo26mProcessor::kInputBytes, true, 0, 3)) return 3;
    const double pre = timer.elapsed_ms();

    timer.start();
    if (!worker.run(input, output)) return 5;
    const double inf = timer.elapsed_ms();

    cv::Mat canvas = image.clone();
    timer.start();
    const auto detections = processor.decode(output.box.data(), output.logits.data(),
                                             worker.box_scale(), worker.class_scale(), canvas.size());
    processor.draw(canvas, detections);
    const double post = timer.elapsed_ms();

    if (static_cast<int>(i) < warmup) continue;
    pre_ms.push_back(pre);
    inf_ms.push_back(inf);
    post_ms.push_back(post);
    ++frames;
  }
  std::vector<double> total_ms(frames);
  for (size_t i = 0; i < frames; ++i) total_ms[i] = pre_ms[i] + inf_ms[i] + post_ms[i];
  std::cout << "frames: " << frames << std::endl;
  std::cout << "preprocess_median_ms: " << median(pre_ms) << std::endl;
  std::cout << "inference_median_ms: " << median(inf_ms) << std::endl;
  std::cout << "postprocess_median_ms: " << median(post_ms) << std::endl;
  std::cout << "total_median_ms: " << median(total_ms) << std::endl;
  return 0;
}
