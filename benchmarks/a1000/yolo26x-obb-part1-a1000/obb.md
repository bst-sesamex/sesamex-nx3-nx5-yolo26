# YOLO26 · `yolo26x-obb-part1-a1000`

Oriented object detection · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-obb`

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
| Latency (median) | **193.185 ms** (rounds: 193.154, 193.185, 193.882 ms, 8 inferences per round) |
| Equivalent rate | **5.18 FPS** |
| Probe latency | 193.204 ms |
| NPU memory | 621.2 MiB (weights 27.9 MiB, internal 573.8 MiB, I/O 19.5 MiB) |
| Stability | 26 inferences in 5.07 s, 0 failures |
| `yolo26x-obb` (each package once) | **299.653 ms / 3.34 FPS** |
| Model UID | `0x953f4a86` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x1024x1024 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26x-obb-part1-a1000/`, compiled from [`conversion/configs/a1000/yolo26x-obb-part1-a1000/obb.yaml`](../../../conversion/configs/a1000/yolo26x-obb-part1-a1000/obb.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 29,264,384 | `b7e6fd3a3438dc25af341fdd0cbea2cc76f55060d76fed2dd87b665f63311073` |
| `yolo26x-obb-part1.ModelGraph.bin` | 1,420 | `820e3b89bc7c29f470f049d792f80282e9a07b8008f76bf44b82c5a2df8a17af` |
| `yolo26x-obb-part1.ModelGraph.bin.txt` | 25,411 | `67fd781a897a6e595999696f95486e62923f9ba2afcbf1cab1899bce6c327e68` |
| `yolo26x-obb-part1.meta` | 2,697 | `40c614ed4c97dc72f55cb225388a8b75555773558953d526eb902ae2f7dd0a84` |
| `yolo26x-obb-part1.sdag.bin` | 824,320 | `0b9fa2d4d5d894f5c8f93f8618762e38d429b78c586d0d67751c22092c884e00` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26x-obb
sh tools/benchmark.sh yolo26x-obb --chip a1000
```
