#include <algorithm>
#include <atomic>
#include <cstdint>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include <opencv2/opencv.hpp>

#include "inference_worker.h"
#include "timing.h"
#include "yolo26_sem_processor.h"

int main(int argc, char** argv) {
  std::string image_path = "../../test_data/inference_512x1024.jpg";
  std::string model_path = "../../model/c1200/yolo26n-sem-c1200/yolo26n-sem.meta";
  std::string output_path = "../../test_data/yolo26n-sem_inferresult.jpg";
  std::string layout = "whd";
  int parallelism = 1;
  int loop_count = 1;

  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--layout" && i + 1 < argc) layout = argv[++i];
    else if (arg == "-i" && i + 1 < argc) image_path = argv[++i];
    else if (arg == "-m" && i + 1 < argc) model_path = argv[++i];
    else if (arg == "-o" && i + 1 < argc) output_path = argv[++i];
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

  bool dwh16 = (layout == "dwh16");
  const size_t input_bytes = dwh16 ? Yolo26SemProcessor::kWidth * Yolo26SemProcessor::kHeight * 16
                                   : Yolo26SemProcessor::kInputBytes;
  const bool planar = !dwh16;
  const int pixel_stride = dwh16 ? 16 : 3;

  Yolo26SemProcessor processor;
  std::vector<uint8_t> input;
  Timing timer;
  timer.start();
  if (!processor.prepare(image, input, input_bytes, planar, 0, pixel_stride)) return 3;
  const double preprocess_ms = timer.elapsed_ms();

  std::vector<std::unique_ptr<InferenceWorker>> workers;
  workers.reserve(parallelism);
  for (int i = 0; i < parallelism; ++i) {
    workers.emplace_back(std::make_unique<InferenceWorker>(model_path, dwh16));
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
  cv::Mat mask = processor.decode(outputs[0].logits.data(),
                                  workers[0]->channel_scales(),
                                  workers[0]->is_dwh(),
                                  workers[0]->pitch0(),
                                  workers[0]->pitch1());
  processor.draw(image, mask);
  const double postprocess_ms = timer.elapsed_ms();

  if (!cv::imwrite(output_path, image)) {
    std::cerr << "failed to write output image: " << output_path << std::endl;
    return 6;
  }

  bool seen[19] = {false};
  int unique_classes = 0;
  for (int y = 0; y < mask.rows; ++y) {
    const uint8_t* row = mask.ptr<uint8_t>(y);
    for (int x = 0; x < mask.cols; ++x) {
      if (row[x] < 19 && !seen[row[x]]) { seen[row[x]] = true; ++unique_classes; }
    }
  }
  std::cout << "unique_classes: " << unique_classes
            << ", preprocess_ms: " << preprocess_ms
            << ", inference_ms: " << (inference_total_ms / loop_count)
            << ", postprocess_ms: " << postprocess_ms
            << ", total_ms: " << total_timer.elapsed_ms() << std::endl;
  return 0;
}
