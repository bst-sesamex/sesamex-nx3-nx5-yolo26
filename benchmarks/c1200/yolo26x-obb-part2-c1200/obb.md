# YOLO26 · `yolo26x-obb-part2-c1200`

Oriented object detection · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-obb`

## Test environment

| Item | Value |
|---|---|
| Board | Aura · NX-5 (C1200) |
| System | BST OS `V2.1.1_20261210-224245_391612`, kernel `6.1.64-rt17` |
| Runtime | libbsnnrt `0.13.0`, bstnpu `0.2.3`, firmware `master-v8.0.0`, auto engine |
| Tool | `tools/bench/bsnn_bench` (native C++17 build) |
| Method | Random input, batch 1. One untimed warm-up. Each of three rounds averages N synchronous `bsnn_run` + `bsnn_wait` calls. Report the median of the round means. Exclude input copies, explicit memory synchronization, CPU preprocessing and postprocessing. |
| Round length | A separate probe selects 50, 20, 8 or 3 calls per round at thresholds of 15, 80 and 300 ms. |
| Stability | Separate back-to-back run for at least 5 seconds after timing. |
| Date | 2026-12-18 |

## Results

| Item | Value |
|---|---|
| Timing status | Completed |
| Latency (median) | **67.288 ms** (rounds: 67.281, 67.312, 67.288 ms, 20 inferences per round) |
| Equivalent rate | **14.86 FPS** |
| Probe latency | 67.225 ms |
| NPU memory | 482.6 MiB (weights 28.1 MiB, internal 436.7 MiB, I/O 17.7 MiB) |
| Stability | 72 inferences in 5.03 s, 0 failures |
| `yolo26x-obb` (each package once) | **183.599 ms / 5.45 FPS** |
| Model UID | `0x461ff19f` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `p3` | 1x768x128x128 | INT8 | DEFAULT | DWH |
| input `p4` | 1x768x64x64 | INT8 | DEFAULT | DWH |
| input `p5` | 1x768x32x32 | INT8 | DEFAULT | DWH |
| outputs | 3 tensors | | | |

## Package

Directory `model/c1200/yolo26x-obb-part2-c1200/`, compiled from [`conversion/configs/c1200/yolo26x-obb-part2-c1200/obb.yaml`](../../../conversion/configs/c1200/yolo26x-obb-part2-c1200/obb.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 29,491,520 | `3811ceae890baa9da05d46f654f9637c19478bd21ec7835e68d2437577258221` |
| `yolo26x-obb-part2.ModelGraph.bin` | 1,436 | `573a7ae1282dba2e24403f94e92822fe0fec2436cd14945cc6e6dea1c57fde62` |
| `yolo26x-obb-part2.ModelGraph.bin.txt` | 25,621 | `4720573b85481a16f9b8850ef30c295d8d58d6be6a8c6f1c7b5db1b55ec81ac3` |
| `yolo26x-obb-part2.meta` | 3,827 | `1d7e8f80dffdd8568ec36d4eb102fd9e3afcaf1c34f39ce8bcd21f42d6854d40` |
| `yolo26x-obb-part2.sdag.bin` | 132,864 | `0e45074c65d9269f8d2b3cc4c8d17bc01a73bcbb4469c905592f6a8b72beeb3d` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26x-obb
sh tools/benchmark.sh yolo26x-obb --chip c1200
```
