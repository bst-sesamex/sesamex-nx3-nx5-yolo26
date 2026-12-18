# YOLO26 · `yolo26n-obb-c1200`

Oriented object detection · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26n-obb`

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
| Latency (median) | **36.306 ms** (rounds: 36.323, 36.304, 36.306 ms, 20 inferences per round) |
| Equivalent rate | **27.54 FPS** |
| Probe latency | 36.267 ms |
| NPU memory | 172.2 MiB (weights 2.7 MiB, internal 164.6 MiB, I/O 5.0 MiB) |
| Stability | 136 inferences in 5.01 s, 0 failures |
| Model UID | `0x69214d42` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x1024x1024 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/c1200/yolo26n-obb-c1200/`, compiled from [`conversion/configs/c1200/yolo26n-obb-c1200/obb.yaml`](../../../conversion/configs/c1200/yolo26n-obb-c1200/obb.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 2,783,808 | `633e7c7fc0175c4312372791b7cc7a8fcfbdf0681926b9804984344dd5506273` |
| `yolo26n-obb.ModelGraph.bin` | 1,820 | `f8f456d26faaa39b47c90a9acf25d52850e55b5a401ede79a5474795c6b00ecb` |
| `yolo26n-obb.ModelGraph.bin.txt` | 32,532 | `c58e83c755f8f364aebadf79e2c8806531f84768059d2b40131c15c59946db16` |
| `yolo26n-obb.meta` | 2,718 | `b7790efdeae645423bcda8eecedbcba995ed6720cb861222e60be659909092f9` |
| `yolo26n-obb.sdag.bin` | 161,792 | `2d3cd782a4152ce6b520c32a28a6acd960af5be832a49e7b0189c2a508dbaef8` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26n-obb
sh tools/benchmark.sh yolo26n-obb --chip c1200
```
