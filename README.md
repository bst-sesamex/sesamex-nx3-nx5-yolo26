English | [简体中文](./README_cn.md)

# YOLO26

Supported platforms: **NX-3000-D008-M** and **NX-5000-D016-M**.

Ultralytics YOLO26 multi-task family covering object detection, instance segmentation, pose estimation, image classification, oriented bounding box (OBB), semantic segmentation and monocular depth estimation (all 5 scales n/s/m/l/x across all 7 tasks). Models are compiled with BSTNNX 8.3.1 for both platforms. This repository provides the compiled packages, Python and C++ samples, conversion configs and test reports.

## Overview

- **Task**: Object detection / Instance segmentation / Pose estimation / Image classification / OBB / Semantic segmentation / Depth estimation
- **Paper / Reference**: https://github.com/ultralytics/ultralytics
- **Upstream**: [ultralytics/ultralytics](https://github.com/ultralytics/ultralytics)
- **Toolchain**: BSTNNX 8.3.1 (`8.3.1-de1720ad`)
- **Board runtime**: libbsnnrt 0.13.0

Training code is not part of this repository.

### Deployment notes

- `det` / `seg` / `pose` / `depth`: 640x640 RGB letterbox/resize input (WHD INT8); `l` and `x` are split into two NPU parts (`part1` + `part2`) for CMA/buffer fit.
- `cls`: 224x224 RGB classification input (WHD INT8), 1000 ImageNet classes.
- `obb`: 1024x1024 RGB rotated-box detection input (WHD INT8), 15 DOTAv1 classes; `l` and `x` are two-part models (on NX-3000-D008-M with 928 MiB CMA, load/share internal memory sequentially).
- `sem`: 1024x512 RGB semantic segmentation input (WHD INT8), 19 Cityscapes classes.
- All five `depth` sizes include packages for both platforms. In `n`, `l-part2` and `x-part2`, the final Add runs on the DSP.

## Supported models

| Model | Task | Input | Parts | NX-3000-D008-M (FPS) | NX-5000-D016-M (FPS) |
|-|-|-|-:|-:|-:|
| `yolo26n-det` | Object detection | 1x3x640x640 | 1 | [31.86](benchmarks/a1000/yolo26n-det-a1000/detect.md) | [65.68](benchmarks/c1200/yolo26n-det-c1200/detect.md) |
| `yolo26s-det` | Object detection | 1x3x640x640 | 1 | [26.66](benchmarks/a1000/yolo26s-det-a1000/detect.md) | [47.76](benchmarks/c1200/yolo26s-det-c1200/detect.md) |
| `yolo26m-det` | Object detection | 1x3x640x640 | 1 | [16.87](benchmarks/a1000/yolo26m-det-a1000/detect.md) | [29.34](benchmarks/c1200/yolo26m-det-c1200/detect.md) |
| `yolo26l-det` | Object detection | 1x3x640x640 | 2 | 11.42 ([1](benchmarks/a1000/yolo26l-det-part1-a1000/detect.md) + [2](benchmarks/a1000/yolo26l-det-part2-a1000/detect.md)) | 21.73 ([1](benchmarks/c1200/yolo26l-det-part1-c1200/detect.md) + [2](benchmarks/c1200/yolo26l-det-part2-c1200/detect.md)) |
| `yolo26x-det` | Object detection | 1x3x640x640 | 2 | 8.06 ([1](benchmarks/a1000/yolo26x-det-part1-a1000/detect.md) + [2](benchmarks/a1000/yolo26x-det-part2-a1000/detect.md)) | 14.17 ([1](benchmarks/c1200/yolo26x-det-part1-c1200/detect.md) + [2](benchmarks/c1200/yolo26x-det-part2-c1200/detect.md)) |
| `yolo26n-seg` | Instance segmentation | 1x3x640x640 | 1 | [29.31](benchmarks/a1000/yolo26n-seg-a1000/segment.md) | [63.17](benchmarks/c1200/yolo26n-seg-c1200/segment.md) |
| `yolo26s-seg` | Instance segmentation | 1x3x640x640 | 1 | [23.38](benchmarks/a1000/yolo26s-seg-a1000/segment.md) | [42.65](benchmarks/c1200/yolo26s-seg-c1200/segment.md) |
| `yolo26m-seg` | Instance segmentation | 1x3x640x640 | 1 | [14.81](benchmarks/a1000/yolo26m-seg-a1000/segment.md) | [26.65](benchmarks/c1200/yolo26m-seg-c1200/segment.md) |
| `yolo26l-seg` | Instance segmentation | 1x3x640x640 | 2 | 10.83 ([1](benchmarks/a1000/yolo26l-seg-part1-a1000/segment.md) + [2](benchmarks/a1000/yolo26l-seg-part2-a1000/segment.md)) | 19.45 ([1](benchmarks/c1200/yolo26l-seg-part1-c1200/segment.md) + [2](benchmarks/c1200/yolo26l-seg-part2-c1200/segment.md)) |
| `yolo26x-seg` | Instance segmentation | 1x3x640x640 | 2 | 7.43 ([1](benchmarks/a1000/yolo26x-seg-part1-a1000/segment.md) + [2](benchmarks/a1000/yolo26x-seg-part2-a1000/segment.md)) | 12.43 ([1](benchmarks/c1200/yolo26x-seg-part1-c1200/segment.md) + [2](benchmarks/c1200/yolo26x-seg-part2-c1200/segment.md)) |
| `yolo26n-pose` | Pose estimation | 1x3x640x640 | 1 | [31.57](benchmarks/a1000/yolo26n-pose-a1000/pose.md) | [65.45](benchmarks/c1200/yolo26n-pose-c1200/pose.md) |
| `yolo26s-pose` | Pose estimation | 1x3x640x640 | 1 | [25.31](benchmarks/a1000/yolo26s-pose-a1000/pose.md) | [44.70](benchmarks/c1200/yolo26s-pose-c1200/pose.md) |
| `yolo26m-pose` | Pose estimation | 1x3x640x640 | 1 | [16.80](benchmarks/a1000/yolo26m-pose-a1000/pose.md) | [29.18](benchmarks/c1200/yolo26m-pose-c1200/pose.md) |
| `yolo26l-pose` | Pose estimation | 1x3x640x640 | 2 | 12.00 ([1](benchmarks/a1000/yolo26l-pose-part1-a1000/pose.md) + [2](benchmarks/a1000/yolo26l-pose-part2-a1000/pose.md)) | 21.36 ([1](benchmarks/c1200/yolo26l-pose-part1-c1200/pose.md) + [2](benchmarks/c1200/yolo26l-pose-part2-c1200/pose.md)) |
| `yolo26x-pose` | Pose estimation | 1x3x640x640 | 2 | 8.58 ([1](benchmarks/a1000/yolo26x-pose-part1-a1000/pose.md) + [2](benchmarks/a1000/yolo26x-pose-part2-a1000/pose.md)) | 13.97 ([1](benchmarks/c1200/yolo26x-pose-part1-c1200/pose.md) + [2](benchmarks/c1200/yolo26x-pose-part2-c1200/pose.md)) |
| `yolo26n-cls` | Image classification | 1x3x224x224 | 1 | [247.27](benchmarks/a1000/yolo26n-cls-a1000/classify.md) | [442.39](benchmarks/c1200/yolo26n-cls-c1200/classify.md) |
| `yolo26s-cls` | Image classification | 1x3x224x224 | 1 | [211.39](benchmarks/a1000/yolo26s-cls-a1000/classify.md) | [349.45](benchmarks/c1200/yolo26s-cls-c1200/classify.md) |
| `yolo26m-cls` | Image classification | 1x3x224x224 | 1 | [134.24](benchmarks/a1000/yolo26m-cls-a1000/classify.md) | [225.35](benchmarks/c1200/yolo26m-cls-c1200/classify.md) |
| `yolo26l-cls` | Image classification | 1x3x224x224 | 1 | [91.35](benchmarks/a1000/yolo26l-cls-a1000/classify.md) | [156.34](benchmarks/c1200/yolo26l-cls-c1200/classify.md) |
| `yolo26x-cls` | Image classification | 1x3x224x224 | 1 | [65.28](benchmarks/a1000/yolo26x-cls-a1000/classify.md) | [102.68](benchmarks/c1200/yolo26x-cls-c1200/classify.md) |
| `yolo26n-obb` | Oriented object detection | 1x3x1024x1024 | 1 | [12.82](benchmarks/a1000/yolo26n-obb-a1000/obb.md) | [27.54](benchmarks/c1200/yolo26n-obb-c1200/obb.md) |
| `yolo26s-obb` | Oriented object detection | 1x3x1024x1024 | 1 | [9.93](benchmarks/a1000/yolo26s-obb-a1000/obb.md) | [18.23](benchmarks/c1200/yolo26s-obb-c1200/obb.md) |
| `yolo26m-obb` | Oriented object detection | 1x3x1024x1024 | 1 | [6.56](benchmarks/a1000/yolo26m-obb-a1000/obb.md) | [12.16](benchmarks/c1200/yolo26m-obb-c1200/obb.md) |
| `yolo26l-obb` | Oriented object detection | 1x3x1024x1024 | 2 | 4.54 ([1](benchmarks/a1000/yolo26l-obb-part1-a1000/obb.md) + [2](benchmarks/a1000/yolo26l-obb-part2-a1000/obb.md)) | 8.79 ([1](benchmarks/c1200/yolo26l-obb-part1-c1200/obb.md) + [2](benchmarks/c1200/yolo26l-obb-part2-c1200/obb.md)) |
| `yolo26x-obb` | Oriented object detection | 1x3x1024x1024 | 2 | 3.34 ([1](benchmarks/a1000/yolo26x-obb-part1-a1000/obb.md) + [2](benchmarks/a1000/yolo26x-obb-part2-a1000/obb.md)) | 5.45 ([1](benchmarks/c1200/yolo26x-obb-part1-c1200/obb.md) + [2](benchmarks/c1200/yolo26x-obb-part2-c1200/obb.md)) |
| `yolo26n-sem` | Semantic segmentation | 1x3x512x1024 | 1 | [31.83](benchmarks/a1000/yolo26n-sem-a1000/semseg.md) | [75.69](benchmarks/c1200/yolo26n-sem-c1200/semseg.md) |
| `yolo26s-sem` | Semantic segmentation | 1x3x512x1024 | 1 | [25.69](benchmarks/a1000/yolo26s-sem-a1000/semseg.md) | [51.14](benchmarks/c1200/yolo26s-sem-c1200/semseg.md) |
| `yolo26m-sem` | Semantic segmentation | 1x3x512x1024 | 1 | [16.08](benchmarks/a1000/yolo26m-sem-a1000/semseg.md) | [31.25](benchmarks/c1200/yolo26m-sem-c1200/semseg.md) |
| `yolo26l-sem` | Semantic segmentation | 1x3x512x1024 | 1 | [10.75](benchmarks/a1000/yolo26l-sem-a1000/semseg.md) | [21.72](benchmarks/c1200/yolo26l-sem-c1200/semseg.md) |
| `yolo26x-sem` | Semantic segmentation | 1x3x512x1024 | 1 | [8.08](benchmarks/a1000/yolo26x-sem-a1000/semseg.md) | [13.52](benchmarks/c1200/yolo26x-sem-c1200/semseg.md) |
| `yolo26n-depth` | Depth estimation | 1x3x640x640 | 1 | [20.22](benchmarks/a1000/yolo26n-depth-a1000/depth.md) | [35.68](benchmarks/c1200/yolo26n-depth-c1200/depth.md) |
| `yolo26s-depth` | Depth estimation | 1x3x640x640 | 1 | [17.87](benchmarks/a1000/yolo26s-depth-a1000/depth.md) | [29.31](benchmarks/c1200/yolo26s-depth-c1200/depth.md) |
| `yolo26m-depth` | Depth estimation | 1x3x640x640 | 1 | [13.51](benchmarks/a1000/yolo26m-depth-a1000/depth.md) | [22.38](benchmarks/c1200/yolo26m-depth-c1200/depth.md) |
| `yolo26l-depth` | Depth estimation | 1x3x640x640 | 2 | 10.20 ([1](benchmarks/a1000/yolo26l-depth-part1-a1000/depth.md) + [2](benchmarks/a1000/yolo26l-depth-part2-a1000/depth.md)) | 17.32 ([1](benchmarks/c1200/yolo26l-depth-part1-c1200/depth.md) + [2](benchmarks/c1200/yolo26l-depth-part2-c1200/depth.md)) |
| `yolo26x-depth` | Depth estimation | 1x3x640x640 | 2 | 7.70 ([1](benchmarks/a1000/yolo26x-depth-part1-a1000/depth.md) + [2](benchmarks/a1000/yolo26x-depth-part2-a1000/depth.md)) | 12.33 ([1](benchmarks/c1200/yolo26x-depth-part1-c1200/depth.md) + [2](benchmarks/c1200/yolo26x-depth-part2-c1200/depth.md)) |

The NX-3000-D008-M figures for `yolo26m-obb` come from the repeat benchmark.

Each package runs with random inputs and batch size 1. After one warm-up, a monotonic clock on the board measures only `bsnn_run` and `bsnn_wait`. Input copies, explicit memory synchronization and CPU pre- and post-processing are excluded. Each of three rounds averages N calls. The reported latency is the median of the three round means. Equivalent FPS is 1000 divided by latency in milliseconds. Single-package rates use the unrounded latency. Split-model sums use the displayed millisecond values. Stability is measured separately. For split models, each package contributes its independently measured latency once. This sum excludes inter-stage processing and repeated calls. It does not measure full task throughput. [Method](./evaluator/README.md)

## Accuracy

Execution, tensor agreement and task accuracy are separate checks. Cosine similarity on calibration inputs covers only the indicated graph and does not establish segmentation or depth accuracy on held-out data. A dash denotes an unreported result. COCO entries without a sample count and selection rule should not be treated as full validation scores.

| Model | Dataset | Metric | FP32 (ONNX Runtime) | NX-3000-D008-M (INT8) | NX-5000-D016-M (INT8) |
|-|-|-|-:|-:|-:|
| `yolo26n-det` | COCO val2017 | box mAP50-95 | - | 0.3407 | 0.3402 |
| `yolo26s-det` | COCO val2017 | box mAP50-95 | - | 0.3909 | 0.4229 |
| `yolo26m-det` | COCO val2017 | box mAP50-95 | - | 0.4155 | 0.5068 |
| `yolo26l-det` | COCO val2017 | box mAP50-95 | - | 0.4516 | 0.4398 |
| `yolo26x-det` | COCO val2017 | box mAP50-95 | - | 0.4767 | 0.4537 |
| `yolo26n-seg` | COCO val2017 (subset) | segm mAP50-95 | 0.376 | - | 0.317 |
| `yolo26s-seg` | COCO val2017 (subset) | segm mAP50-95 | 0.420 | - | 0.363 |
| `yolo26m-seg` | COCO val2017 (subset) | segm mAP50-95 | 0.461 | - | 0.381 |
| `yolo26n-pose` | COCO val2017 (subset) | kpt mAP50-95 | 0.551 | - | 0.439 |
| `yolo26s-pose` | COCO val2017 (subset) | kpt mAP50-95 | 0.613 | - | 0.513 |
| `yolo26m-pose` | COCO val2017 (subset) | kpt mAP50-95 | 0.677 | - | 0.573 |
| `yolo26n-obb` | DOTAv1 val tiles | OBB mAP50-95 | 0.641 | - | 0.551 |
| `yolo26s-obb` | DOTAv1 val tiles | OBB mAP50-95 | 0.651 | - | 0.563 |
| `yolo26m-obb` | DOTAv1 val tiles | OBB mAP50-95 | 0.654 | - | 0.594 |
| `yolo26l-obb` | DOTAv1 val tiles | OBB mAP50-95 | 0.657 | - | 0.606 |
| `yolo26x-obb` | DOTAv1 val tiles | OBB mAP50-95 | 0.662 | - | 0.606 |
| `yolo26n-cls` | Stage 301 calib | Logits cosine | 1.000 | 0.9669 | - |
| `yolo26s-cls` | Stage 301 calib | Logits cosine | 1.000 | 0.9756 | - |
| `yolo26m-cls` | Stage 301 calib | Logits cosine | 1.000 | 0.9852 | - |
| `yolo26l-cls` | Stage 301 calib | Logits cosine | 1.000 | 0.9901 | - |
| `yolo26x-cls` | Stage 301 calib | Logits cosine | 1.000 | 0.9939 | - |
| `yolo26n-sem` | Stage 301 calib | Logits cosine | 1.000 | 0.9950 | 0.9980 |
| `yolo26s-sem` | Stage 301 calib | Logits cosine | 1.000 | 0.9956 | 0.9982 |
| `yolo26m-sem` | Stage 301 calib | Logits cosine | 1.000 | 0.9975 | 0.9988 |
| `yolo26l-sem` | Stage 301 calib | Logits cosine | 1.000 | 0.9918 | 0.9962 |
| `yolo26x-sem` | Stage 301 calib | Logits cosine | 1.000 | 0.9847 | 0.9985 |
| `yolo26n-depth` | Stage 301 calib | Depth cosine | 1.000 | 0.9981 | 0.9982 |
| `yolo26s-depth` | Stage 301 calib | Depth cosine | 1.000 | 0.9972 | 0.9972 |
| `yolo26m-depth` | Stage 301 calib | Depth cosine | 1.000 | 0.9976 | 0.9979 |
| `yolo26l-depth` | Stage 301 calib | Depth cosine (part2) | 1.000 | 0.9991 | 0.9993 |
| `yolo26x-depth` | Stage 301 calib | Depth cosine (part2) | 1.000 | 0.9991 | 0.9994 |

For the evaluation method, see [evaluator/README.md](./evaluator/README.md).

## Model packages

| Platform | Model | Package directories (execution order) | Size | Config | Report |
|-|-|-|-:|-|-|
| NX-3000-D008-M | `yolo26n-det` | `yolo26n-det-a1000` | 2.9 MiB | [1](conversion/configs/a1000/yolo26n-det-a1000/detect.yaml) | [1](benchmarks/a1000/yolo26n-det-a1000/detect.md) |
| NX-5000-D016-M | `yolo26n-det` | `yolo26n-det-c1200` | 2.7 MiB | [1](conversion/configs/c1200/yolo26n-det-c1200/detect.yaml) | [1](benchmarks/c1200/yolo26n-det-c1200/detect.md) |
| NX-3000-D008-M | `yolo26s-det` | `yolo26s-det-a1000` | 9.8 MiB | [1](conversion/configs/a1000/yolo26s-det-a1000/detect.yaml) | [1](benchmarks/a1000/yolo26s-det-a1000/detect.md) |
| NX-5000-D016-M | `yolo26s-det` | `yolo26s-det-c1200` | 9.7 MiB | [1](conversion/configs/c1200/yolo26s-det-c1200/detect.yaml) | [1](benchmarks/c1200/yolo26s-det-c1200/detect.md) |
| NX-3000-D008-M | `yolo26m-det` | `yolo26m-det-a1000` | 20.6 MiB | [1](conversion/configs/a1000/yolo26m-det-a1000/detect.yaml) | [1](benchmarks/a1000/yolo26m-det-a1000/detect.md) |
| NX-5000-D016-M | `yolo26m-det` | `yolo26m-det-c1200` | 20.4 MiB | [1](conversion/configs/c1200/yolo26m-det-c1200/detect.yaml) | [1](benchmarks/c1200/yolo26m-det-c1200/detect.md) |
| NX-3000-D008-M | `yolo26l-det` | `yolo26l-det-part1-a1000`, `yolo26l-det-part2-a1000` | 31.0 MiB | [1](conversion/configs/a1000/yolo26l-det-part1-a1000/detect.yaml) [2](conversion/configs/a1000/yolo26l-det-part2-a1000/detect.yaml) | [1](benchmarks/a1000/yolo26l-det-part1-a1000/detect.md) [2](benchmarks/a1000/yolo26l-det-part2-a1000/detect.md) |
| NX-5000-D016-M | `yolo26l-det` | `yolo26l-det-part1-c1200`, `yolo26l-det-part2-c1200` | 24.8 MiB | [1](conversion/configs/c1200/yolo26l-det-part1-c1200/detect.yaml) [2](conversion/configs/c1200/yolo26l-det-part2-c1200/detect.yaml) | [1](benchmarks/c1200/yolo26l-det-part1-c1200/detect.md) [2](benchmarks/c1200/yolo26l-det-part2-c1200/detect.md) |
| NX-3000-D008-M | `yolo26x-det` | `yolo26x-det-part1-a1000`, `yolo26x-det-part2-a1000` | 63.1 MiB | [1](conversion/configs/a1000/yolo26x-det-part1-a1000/detect.yaml) [2](conversion/configs/a1000/yolo26x-det-part2-a1000/detect.yaml) | [1](benchmarks/a1000/yolo26x-det-part1-a1000/detect.md) [2](benchmarks/a1000/yolo26x-det-part2-a1000/detect.md) |
| NX-5000-D016-M | `yolo26x-det` | `yolo26x-det-part1-c1200`, `yolo26x-det-part2-c1200` | 54.6 MiB | [1](conversion/configs/c1200/yolo26x-det-part1-c1200/detect.yaml) [2](conversion/configs/c1200/yolo26x-det-part2-c1200/detect.yaml) | [1](benchmarks/c1200/yolo26x-det-part1-c1200/detect.md) [2](benchmarks/c1200/yolo26x-det-part2-c1200/detect.md) |
| NX-3000-D008-M | `yolo26n-seg` | `yolo26n-seg-a1000` | 3.2 MiB | [1](conversion/configs/a1000/yolo26n-seg-a1000/segment.yaml) | [1](benchmarks/a1000/yolo26n-seg-a1000/segment.md) |
| NX-5000-D016-M | `yolo26n-seg` | `yolo26n-seg-c1200` | 3.1 MiB | [1](conversion/configs/c1200/yolo26n-seg-c1200/segment.yaml) | [1](benchmarks/c1200/yolo26n-seg-c1200/segment.md) |
| NX-3000-D008-M | `yolo26s-seg` | `yolo26s-seg-a1000` | 10.7 MiB | [1](conversion/configs/a1000/yolo26s-seg-a1000/segment.yaml) | [1](benchmarks/a1000/yolo26s-seg-a1000/segment.md) |
| NX-5000-D016-M | `yolo26s-seg` | `yolo26s-seg-c1200` | 10.6 MiB | [1](conversion/configs/c1200/yolo26s-seg-c1200/segment.yaml) | [1](benchmarks/c1200/yolo26s-seg-c1200/segment.md) |
| NX-3000-D008-M | `yolo26m-seg` | `yolo26m-seg-a1000` | 23.5 MiB | [1](conversion/configs/a1000/yolo26m-seg-a1000/segment.yaml) | [1](benchmarks/a1000/yolo26m-seg-a1000/segment.md) |
| NX-5000-D016-M | `yolo26m-seg` | `yolo26m-seg-c1200` | 23.3 MiB | [1](conversion/configs/c1200/yolo26m-seg-c1200/segment.yaml) | [1](benchmarks/c1200/yolo26m-seg-c1200/segment.md) |
| NX-3000-D008-M | `yolo26l-seg` | `yolo26l-seg-part1-a1000`, `yolo26l-seg-part2-a1000` | 28.2 MiB | [1](conversion/configs/a1000/yolo26l-seg-part1-a1000/segment.yaml) [2](conversion/configs/a1000/yolo26l-seg-part2-a1000/segment.yaml) | [1](benchmarks/a1000/yolo26l-seg-part1-a1000/segment.md) [2](benchmarks/a1000/yolo26l-seg-part2-a1000/segment.md) |
| NX-5000-D016-M | `yolo26l-seg` | `yolo26l-seg-part1-c1200`, `yolo26l-seg-part2-c1200` | 27.8 MiB | [1](conversion/configs/c1200/yolo26l-seg-part1-c1200/segment.yaml) [2](conversion/configs/c1200/yolo26l-seg-part2-c1200/segment.yaml) | [1](benchmarks/c1200/yolo26l-seg-part1-c1200/segment.md) [2](benchmarks/c1200/yolo26l-seg-part2-c1200/segment.md) |
| NX-3000-D008-M | `yolo26x-seg` | `yolo26x-seg-part1-a1000`, `yolo26x-seg-part2-a1000` | 61.7 MiB | [1](conversion/configs/a1000/yolo26x-seg-part1-a1000/segment.yaml) [2](conversion/configs/a1000/yolo26x-seg-part2-a1000/segment.yaml) | [1](benchmarks/a1000/yolo26x-seg-part1-a1000/segment.md) [2](benchmarks/a1000/yolo26x-seg-part2-a1000/segment.md) |
| NX-5000-D016-M | `yolo26x-seg` | `yolo26x-seg-part1-c1200`, `yolo26x-seg-part2-c1200` | 61.4 MiB | [1](conversion/configs/c1200/yolo26x-seg-part1-c1200/segment.yaml) [2](conversion/configs/c1200/yolo26x-seg-part2-c1200/segment.yaml) | [1](benchmarks/c1200/yolo26x-seg-part1-c1200/segment.md) [2](benchmarks/c1200/yolo26x-seg-part2-c1200/segment.md) |
| NX-3000-D008-M | `yolo26n-pose` | `yolo26n-pose-a1000` | 3.5 MiB | [1](conversion/configs/a1000/yolo26n-pose-a1000/pose.yaml) | [1](benchmarks/a1000/yolo26n-pose-a1000/pose.md) |
| NX-5000-D016-M | `yolo26n-pose` | `yolo26n-pose-c1200` | 3.4 MiB | [1](conversion/configs/c1200/yolo26n-pose-c1200/pose.yaml) | [1](benchmarks/c1200/yolo26n-pose-c1200/pose.md) |
| NX-3000-D008-M | `yolo26s-pose` | `yolo26s-pose-a1000` | 10.8 MiB | [1](conversion/configs/a1000/yolo26s-pose-a1000/pose.yaml) | [1](benchmarks/a1000/yolo26s-pose-a1000/pose.md) |
| NX-5000-D016-M | `yolo26s-pose` | `yolo26s-pose-c1200` | 10.7 MiB | [1](conversion/configs/c1200/yolo26s-pose-c1200/pose.yaml) | [1](benchmarks/c1200/yolo26s-pose-c1200/pose.md) |
| NX-3000-D008-M | `yolo26m-pose` | `yolo26m-pose-a1000` | 21.8 MiB | [1](conversion/configs/a1000/yolo26m-pose-a1000/pose.yaml) | [1](benchmarks/a1000/yolo26m-pose-a1000/pose.md) |
| NX-5000-D016-M | `yolo26m-pose` | `yolo26m-pose-c1200` | 21.6 MiB | [1](conversion/configs/c1200/yolo26m-pose-c1200/pose.yaml) | [1](benchmarks/c1200/yolo26m-pose-c1200/pose.md) |
| NX-3000-D008-M | `yolo26l-pose` | `yolo26l-pose-part1-a1000`, `yolo26l-pose-part2-a1000` | 26.4 MiB | [1](conversion/configs/a1000/yolo26l-pose-part1-a1000/pose.yaml) [2](conversion/configs/a1000/yolo26l-pose-part2-a1000/pose.yaml) | [1](benchmarks/a1000/yolo26l-pose-part1-a1000/pose.md) [2](benchmarks/a1000/yolo26l-pose-part2-a1000/pose.md) |
| NX-5000-D016-M | `yolo26l-pose` | `yolo26l-pose-part1-c1200`, `yolo26l-pose-part2-c1200` | 26.0 MiB | [1](conversion/configs/c1200/yolo26l-pose-part1-c1200/pose.yaml) [2](conversion/configs/c1200/yolo26l-pose-part2-c1200/pose.yaml) | [1](benchmarks/c1200/yolo26l-pose-part1-c1200/pose.md) [2](benchmarks/c1200/yolo26l-pose-part2-c1200/pose.md) |
| NX-3000-D008-M | `yolo26x-pose` | `yolo26x-pose-part1-a1000`, `yolo26x-pose-part2-a1000` | 56.7 MiB | [1](conversion/configs/a1000/yolo26x-pose-part1-a1000/pose.yaml) [2](conversion/configs/a1000/yolo26x-pose-part2-a1000/pose.yaml) | [1](benchmarks/a1000/yolo26x-pose-part1-a1000/pose.md) [2](benchmarks/a1000/yolo26x-pose-part2-a1000/pose.md) |
| NX-5000-D016-M | `yolo26x-pose` | `yolo26x-pose-part1-c1200`, `yolo26x-pose-part2-c1200` | 56.4 MiB | [1](conversion/configs/c1200/yolo26x-pose-part1-c1200/pose.yaml) [2](conversion/configs/c1200/yolo26x-pose-part2-c1200/pose.yaml) | [1](benchmarks/c1200/yolo26x-pose-part1-c1200/pose.md) [2](benchmarks/c1200/yolo26x-pose-part2-c1200/pose.md) |
| NX-3000-D008-M | `yolo26n-cls` | `yolo26n-cls-a1000` | 4.1 MiB | [1](conversion/configs/a1000/yolo26n-cls-a1000/classify.yaml) | [1](benchmarks/a1000/yolo26n-cls-a1000/classify.md) |
| NX-5000-D016-M | `yolo26n-cls` | `yolo26n-cls-c1200` | 4.1 MiB | [1](conversion/configs/c1200/yolo26n-cls-c1200/classify.yaml) | [1](benchmarks/c1200/yolo26n-cls-c1200/classify.md) |
| NX-3000-D008-M | `yolo26s-cls` | `yolo26s-cls-a1000` | 7.9 MiB | [1](conversion/configs/a1000/yolo26s-cls-a1000/classify.yaml) | [1](benchmarks/a1000/yolo26s-cls-a1000/classify.md) |
| NX-5000-D016-M | `yolo26s-cls` | `yolo26s-cls-c1200` | 7.9 MiB | [1](conversion/configs/c1200/yolo26s-cls-c1200/classify.yaml) | [1](benchmarks/c1200/yolo26s-cls-c1200/classify.md) |
| NX-3000-D008-M | `yolo26m-cls` | `yolo26m-cls-a1000` | 12.6 MiB | [1](conversion/configs/a1000/yolo26m-cls-a1000/classify.yaml) | [1](benchmarks/a1000/yolo26m-cls-a1000/classify.md) |
| NX-5000-D016-M | `yolo26m-cls` | `yolo26m-cls-c1200` | 12.6 MiB | [1](conversion/configs/c1200/yolo26m-cls-c1200/classify.yaml) | [1](benchmarks/c1200/yolo26m-cls-c1200/classify.md) |
| NX-3000-D008-M | `yolo26l-cls` | `yolo26l-cls-a1000` | 15.2 MiB | [1](conversion/configs/a1000/yolo26l-cls-a1000/classify.yaml) | [1](benchmarks/a1000/yolo26l-cls-a1000/classify.md) |
| NX-5000-D016-M | `yolo26l-cls` | `yolo26l-cls-c1200` | 15.1 MiB | [1](conversion/configs/c1200/yolo26l-cls-c1200/classify.yaml) | [1](benchmarks/c1200/yolo26l-cls-c1200/classify.md) |
| NX-3000-D008-M | `yolo26x-cls` | `yolo26x-cls-a1000` | 30.1 MiB | [1](conversion/configs/a1000/yolo26x-cls-a1000/classify.yaml) | [1](benchmarks/a1000/yolo26x-cls-a1000/classify.md) |
| NX-5000-D016-M | `yolo26x-cls` | `yolo26x-cls-c1200` | 30.0 MiB | [1](conversion/configs/c1200/yolo26x-cls-c1200/classify.yaml) | [1](benchmarks/c1200/yolo26x-cls-c1200/classify.md) |
| NX-3000-D008-M | `yolo26n-obb` | `yolo26n-obb-a1000` | 3.1 MiB | [1](conversion/configs/a1000/yolo26n-obb-a1000/obb.yaml) | [1](benchmarks/a1000/yolo26n-obb-a1000/obb.md) |
| NX-5000-D016-M | `yolo26n-obb` | `yolo26n-obb-c1200` | 2.8 MiB | [1](conversion/configs/c1200/yolo26n-obb-c1200/obb.yaml) | [1](benchmarks/c1200/yolo26n-obb-c1200/obb.md) |
| NX-3000-D008-M | `yolo26s-obb` | `yolo26s-obb-a1000` | 10.3 MiB | [1](conversion/configs/a1000/yolo26s-obb-a1000/obb.yaml) | [1](benchmarks/a1000/yolo26s-obb-a1000/obb.md) |
| NX-5000-D016-M | `yolo26s-obb` | `yolo26s-obb-c1200` | 10.0 MiB | [1](conversion/configs/c1200/yolo26s-obb-c1200/obb.yaml) | [1](benchmarks/c1200/yolo26s-obb-c1200/obb.md) |
| NX-3000-D008-M | `yolo26m-obb` | `yolo26m-obb-a1000` | 21.6 MiB | [1](conversion/configs/a1000/yolo26m-obb-a1000/obb.yaml) | [1](benchmarks/a1000/yolo26m-obb-a1000/obb.md) |
| NX-5000-D016-M | `yolo26m-obb` | `yolo26m-obb-c1200` | 21.1 MiB | [1](conversion/configs/c1200/yolo26m-obb-c1200/obb.yaml) | [1](benchmarks/c1200/yolo26m-obb-c1200/obb.md) |
| NX-3000-D008-M | `yolo26l-obb` | `yolo26l-obb-part1-a1000`, `yolo26l-obb-part2-a1000` | 26.4 MiB | [1](conversion/configs/a1000/yolo26l-obb-part1-a1000/obb.yaml) [2](conversion/configs/a1000/yolo26l-obb-part2-a1000/obb.yaml) | [1](benchmarks/a1000/yolo26l-obb-part1-a1000/obb.md) [2](benchmarks/a1000/yolo26l-obb-part2-a1000/obb.md) |
| NX-5000-D016-M | `yolo26l-obb` | `yolo26l-obb-part1-c1200`, `yolo26l-obb-part2-c1200` | 25.6 MiB | [1](conversion/configs/c1200/yolo26l-obb-part1-c1200/obb.yaml) [2](conversion/configs/c1200/yolo26l-obb-part2-c1200/obb.yaml) | [1](benchmarks/c1200/yolo26l-obb-part1-c1200/obb.md) [2](benchmarks/c1200/yolo26l-obb-part2-c1200/obb.md) |
| NX-3000-D008-M | `yolo26x-obb` | `yolo26x-obb-part1-a1000`, `yolo26x-obb-part2-a1000` | 57.2 MiB | [1](conversion/configs/a1000/yolo26x-obb-part1-a1000/obb.yaml) [2](conversion/configs/a1000/yolo26x-obb-part2-a1000/obb.yaml) | [1](benchmarks/a1000/yolo26x-obb-part1-a1000/obb.md) [2](benchmarks/a1000/yolo26x-obb-part2-a1000/obb.md) |
| NX-5000-D016-M | `yolo26x-obb` | `yolo26x-obb-part1-c1200`, `yolo26x-obb-part2-c1200` | 56.4 MiB | [1](conversion/configs/c1200/yolo26x-obb-part1-c1200/obb.yaml) [2](conversion/configs/c1200/yolo26x-obb-part2-c1200/obb.yaml) | [1](benchmarks/c1200/yolo26x-obb-part1-c1200/obb.md) [2](benchmarks/c1200/yolo26x-obb-part2-c1200/obb.md) |
| NX-3000-D008-M | `yolo26n-sem` | `yolo26n-sem-a1000` | 1.8 MiB | [1](conversion/configs/a1000/yolo26n-sem-a1000/semseg.yaml) | [1](benchmarks/a1000/yolo26n-sem-a1000/semseg.md) |
| NX-5000-D016-M | `yolo26n-sem` | `yolo26n-sem-c1200` | 1.7 MiB | [1](conversion/configs/c1200/yolo26n-sem-c1200/semseg.yaml) | [1](benchmarks/c1200/yolo26n-sem-c1200/semseg.md) |
| NX-3000-D008-M | `yolo26s-sem` | `yolo26s-sem-a1000` | 6.3 MiB | [1](conversion/configs/a1000/yolo26s-sem-a1000/semseg.yaml) | [1](benchmarks/a1000/yolo26s-sem-a1000/semseg.md) |
| NX-5000-D016-M | `yolo26s-sem` | `yolo26s-sem-c1200` | 6.2 MiB | [1](conversion/configs/c1200/yolo26s-sem-c1200/semseg.yaml) | [1](benchmarks/c1200/yolo26s-sem-c1200/semseg.md) |
| NX-3000-D008-M | `yolo26m-sem` | `yolo26m-sem-a1000` | 13.1 MiB | [1](conversion/configs/a1000/yolo26m-sem-a1000/semseg.yaml) | [1](benchmarks/a1000/yolo26m-sem-a1000/semseg.md) |
| NX-5000-D016-M | `yolo26m-sem` | `yolo26m-sem-c1200` | 12.9 MiB | [1](conversion/configs/c1200/yolo26m-sem-c1200/semseg.yaml) | [1](benchmarks/c1200/yolo26m-sem-c1200/semseg.md) |
| NX-3000-D008-M | `yolo26l-sem` | `yolo26l-sem-a1000` | 16.9 MiB | [1](conversion/configs/a1000/yolo26l-sem-a1000/semseg.yaml) | [1](benchmarks/a1000/yolo26l-sem-a1000/semseg.md) |
| NX-5000-D016-M | `yolo26l-sem` | `yolo26l-sem-c1200` | 16.5 MiB | [1](conversion/configs/c1200/yolo26l-sem-c1200/semseg.yaml) | [1](benchmarks/c1200/yolo26l-sem-c1200/semseg.md) |
| NX-3000-D008-M | `yolo26x-sem` | `yolo26x-sem-a1000` | 36.8 MiB | [1](conversion/configs/a1000/yolo26x-sem-a1000/semseg.yaml) | [1](benchmarks/a1000/yolo26x-sem-a1000/semseg.md) |
| NX-5000-D016-M | `yolo26x-sem` | `yolo26x-sem-c1200` | 36.4 MiB | [1](conversion/configs/c1200/yolo26x-sem-c1200/semseg.yaml) | [1](benchmarks/c1200/yolo26x-sem-c1200/semseg.md) |
| NX-3000-D008-M | `yolo26n-depth` | `yolo26n-depth-a1000` | 5.4 MiB | [1](conversion/configs/a1000/yolo26n-depth-a1000/depth.yaml) | [1](benchmarks/a1000/yolo26n-depth-a1000/depth.md) |
| NX-5000-D016-M | `yolo26n-depth` | `yolo26n-depth-c1200` | 5.3 MiB | [1](conversion/configs/c1200/yolo26n-depth-c1200/depth.yaml) | [1](benchmarks/c1200/yolo26n-depth-c1200/depth.md) |
| NX-3000-D008-M | `yolo26s-depth` | `yolo26s-depth-a1000` | 12.1 MiB | [1](conversion/configs/a1000/yolo26s-depth-a1000/depth.yaml) | [1](benchmarks/a1000/yolo26s-depth-a1000/depth.md) |
| NX-5000-D016-M | `yolo26s-depth` | `yolo26s-depth-c1200` | 11.9 MiB | [1](conversion/configs/c1200/yolo26s-depth-c1200/depth.yaml) | [1](benchmarks/c1200/yolo26s-depth-c1200/depth.md) |
| NX-3000-D008-M | `yolo26m-depth` | `yolo26m-depth-a1000` | 21.8 MiB | [1](conversion/configs/a1000/yolo26m-depth-a1000/depth.yaml) | [1](benchmarks/a1000/yolo26m-depth-a1000/depth.md) |
| NX-5000-D016-M | `yolo26m-depth` | `yolo26m-depth-c1200` | 21.6 MiB | [1](conversion/configs/c1200/yolo26m-depth-c1200/depth.yaml) | [1](benchmarks/c1200/yolo26m-depth-c1200/depth.md) |
| NX-3000-D008-M | `yolo26l-depth` | `yolo26l-depth-part1-a1000`, `yolo26l-depth-part2-a1000` | 26.3 MiB | [1](conversion/configs/a1000/yolo26l-depth-part1-a1000/depth.yaml) [2](conversion/configs/a1000/yolo26l-depth-part2-a1000/depth.yaml) | [1](benchmarks/a1000/yolo26l-depth-part1-a1000/depth.md) [2](benchmarks/a1000/yolo26l-depth-part2-a1000/depth.md) |
| NX-5000-D016-M | `yolo26l-depth` | `yolo26l-depth-part1-c1200`, `yolo26l-depth-part2-c1200` | 26.0 MiB | [1](conversion/configs/c1200/yolo26l-depth-part1-c1200/depth.yaml) [2](conversion/configs/c1200/yolo26l-depth-part2-c1200/depth.yaml) | [1](benchmarks/c1200/yolo26l-depth-part1-c1200/depth.md) [2](benchmarks/c1200/yolo26l-depth-part2-c1200/depth.md) |
| NX-3000-D008-M | `yolo26x-depth` | `yolo26x-depth-part1-a1000`, `yolo26x-depth-part2-a1000` | 54.5 MiB | [1](conversion/configs/a1000/yolo26x-depth-part1-a1000/depth.yaml) [2](conversion/configs/a1000/yolo26x-depth-part2-a1000/depth.yaml) | [1](benchmarks/a1000/yolo26x-depth-part1-a1000/depth.md) [2](benchmarks/a1000/yolo26x-depth-part2-a1000/depth.md) |
| NX-5000-D016-M | `yolo26x-depth` | `yolo26x-depth-part1-c1200`, `yolo26x-depth-part2-c1200` | 54.1 MiB | [1](conversion/configs/c1200/yolo26x-depth-part1-c1200/depth.yaml) [2](conversion/configs/c1200/yolo26x-depth-part2-c1200/depth.yaml) | [1](benchmarks/c1200/yolo26x-depth-part1-c1200/depth.md) [2](benchmarks/c1200/yolo26x-depth-part2-c1200/depth.md) |

The model packages are stored in this repository under `model/<chip>/<package>/` and can be used on the board right after cloning. Run `sh tools/verify.sh --chip <chip> <model>` to check every file against the SHA256 in `manifest.yaml`.

## Layout

```text
.
├── README.md / README_cn.md
├── LICENSE                                # MIT
├── manifest.yaml                          # model index and per-file SHA256
├── model/<chip>/<package>/                # compiled model packages
├── conversion/                            # export assets and compile configs
├── benchmarks/<chip>/<package>/<task>.md  # per-package test report
├── runtime/{common,cpp*,python}/          # Python and C++ samples, shared headers
├── evaluator/                             # benchmark and accuracy instructions
├── test_data/                             # sample inputs and reference outputs
└── tools/                                 # zoo.py, verify / run / benchmark scripts, bsnn_bench
```

## Quick start

Requirements on the board: libbsnnrt 0.13.0 with PyBSNN, Python 3 with numpy, opencv-python and PyYAML, and g++ / CMake for the C++ sample.

Check the board installation with `python3 -c "import pybsnn"`. To install PyBSNN, obtain a wheel matching the board image, Python ABI and libbsnnrt from the corresponding SDK release. Copy it to the board. The repository does not include a wheel.

```bash
read -r -p "PyBSNN wheel path: " PYBSNN_WHEEL
sh tools/install_pybsnn.sh "$PYBSNN_WHEEL"
```

```bash
# On the board, from the repository root (use --chip a1000 on NX-3000-D008-M where supported)
python3 tools/zoo.py list
sh tools/verify.sh --chip c1200 yolo26n-det
sh tools/run.sh yolo26n-det --chip c1200
sh tools/benchmark.sh yolo26n-det --chip c1200

# Python sample (PyBSNN)
(cd runtime/python && python3 pybsnn_det_demo.py yolo26n-det)

# C++ sample (native build on the board)
sh tools/build.sh
(cd runtime/cpp_det && bash run_demo.sh)
```

To compile the models yourself, see [conversion/README.md](./conversion/README.md).

## License

The code and documentation in this repository are licensed under the MIT License, see [LICENSE](./LICENSE).

The models are derived from the third-party projects and datasets below. Use and redistribution of the compiled models must also follow their licenses:

| Component | Source | License |
|-|-|-|
| Model code and weights | [ultralytics/ultralytics](https://github.com/ultralytics/ultralytics) | AGPL-3.0 |
| Training data | [COCO 2017 / ImageNet-1k / DOTAv1 / Cityscapes / Depth](https://cocodataset.org/) | Dataset-specific licenses |
