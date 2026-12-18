#include <algorithm>
#include <atomic>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <vector>
#include <opencv2/opencv.hpp>
#include "inference_worker.h"
#include "timing.h"
#include "yolo26_obb_processor.h"
static bool dump_tensor(const std::string& path, const std::vector<int16_t>& data) {
  std::ofstream out(path, std::ios::binary);
  out.write(reinterpret_cast<const char*>(data.data()),
            static_cast<std::streamsize>(data.size() * sizeof(int16_t)));
  return static_cast<bool>(out);
}
int main(int argc, char** argv) {
  std::string image_path = "./boats.jpg";
  std::string model_path = "./model/yolo26n-obb.meta";
  std::string output_path = "./yolo26n-obb_inferresult.jpg";
  std::string part2_path;  // --m2: part2 .meta of a 2-part split (-m is then part1)
  std::string raw_input_path;
  std::string dump_input_path;
  std::string dump_output_prefix;
  int parallelism = 1;
  int loop_count = 1;
  float conf = Yolo26ObbProcessor::kConfidence;
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "-i" && i + 1 < argc) image_path = argv[++i];
    else if (arg == "-m" && i + 1 < argc) model_path = argv[++i];
    else if (arg == "--m2" && i + 1 < argc) part2_path = argv[++i];
    else if (arg == "-o" && i + 1 < argc) output_path = argv[++i];
    else if (arg == "-r" && i + 1 < argc) raw_input_path = argv[++i];
    else if (arg == "-d" && i + 1 < argc) dump_input_path = argv[++i];
    else if (arg == "--dump-output" && i + 1 < argc) dump_output_prefix = argv[++i];
    else if (arg == "-p" && i + 1 < argc) parallelism = std::stoi(argv[++i]);
    else if (arg == "-l" && i + 1 < argc) loop_count = std::stoi(argv[++i]);
    else if (arg == "--conf" && i + 1 < argc) conf = std::stof(argv[++i]);
  }
  parallelism = std::clamp(parallelism, 1, 8);
  loop_count = std::max(loop_count, 1);
  Timing total_timer;
  total_timer.start();
  cv::Mat image = cv::imread(image_path);
  if (image.empty()) {
    std::cerr << "cannot read image: " << image_path << std::endl;
    return 2;
  }
  Yolo26ObbProcessor processor;
  std::vector<uint8_t> input;
  Timing timer;
  timer.start();
  if (!processor.prepare(image, input)) return 3;
  if (!raw_input_path.empty()) {
    // Replace the tensor with a raw WHD uint8 input (e.g. the compiler's reference input);
    // letterbox ratio/pad are still taken from -i for drawing.
    std::ifstream raw(raw_input_path, std::ios::binary);
    input.assign(std::istreambuf_iterator<char>(raw), std::istreambuf_iterator<char>());
    if (input.size() != Yolo26ObbProcessor::kInputBytes) {
      std::cerr << "raw input size mismatch: " << input.size() << "/"
                << Yolo26ObbProcessor::kInputBytes << std::endl;
      return 3;
    }
  }
  const double preprocess_ms = timer.elapsed_ms();
  if (!dump_input_path.empty()) {
    std::ofstream dump(dump_input_path, std::ios::binary);
    dump.write(reinterpret_cast<const char*>(input.data()), static_cast<std::streamsize>(input.size()));
  }
  std::vector<std::unique_ptr<InferenceWorker>> workers;
  workers.reserve(parallelism);
  for (int i = 0; i < parallelism; ++i) {
    workers.emplace_back(std::make_unique<InferenceWorker>(model_path, part2_path));
    if (!workers.back()->valid()) {
      std::cerr << "worker " << i << " model initialization failed" << std::endl;
      return 4;
    }
  }
  std::vector<InferenceOutput> outputs(loop_count);
  std::atomic<int> next_job{0};
  std::atomic<bool> failed{false};
  timer.start();
  std::vector<std::thread> threads;
  threads.reserve(parallelism);
  for (int worker_id = 0; worker_id < parallelism; ++worker_id) {
    threads.emplace_back([&, worker_id] {
      while (!failed.load()) {
        const int job = next_job.fetch_add(1);
        if (job >= loop_count) break;
        if (!workers[worker_id]->run(input, outputs[job])) {
          failed.store(true);
          break;
        }
      }
    });
  }
  for (auto& thread : threads) thread.join();
  const double inference_total_ms = timer.elapsed_ms();
  if (failed.load()) return 5;
  if (!dump_output_prefix.empty()) {
    if (!dump_tensor(dump_output_prefix + "_box_dist.bin", outputs[0].box) ||
        !dump_tensor(dump_output_prefix + "_class_logits.bin", outputs[0].logits) ||
        !dump_tensor(dump_output_prefix + "_angle.bin", outputs[0].angle)) return 7;
  }
  const auto& w0 = *workers[0];
  timer.start();
  const auto detections = processor.decode(
      outputs[0].box.data(), w0.box_pitch(), outputs[0].logits.data(), w0.class_pitch(),
      outputs[0].angle.data(), w0.angle_pitch(), w0.box_scale(), w0.class_scale(),
      w0.angle_scale(), image.size(), conf);
  processor.draw(image, detections);
  const double postprocess_ms = timer.elapsed_ms();
  timer.start();
  if (!cv::imwrite(output_path, image)) return 6;
  const double save_ms = timer.elapsed_ms();
  const double total_ms = total_timer.elapsed_ms();
  const double avg_inference_ms = inference_total_ms / loop_count;
  const double throughput_fps = loop_count * 1000.0 / inference_total_ms;
  std::cout << "input_layout: whd (1024x1024x3)" << std::endl;
  std::cout << "output_pitch: box=" << w0.box_pitch() << " class=" << w0.class_pitch()
            << " angle=" << w0.angle_pitch() << std::endl;
  std::cout << "detections: " << detections.size() << std::endl;
  for (const auto& det : detections) {
    std::cout << "  " << Yolo26ObbProcessor::class_name(det.class_id)
              << cv::format(" %.3f cx=%.1f cy=%.1f w=%.1f h=%.1f angle=%.3f", det.score, det.cx,
                            det.cy, det.w, det.h, det.angle)
              << std::endl;
  }
  std::cout << "parallelism: " << parallelism << std::endl;
  std::cout << "loop_count: " << loop_count << std::endl;
  std::cout << "preprocess_ms: " << preprocess_ms << std::endl;
  std::cout << "inference_total_ms: " << inference_total_ms << std::endl;
  std::cout << "avg_inference_ms: " << avg_inference_ms << std::endl;
  std::cout << "throughput_fps: " << throughput_fps << std::endl;
  std::cout << "postprocess_ms: " << postprocess_ms << std::endl;
  std::cout << "save_ms: " << save_ms << std::endl;
  std::cout << "total_ms: " << total_ms << std::endl;
  std::cout << "saved: " << output_path << std::endl;
  return 0;
}
