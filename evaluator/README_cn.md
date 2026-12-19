[English](./README.md) | 简体中文

# YOLO26 评测说明

本文说明本仓库性能与精度数据的测试方法。

## 准备

- 板卡：NX-3000-D008-M 或 NX-5000-D016-M，已安装 libbsnnrt `0.13.0` 与 PyBSNN。
- `model/<芯片>/` 下的模型包已通过 `sh tools/verify.sh --chip <芯片>` 校验。

## NPU 推理基准

2026-12-18 · libbsnnrt 0.13.0 · 固件 master-v8.0.0 · 自动选核。

| 板卡 | 系统 | 内核 | bstnpu 驱动 |
|---|---|---|---|
| NX-3000-D008-M | 2.1.0_20261117-001338_371859 | 5.10.59+2.0.0-rt52 | 0.1.5 |
| NX-5000-D016-M | V2.1.1_20261210-224245_391612 | 6.1.64-rt17 | 0.2.3 |

NX-3000-D008-M 上 `yolo26m-obb` 的性能数据取自复测。

每个模型包使用随机输入，batch 为 1。首次预热后，在板端用单调时钟仅测量 `bsnn_run` 和 `bsnn_wait`，不计输入复制、显式内存同步及 CPU 前后处理。每轮执行 N 次并计算平均时延，取 3 轮平均时延的中位数。折算 FPS 为 1000 除以时延（毫秒）。多段模型按每个包独立测得的时延各计一次后求和，未计入段间处理和重复调用。此值不能代表完整任务吞吐量。

先独立探测两次调用的平均时延。低于 15 ms、15 至不足 80 ms、80 至不足 300 ms、300 ms 及以上分别使用 50、20、8、3 次。单包折算速率由工具使用未舍入时延计算。多包使用各段报告中的毫秒值相加。稳定性测试另行连续运行至少 5 秒，按执行状态统计调用次数。数字链接指向逐包报告。本次测试不验证精度。

