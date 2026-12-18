# YOLO26 · `yolo26l-obb-part1-a1000`

Oriented object detection · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-obb`

## Test environment

| Item | Value |
|---|---|
| Board | Kalos · NX-3 (A1000) |
| System | BST OS `2.1.0_20261117-001338_371859`, kernel `5.10.59+2.0.0-rt52` |
| Runtime | libbsnnrt `0.13.0`, bstnpu `0.1.5`, firmware `master-v8.0.0`, auto engine |
| Tool | `tools/bench/bsnn_bench` (native C++17 build) |
| Method | Random input, batch 1. One untimed warm-up. Each of three rounds averages N synchronous `bsnn_run` + `bsnn_wait` calls. Report the median of the round means. Exclude input copies, explicit memory synchronization, CPU preprocessing and postprocessing. |
| Round length | A separate probe selects 50, 20, 8 or 3 calls per round at thresholds of 15, 80 and 300 ms. |
| Stability | Separate back-to-back run for at least 5 seconds after timing. |
| Date | 2026-12-18 |

## Results

| Item | Value |
|---|---|
| Timing status | Completed |
| Latency (median) | **148.225 ms** (rounds: 148.225, 148.544, 148.212 ms, 8 inferences per round) |
| Equivalent rate | **6.75 FPS** |
| Probe latency | 148.136 ms |
| NPU memory | 409.0 MiB (weights 12.5 MiB, internal 382.5 MiB, I/O 14.0 MiB) |
| Stability | 34 inferences in 5.09 s, 0 failures |
| `yolo26l-obb` (each package once) | **220.148 ms / 4.54 FPS** |
| Model UID | `0x3afdfe3d` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x1024x1024 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26l-obb-part1-a1000/`, compiled from [`conversion/configs/a1000/yolo26l-obb-part1-a1000/obb.yaml`](../../../conversion/configs/a1000/yolo26l-obb-part1-a1000/obb.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 13,155,456 | `bcd3049e60cd6fdeefb360dde2a229287196732a3db0be3c7792ec9e06b9548b` |
| `yolo26l-obb-part1.ModelGraph.bin` | 1,420 | `820e3b89bc7c29f470f049d792f80282e9a07b8008f76bf44b82c5a2df8a17af` |
| `yolo26l-obb-part1.ModelGraph.bin.txt` | 25,411 | `67fd781a897a6e595999696f95486e62923f9ba2afcbf1cab1899bce6c327e68` |
| `yolo26l-obb-part1.meta` | 2,697 | `5e1187af8c2fd73db7f3c31d68f76d05e3c93627662528b41e27a53d73fb28c5` |
| `yolo26l-obb-part1.sdag.bin` | 818,432 | `67eef3daf027925f29d9e287c5e1bc2c6d8de493ece6fe8e73b96fad110249af` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26l-obb
sh tools/benchmark.sh yolo26l-obb --chip a1000
```
