[English](./README.md) | 简体中文

# YOLO26

适用平台为 **NX-3000-D008-M** 和 **NX-5000-D016-M**。

Ultralytics YOLO26 多任务模型系列，涵盖目标检测（det）、实例分割（seg）、姿态估计（pose）、图像分类（cls）、旋转框检测（obb）、语义分割（sem）与单目深度估计（depth），7 大任务全部 5 个规模（n/s/m/l/x）共 35 个模型。模型由 BSTNNX 8.3.1 为这两个平台编译。本仓库提供编译后的模型包、Python 与 C++ 示例、转换配置和测试报告。

## 概述

- **任务**：目标检测 / 实例分割 / 姿态估计 / 图像分类 / 旋转框检测 / 语义分割 / 深度估计
- **论文 / 参考**：https://github.com/ultralytics/ultralytics
- **上游实现**：[ultralytics/ultralytics](https://github.com/ultralytics/ultralytics)
- **工具链**：BSTNNX 8.3.1 (`8.3.1-de1720ad`)
- **板端运行时**：libbsnnrt 0.13.0

训练代码不包含在本仓库中。

### 部署说明

- `det` / `seg` / `pose` / `depth`：640x640 RGB 输入（WHD INT8）；`l` 与 `x` 拆分为 `part1` + `part2` 两段在 NPU 串联执行。
- `cls`：224x224 RGB 图像分类输入（WHD INT8），输出 1000 类 ImageNet logits。
- `obb`：1024x1024 RGB 旋转框检测输入（WHD INT8），15 类 DOTAv1；`l` / `x` 为两段模型（NX-3000-D008-M 928 MiB CMA 下建议共享内部缓冲或顺序加载）。
- `sem`：1024x512 RGB 语义分割输入（WHD INT8），19 类 Cityscapes。
- `depth` 的五种规格均提供双平台模型包。`n`、`l-part2` 和 `x-part2` 将末端 Add 分配给 DSP 执行。

## 支持的模型

| 模型 | 任务 | 输入 | 段数 | NX-3000-D008-M (FPS) | NX-5000-D016-M (FPS) |
|-|-|-|-:|-:|-:|
| `yolo26n-det` | 目标检测 | 1x3x640x640 | 1 | [31.86](benchmarks/a1000/yolo26n-det-a1000/detect.md) | [65.68](benchmarks/c1200/yolo26n-det-c1200/detect.md) |
| `yolo26s-det` | 目标检测 | 1x3x640x640 | 1 | [26.66](benchmarks/a1000/yolo26s-det-a1000/detect.md) | [47.76](benchmarks/c1200/yolo26s-det-c1200/detect.md) |
| `yolo26m-det` | 目标检测 | 1x3x640x640 | 1 | [16.87](benchmarks/a1000/yolo26m-det-a1000/detect.md) | [29.34](benchmarks/c1200/yolo26m-det-c1200/detect.md) |
| `yolo26l-det` | 目标检测 | 1x3x640x640 | 2 | 11.42 ([1](benchmarks/a1000/yolo26l-det-part1-a1000/detect.md) + [2](benchmarks/a1000/yolo26l-det-part2-a1000/detect.md)) | 21.73 ([1](benchmarks/c1200/yolo26l-det-part1-c1200/detect.md) + [2](benchmarks/c1200/yolo26l-det-part2-c1200/detect.md)) |
| `yolo26x-det` | 目标检测 | 1x3x640x640 | 2 | 8.06 ([1](benchmarks/a1000/yolo26x-det-part1-a1000/detect.md) + [2](benchmarks/a1000/yolo26x-det-part2-a1000/detect.md)) | 14.17 ([1](benchmarks/c1200/yolo26x-det-part1-c1200/detect.md) + [2](benchmarks/c1200/yolo26x-det-part2-c1200/detect.md)) |
| `yolo26n-seg` | 实例分割 | 1x3x640x640 | 1 | [29.31](benchmarks/a1000/yolo26n-seg-a1000/segment.md) | [63.17](benchmarks/c1200/yolo26n-seg-c1200/segment.md) |
| `yolo26s-seg` | 实例分割 | 1x3x640x640 | 1 | [23.38](benchmarks/a1000/yolo26s-seg-a1000/segment.md) | [42.65](benchmarks/c1200/yolo26s-seg-c1200/segment.md) |
| `yolo26m-seg` | 实例分割 | 1x3x640x640 | 1 | [14.81](benchmarks/a1000/yolo26m-seg-a1000/segment.md) | [26.65](benchmarks/c1200/yolo26m-seg-c1200/segment.md) |
| `yolo26l-seg` | 实例分割 | 1x3x640x640 | 2 | 10.83 ([1](benchmarks/a1000/yolo26l-seg-part1-a1000/segment.md) + [2](benchmarks/a1000/yolo26l-seg-part2-a1000/segment.md)) | 19.45 ([1](benchmarks/c1200/yolo26l-seg-part1-c1200/segment.md) + [2](benchmarks/c1200/yolo26l-seg-part2-c1200/segment.md)) |
| `yolo26x-seg` | 实例分割 | 1x3x640x640 | 2 | 7.43 ([1](benchmarks/a1000/yolo26x-seg-part1-a1000/segment.md) + [2](benchmarks/a1000/yolo26x-seg-part2-a1000/segment.md)) | 12.43 ([1](benchmarks/c1200/yolo26x-seg-part1-c1200/segment.md) + [2](benchmarks/c1200/yolo26x-seg-part2-c1200/segment.md)) |
| `yolo26n-pose` | 姿态估计 | 1x3x640x640 | 1 | [31.57](benchmarks/a1000/yolo26n-pose-a1000/pose.md) | [65.45](benchmarks/c1200/yolo26n-pose-c1200/pose.md) |
| `yolo26s-pose` | 姿态估计 | 1x3x640x640 | 1 | [25.31](benchmarks/a1000/yolo26s-pose-a1000/pose.md) | [44.70](benchmarks/c1200/yolo26s-pose-c1200/pose.md) |
| `yolo26m-pose` | 姿态估计 | 1x3x640x640 | 1 | [16.80](benchmarks/a1000/yolo26m-pose-a1000/pose.md) | [29.18](benchmarks/c1200/yolo26m-pose-c1200/pose.md) |
| `yolo26l-pose` | 姿态估计 | 1x3x640x640 | 2 | 12.00 ([1](benchmarks/a1000/yolo26l-pose-part1-a1000/pose.md) + [2](benchmarks/a1000/yolo26l-pose-part2-a1000/pose.md)) | 21.36 ([1](benchmarks/c1200/yolo26l-pose-part1-c1200/pose.md) + [2](benchmarks/c1200/yolo26l-pose-part2-c1200/pose.md)) |
| `yolo26x-pose` | 姿态估计 | 1x3x640x640 | 2 | 8.58 ([1](benchmarks/a1000/yolo26x-pose-part1-a1000/pose.md) + [2](benchmarks/a1000/yolo26x-pose-part2-a1000/pose.md)) | 13.97 ([1](benchmarks/c1200/yolo26x-pose-part1-c1200/pose.md) + [2](benchmarks/c1200/yolo26x-pose-part2-c1200/pose.md)) |
| `yolo26n-cls` | 图像分类 | 1x3x224x224 | 1 | [247.27](benchmarks/a1000/yolo26n-cls-a1000/classify.md) | [442.39](benchmarks/c1200/yolo26n-cls-c1200/classify.md) |
| `yolo26s-cls` | 图像分类 | 1x3x224x224 | 1 | [211.39](benchmarks/a1000/yolo26s-cls-a1000/classify.md) | [349.45](benchmarks/c1200/yolo26s-cls-c1200/classify.md) |
| `yolo26m-cls` | 图像分类 | 1x3x224x224 | 1 | [134.24](benchmarks/a1000/yolo26m-cls-a1000/classify.md) | [225.35](benchmarks/c1200/yolo26m-cls-c1200/classify.md) |
| `yolo26l-cls` | 图像分类 | 1x3x224x224 | 1 | [91.35](benchmarks/a1000/yolo26l-cls-a1000/classify.md) | [156.34](benchmarks/c1200/yolo26l-cls-c1200/classify.md) |
| `yolo26x-cls` | 图像分类 | 1x3x224x224 | 1 | [65.28](benchmarks/a1000/yolo26x-cls-a1000/classify.md) | [102.68](benchmarks/c1200/yolo26x-cls-c1200/classify.md) |
| `yolo26n-obb` | 旋转框检测 | 1x3x1024x1024 | 1 | [12.82](benchmarks/a1000/yolo26n-obb-a1000/obb.md) | [27.54](benchmarks/c1200/yolo26n-obb-c1200/obb.md) |
| `yolo26s-obb` | 旋转框检测 | 1x3x1024x1024 | 1 | [9.93](benchmarks/a1000/yolo26s-obb-a1000/obb.md) | [18.23](benchmarks/c1200/yolo26s-obb-c1200/obb.md) |
| `yolo26m-obb` | 旋转框检测 | 1x3x1024x1024 | 1 | [6.56](benchmarks/a1000/yolo26m-obb-a1000/obb.md) | [12.16](benchmarks/c1200/yolo26m-obb-c1200/obb.md) |
| `yolo26l-obb` | 旋转框检测 | 1x3x1024x1024 | 2 | 4.54 ([1](benchmarks/a1000/yolo26l-obb-part1-a1000/obb.md) + [2](benchmarks/a1000/yolo26l-obb-part2-a1000/obb.md)) | 8.79 ([1](benchmarks/c1200/yolo26l-obb-part1-c1200/obb.md) + [2](benchmarks/c1200/yolo26l-obb-part2-c1200/obb.md)) |
| `yolo26x-obb` | 旋转框检测 | 1x3x1024x1024 | 2 | 3.34 ([1](benchmarks/a1000/yolo26x-obb-part1-a1000/obb.md) + [2](benchmarks/a1000/yolo26x-obb-part2-a1000/obb.md)) | 5.45 ([1](benchmarks/c1200/yolo26x-obb-part1-c1200/obb.md) + [2](benchmarks/c1200/yolo26x-obb-part2-c1200/obb.md)) |
| `yolo26n-sem` | 语义分割 | 1x3x512x1024 | 1 | [31.83](benchmarks/a1000/yolo26n-sem-a1000/semseg.md) | [75.69](benchmarks/c1200/yolo26n-sem-c1200/semseg.md) |
| `yolo26s-sem` | 语义分割 | 1x3x512x1024 | 1 | [25.69](benchmarks/a1000/yolo26s-sem-a1000/semseg.md) | [51.14](benchmarks/c1200/yolo26s-sem-c1200/semseg.md) |
| `yolo26m-sem` | 语义分割 | 1x3x512x1024 | 1 | [16.08](benchmarks/a1000/yolo26m-sem-a1000/semseg.md) | [31.25](benchmarks/c1200/yolo26m-sem-c1200/semseg.md) |
| `yolo26l-sem` | 语义分割 | 1x3x512x1024 | 1 | [10.75](benchmarks/a1000/yolo26l-sem-a1000/semseg.md) | [21.72](benchmarks/c1200/yolo26l-sem-c1200/semseg.md) |
| `yolo26x-sem` | 语义分割 | 1x3x512x1024 | 1 | [8.08](benchmarks/a1000/yolo26x-sem-a1000/semseg.md) | [13.52](benchmarks/c1200/yolo26x-sem-c1200/semseg.md) |
| `yolo26n-depth` | 深度估计 | 1x3x640x640 | 1 | [20.22](benchmarks/a1000/yolo26n-depth-a1000/depth.md) | [35.68](benchmarks/c1200/yolo26n-depth-c1200/depth.md) |
| `yolo26s-depth` | 深度估计 | 1x3x640x640 | 1 | [17.87](benchmarks/a1000/yolo26s-depth-a1000/depth.md) | [29.31](benchmarks/c1200/yolo26s-depth-c1200/depth.md) |
| `yolo26m-depth` | 深度估计 | 1x3x640x640 | 1 | [13.51](benchmarks/a1000/yolo26m-depth-a1000/depth.md) | [22.38](benchmarks/c1200/yolo26m-depth-c1200/depth.md) |
| `yolo26l-depth` | 深度估计 | 1x3x640x640 | 2 | 10.20 ([1](benchmarks/a1000/yolo26l-depth-part1-a1000/depth.md) + [2](benchmarks/a1000/yolo26l-depth-part2-a1000/depth.md)) | 17.32 ([1](benchmarks/c1200/yolo26l-depth-part1-c1200/depth.md) + [2](benchmarks/c1200/yolo26l-depth-part2-c1200/depth.md)) |
| `yolo26x-depth` | 深度估计 | 1x3x640x640 | 2 | 7.70 ([1](benchmarks/a1000/yolo26x-depth-part1-a1000/depth.md) + [2](benchmarks/a1000/yolo26x-depth-part2-a1000/depth.md)) | 12.33 ([1](benchmarks/c1200/yolo26x-depth-part1-c1200/depth.md) + [2](benchmarks/c1200/yolo26x-depth-part2-c1200/depth.md)) |

NX-3000-D008-M 上 `yolo26m-obb` 的性能数据取自复测。

每个模型包使用随机输入，batch 为 1。首次预热后，在板端用单调时钟仅测量 `bsnn_run` 和 `bsnn_wait`，不计输入复制、显式内存同步及 CPU 前后处理。每轮执行 N 次并计算平均时延，取 3 轮平均时延的中位数。折算 FPS 为 1000 除以时延（毫秒）。单包速率采用工具未舍入的时延换算，分段合计采用报告中各段的毫秒值。稳定性测试独立计数。多段模型按每个包独立测得的时延各计一次后求和，未计入段间处理和重复调用。此值不能代表完整任务吞吐量。 [测试方法](./evaluator/README_cn.md)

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

评测方法见 [evaluator/README_cn.md](./evaluator/README_cn.md)。

## 模型包

| 平台 | 模型 | 包目录（按执行顺序） | 大小 | 编译配置 | 测试报告 |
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

模型包在本仓库 `model/<芯片>/<包目录>/` 下，克隆后可直接在板端使用。执行 `sh tools/verify.sh --chip <芯片> <模型>` 按 `manifest.yaml` 校验每个文件的 SHA256。

## 目录结构

```text
.
├── README.md / README_cn.md
├── LICENSE                                # MIT 许可
├── manifest.yaml                          # 模型索引与逐文件 SHA256
├── model/<chip>/<package>/                # 编译后的模型包
├── conversion/                            # 浮点资产与编译配置
├── benchmarks/<chip>/<package>/<task>.md  # 逐包测试报告
├── runtime/{common,cpp*,python}/          # Python 与 C++ 示例、公共头文件
├── evaluator/                             # 性能与精度评测说明
├── test_data/                             # 示例输入与参考输出
└── tools/                                 # zoo.py、校验 / 运行 / 测速脚本、bsnn_bench
```

## 快速开始

板端需要：libbsnnrt 0.13.0 与 PyBSNN，Python 3 及 numpy、opencv-python、PyYAML，C++ 示例需要 g++ / CMake。

在板端执行 `python3 -c "import pybsnn"` 检查依赖。若未安装，请从目标板系统镜像配套的 SDK 发布包获取匹配 Python ABI 和 libbsnnrt 的 wheel，复制到板端后执行以下命令。仓库不含 wheel。

```bash
read -r -p "PyBSNN wheel path: " PYBSNN_WHEEL
sh tools/install_pybsnn.sh "$PYBSNN_WHEEL"
```

```bash
# 板端，在仓库根目录执行（在 NX-3000-D008-M 平台上使用 --chip a1000）
python3 tools/zoo.py list
sh tools/verify.sh --chip c1200 yolo26n-det
sh tools/run.sh yolo26n-det --chip c1200
sh tools/benchmark.sh yolo26n-det --chip c1200

# Python 示例（PyBSNN）
(cd runtime/python && python3 pybsnn_det_demo.py yolo26n-det)

# C++ 示例（板端原生编译）
sh tools/build.sh
(cd runtime/cpp_det && bash run_demo.sh)
```

自行编译模型请参考 [conversion/README_cn.md](./conversion/README_cn.md)。

## 许可

本仓库中的代码与文档遵循 MIT 许可，见 [LICENSE](./LICENSE)。

模型衍生自以下第三方项目与数据集，使用和分发编译后的模型同样须遵守其对应许可：

| 组件 | 来源 | 许可 |
|-|-|-|
| Model code and weights | [ultralytics/ultralytics](https://github.com/ultralytics/ultralytics) | AGPL-3.0 |
| Training data | [COCO 2017 / ImageNet-1k / DOTAv1 / Cityscapes / Depth](https://cocodataset.org/) | Dataset-specific licenses |