| 模型 | 包数 | NX-3000-D008-M (ms / FPS) | NX-5000-D016-M (ms / FPS) |
|---|---:|---:|---:|
| `yolo26n-det` | 1 | 31.386 / 31.86 ([1](../benchmarks/a1000/yolo26n-det-a1000/detect.md)) | 15.225 / 65.68 ([1](../benchmarks/c1200/yolo26n-det-c1200/detect.md)) |
| `yolo26s-det` | 1 | 37.508 / 26.66 ([1](../benchmarks/a1000/yolo26s-det-a1000/detect.md)) | 20.939 / 47.76 ([1](../benchmarks/c1200/yolo26s-det-c1200/detect.md)) |
| `yolo26m-det` | 1 | 59.269 / 16.87 ([1](../benchmarks/a1000/yolo26m-det-a1000/detect.md)) | 34.084 / 29.34 ([1](../benchmarks/c1200/yolo26m-det-c1200/detect.md)) |
| `yolo26l-det` | 2 | 87.548 / 11.42 ([1](../benchmarks/a1000/yolo26l-det-part1-a1000/detect.md) [2](../benchmarks/a1000/yolo26l-det-part2-a1000/detect.md)) | 46.019 / 21.73 ([1](../benchmarks/c1200/yolo26l-det-part1-c1200/detect.md) [2](../benchmarks/c1200/yolo26l-det-part2-c1200/detect.md)) |
| `yolo26x-det` | 2 | 124.059 / 8.06 ([1](../benchmarks/a1000/yolo26x-det-part1-a1000/detect.md) [2](../benchmarks/a1000/yolo26x-det-part2-a1000/detect.md)) | 70.586 / 14.17 ([1](../benchmarks/c1200/yolo26x-det-part1-c1200/detect.md) [2](../benchmarks/c1200/yolo26x-det-part2-c1200/detect.md)) |
| `yolo26n-seg` | 1 | 34.123 / 29.31 ([1](../benchmarks/a1000/yolo26n-seg-a1000/segment.md)) | 15.832 / 63.17 ([1](../benchmarks/c1200/yolo26n-seg-c1200/segment.md)) |
| `yolo26s-seg` | 1 | 42.780 / 23.38 ([1](../benchmarks/a1000/yolo26s-seg-a1000/segment.md)) | 23.446 / 42.65 ([1](../benchmarks/c1200/yolo26s-seg-c1200/segment.md)) |
| `yolo26m-seg` | 1 | 67.528 / 14.81 ([1](../benchmarks/a1000/yolo26m-seg-a1000/segment.md)) | 37.529 / 26.65 ([1](../benchmarks/c1200/yolo26m-seg-c1200/segment.md)) |
| `yolo26l-seg` | 2 | 92.307 / 10.83 ([1](../benchmarks/a1000/yolo26l-seg-part1-a1000/segment.md) [2](../benchmarks/a1000/yolo26l-seg-part2-a1000/segment.md)) | 51.419 / 19.45 ([1](../benchmarks/c1200/yolo26l-seg-part1-c1200/segment.md) [2](../benchmarks/c1200/yolo26l-seg-part2-c1200/segment.md)) |
| `yolo26x-seg` | 2 | 134.636 / 7.43 ([1](../benchmarks/a1000/yolo26x-seg-part1-a1000/segment.md) [2](../benchmarks/a1000/yolo26x-seg-part2-a1000/segment.md)) | 80.471 / 12.43 ([1](../benchmarks/c1200/yolo26x-seg-part1-c1200/segment.md) [2](../benchmarks/c1200/yolo26x-seg-part2-c1200/segment.md)) |
| `yolo26n-pose` | 1 | 31.680 / 31.57 ([1](../benchmarks/a1000/yolo26n-pose-a1000/pose.md)) | 15.280 / 65.45 ([1](../benchmarks/c1200/yolo26n-pose-c1200/pose.md)) |
| `yolo26s-pose` | 1 | 39.509 / 25.31 ([1](../benchmarks/a1000/yolo26s-pose-a1000/pose.md)) | 22.371 / 44.70 ([1](../benchmarks/c1200/yolo26s-pose-c1200/pose.md)) |
| `yolo26m-pose` | 1 | 59.507 / 16.80 ([1](../benchmarks/a1000/yolo26m-pose-a1000/pose.md)) | 34.271 / 29.18 ([1](../benchmarks/c1200/yolo26m-pose-c1200/pose.md)) |
| `yolo26l-pose` | 2 | 83.347 / 12.00 ([1](../benchmarks/a1000/yolo26l-pose-part1-a1000/pose.md) [2](../benchmarks/a1000/yolo26l-pose-part2-a1000/pose.md)) | 46.820 / 21.36 ([1](../benchmarks/c1200/yolo26l-pose-part1-c1200/pose.md) [2](../benchmarks/c1200/yolo26l-pose-part2-c1200/pose.md)) |
| `yolo26x-pose` | 2 | 116.493 / 8.58 ([1](../benchmarks/a1000/yolo26x-pose-part1-a1000/pose.md) [2](../benchmarks/a1000/yolo26x-pose-part2-a1000/pose.md)) | 71.569 / 13.97 ([1](../benchmarks/c1200/yolo26x-pose-part1-c1200/pose.md) [2](../benchmarks/c1200/yolo26x-pose-part2-c1200/pose.md)) |
| `yolo26n-cls` | 1 | 4.044 / 247.27 ([1](../benchmarks/a1000/yolo26n-cls-a1000/classify.md)) | 2.260 / 442.39 ([1](../benchmarks/c1200/yolo26n-cls-c1200/classify.md)) |
| `yolo26s-cls` | 1 | 4.731 / 211.39 ([1](../benchmarks/a1000/yolo26s-cls-a1000/classify.md)) | 2.862 / 349.45 ([1](../benchmarks/c1200/yolo26s-cls-c1200/classify.md)) |
| `yolo26m-cls` | 1 | 7.449 / 134.24 ([1](../benchmarks/a1000/yolo26m-cls-a1000/classify.md)) | 4.438 / 225.35 ([1](../benchmarks/c1200/yolo26m-cls-c1200/classify.md)) |
| `yolo26l-cls` | 1 | 10.946 / 91.35 ([1](../benchmarks/a1000/yolo26l-cls-a1000/classify.md)) | 6.396 / 156.34 ([1](../benchmarks/c1200/yolo26l-cls-c1200/classify.md)) |
| `yolo26x-cls` | 1 | 15.319 / 65.28 ([1](../benchmarks/a1000/yolo26x-cls-a1000/classify.md)) | 9.739 / 102.68 ([1](../benchmarks/c1200/yolo26x-cls-c1200/classify.md)) |
| `yolo26n-obb` | 1 | 77.988 / 12.82 ([1](../benchmarks/a1000/yolo26n-obb-a1000/obb.md)) | 36.306 / 27.54 ([1](../benchmarks/c1200/yolo26n-obb-c1200/obb.md)) |
| `yolo26s-obb` | 1 | 100.689 / 9.93 ([1](../benchmarks/a1000/yolo26s-obb-a1000/obb.md)) | 54.841 / 18.23 ([1](../benchmarks/c1200/yolo26s-obb-c1200/obb.md)) |
| `yolo26m-obb` | 1 | 152.350 / 6.56 ([1](../benchmarks/a1000/yolo26m-obb-a1000/obb.md)) | 82.205 / 12.16 ([1](../benchmarks/c1200/yolo26m-obb-c1200/obb.md)) |
| `yolo26l-obb` | 2 | 220.148 / 4.54 ([1](../benchmarks/a1000/yolo26l-obb-part1-a1000/obb.md) [2](../benchmarks/a1000/yolo26l-obb-part2-a1000/obb.md)) | 113.719 / 8.79 ([1](../benchmarks/c1200/yolo26l-obb-part1-c1200/obb.md) [2](../benchmarks/c1200/yolo26l-obb-part2-c1200/obb.md)) |
| `yolo26x-obb` | 2 | 299.653 / 3.34 ([1](../benchmarks/a1000/yolo26x-obb-part1-a1000/obb.md) [2](../benchmarks/a1000/yolo26x-obb-part2-a1000/obb.md)) | 183.599 / 5.45 ([1](../benchmarks/c1200/yolo26x-obb-part1-c1200/obb.md) [2](../benchmarks/c1200/yolo26x-obb-part2-c1200/obb.md)) |
| `yolo26n-sem` | 1 | 31.420 / 31.83 ([1](../benchmarks/a1000/yolo26n-sem-a1000/semseg.md)) | 13.211 / 75.69 ([1](../benchmarks/c1200/yolo26n-sem-c1200/semseg.md)) |
| `yolo26s-sem` | 1 | 38.920 / 25.69 ([1](../benchmarks/a1000/yolo26s-sem-a1000/semseg.md)) | 19.553 / 51.14 ([1](../benchmarks/c1200/yolo26s-sem-c1200/semseg.md)) |
| `yolo26m-sem` | 1 | 62.180 / 16.08 ([1](../benchmarks/a1000/yolo26m-sem-a1000/semseg.md)) | 31.997 / 31.25 ([1](../benchmarks/c1200/yolo26m-sem-c1200/semseg.md)) |
| `yolo26l-sem` | 1 | 92.982 / 10.75 ([1](../benchmarks/a1000/yolo26l-sem-a1000/semseg.md)) | 46.047 / 21.72 ([1](../benchmarks/c1200/yolo26l-sem-c1200/semseg.md)) |
| `yolo26x-sem` | 1 | 123.744 / 8.08 ([1](../benchmarks/a1000/yolo26x-sem-a1000/semseg.md)) | 73.968 / 13.52 ([1](../benchmarks/c1200/yolo26x-sem-c1200/semseg.md)) |
| `yolo26n-depth` | 1 | 49.455 / 20.22 ([1](../benchmarks/a1000/yolo26n-depth-a1000/depth.md)) | 28.029 / 35.68 ([1](../benchmarks/c1200/yolo26n-depth-c1200/depth.md)) |
| `yolo26s-depth` | 1 | 55.955 / 17.87 ([1](../benchmarks/a1000/yolo26s-depth-a1000/depth.md)) | 34.117 / 29.31 ([1](../benchmarks/c1200/yolo26s-depth-c1200/depth.md)) |
| `yolo26m-depth` | 1 | 74.000 / 13.51 ([1](../benchmarks/a1000/yolo26m-depth-a1000/depth.md)) | 44.686 / 22.38 ([1](../benchmarks/c1200/yolo26m-depth-c1200/depth.md)) |
| `yolo26l-depth` | 2 | 98.022 / 10.20 ([1](../benchmarks/a1000/yolo26l-depth-part1-a1000/depth.md) [2](../benchmarks/a1000/yolo26l-depth-part2-a1000/depth.md)) | 57.746 / 17.32 ([1](../benchmarks/c1200/yolo26l-depth-part1-c1200/depth.md) [2](../benchmarks/c1200/yolo26l-depth-part2-c1200/depth.md)) |
| `yolo26x-depth` | 2 | 129.827 / 7.70 ([1](../benchmarks/a1000/yolo26x-depth-part1-a1000/depth.md) [2](../benchmarks/a1000/yolo26x-depth-part2-a1000/depth.md)) | 81.088 / 12.33 ([1](../benchmarks/c1200/yolo26x-depth-part1-c1200/depth.md) [2](../benchmarks/c1200/yolo26x-depth-part2-c1200/depth.md)) |

### 复测步骤

在目标板安装 g++（C++17）、libbsnnrt 和 libbsrpc 开发文件。从仓库根目录在 Bash 中执行，按板卡选择一个平台。

```bash
CHIP=c1200  # NX-5000-D016-M: c1200, NX-3000-D008-M: a1000
sh tools/bench/build.sh
sh tools/verify.sh --chip "$CHIP" yolo26n-det
sh tools/benchmark.sh yolo26n-det --chip "$CHIP"
```

## 精度

模型执行、输出相似度和任务精度分别评估。校准输入上的余弦相似度只覆盖标注的子图，不能替代独立验证集上的分割或深度指标。横线表示未报告。COCO 记录未明确样本数和抽样规则的行仅供参考，不作为完整验证集结果。

| 模型 | 评测集 | 指标 | FP32（ONNX Runtime） | NX-3000-D008-M (INT8) | NX-5000-D016-M (INT8) |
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

本仓库未随附批量精度评测脚本。上述表格记录已有评测结果，测速工具仅测性能。
