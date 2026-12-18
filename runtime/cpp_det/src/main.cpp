#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <fstream>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include <opencv2/opencv.hpp>

#include "inference_worker.h"
#include "timing.h"
#include "yolo26m_processor.h"

int main(int argc, char** argv) {
  std::string image_path = "./bus.jpg";
  std::string model_path = "./model/yolo26m_e2e.meta";
  std::string part2_path;  // --m2 <part2.meta>: run -m as part1 of a 2-part split
  std::string output_path = "./inferresult.jpg";
  std::string raw_input_path;
  std::string dump_input_path;
  // --layout auto  : 16-byte DWH input if the model path contains "yolo26n", else compact 3-channel (default)
  // --layout dwh16 : 16-byte DWH input (640*640*16 = 6.55 MB)
  // --layout whd   : compact 3-channel WHD/planar input (640*640*3 = 1.23 MB)
  std::string layout = "auto";
  int parallelism = 2;
  int loop_count = 1;

  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--layout" && i + 1 < argc) layout = argv[++i];
    else if (arg == "-i" && i + 1 < argc) image_path = argv[++i];
    else if (arg == "-m" && i + 1 < argc) model_path = argv[++i];
    else if (arg == "--m2" && i + 1 < argc) part2_path = argv[++i];
    else if (arg == "-o" && i + 1 < argc) output_path = argv[++i];
    else if (arg == "-r" && i + 1 < argc) raw_input_path = argv[++i];
    else if (arg == "-d" && i + 1 < argc) dump_input_path = argv[++i];
    else if (arg == "-p" && i + 1 < argc) parallelism = std::stoi(argv[++i]);
    else if (arg == "-l" && i + 1 < argc) loop_count = std::stoi(argv[++i]);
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

  bool dwh16 = false;
  if (layout == "dwh16") dwh16 = true;
  else if (layout == "whd") dwh16 = false;
  else if (layout == "auto") dwh16 = model_path.find("yolo26n") != std::string::npos;
  else {
    std::cerr << "unknown --layout " << layout << " (use auto, dwh16 or whd)" << std::endl;
    return 1;
  }
  const size_t input_bytes = dwh16 ? Yolo26mProcessor::kSize * Yolo26mProcessor::kSize * 16
                                   : Yolo26mProcessor::kInputBytes;
  const bool planar = !dwh16;
  const int pixel_stride = dwh16 ? 16 : 3;

  Yolo26mProcessor processor;
  std::vector<uint8_t> input;
  Timing timer;
  timer.start();
  if (!raw_input_path.empty()) {
    std::ifstream raw(raw_input_path, std::ios::binary);
    input.assign(std::istreambuf_iterator<char>(raw), std::istreambuf_iterator<char>());
    if (input.size() != input_bytes) {
      std::cerr << "raw input size mismatch: " << input.size() << "/" << input_bytes << std::endl;
      return 3;
    }
  } else if (!processor.prepare(image, input, input_bytes, planar, 0, pixel_stride)) {
    return 3;
  }
  const double preprocess_ms = timer.elapsed_ms();
  if (!dump_input_path.empty()) {
    std::ofstream dump(dump_input_path, std::ios::binary);
    dump.write(reinterpret_cast<const char*>(input.data()), static_cast<std::streamsize>(input.size()));
  }

  std::vector<std::unique_ptr<InferenceWorker>> workers;
  workers.reserve(parallelism);
  for (int i = 0; i < parallelism; ++i) {
    workers.emplace_back(std::make_unique<InferenceWorker>(model_path, dwh16, part2_path));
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

  timer.start();
  const auto detections = processor.decode(
      outputs[0].box.data(), outputs[0].logits.data(),
      workers[0]->box_scale(), workers[0]->class_scale(), image.size());
  processor.draw(image, detections);
  const double postprocess_ms = timer.elapsed_ms();

  timer.start();
  if (!cv::imwrite(output_path, image)) return 6;
  const double save_ms = timer.elapsed_ms();

  const double total_ms = total_timer.elapsed_ms();
  const double avg_inference_ms = inference_total_ms / loop_count;
  const double throughput_fps = loop_count * 1000.0 / inference_total_ms;

  std::cout << "input_layout: " << (dwh16 ? "dwh16 (640x640x16)" : "whd (640x640x3)") << std::endl;
  std::cout << "detections: " << detections.size() << std::endl;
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
