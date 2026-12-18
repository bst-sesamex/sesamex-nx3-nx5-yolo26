# YOLO26 · `yolo26x-sem-c1200`

Semantic segmentation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-sem`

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
| Latency (median) | **73.968 ms** (rounds: 74.096, 73.968, 73.913 ms, 20 inferences per round) |
| Equivalent rate | **13.52 FPS** |
| Probe latency | 74.118 ms |
| NPU memory | 510.7 MiB (weights 36.2 MiB, internal 472.8 MiB, I/O 1.8 MiB) |
| Stability | 68 inferences in 5.05 s, 0 failures |
| Model UID | `0x4a706727` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x512x1024 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/yolo26x-sem-c1200/`, compiled from [`conversion/configs/c1200/yolo26x-sem-c1200/semseg.yaml`](../../../conversion/configs/c1200/yolo26x-sem-c1200/semseg.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 37,980,864 | `24b2d9d6a898549abafd9819dedeee8873badd6c4db339856f5961fc6b0213ca` |
| `yolo26x-sem.ModelGraph.bin` | 1,956 | `528b6edc78c292f567616bf61f7543c755c61b5063efda905c0a3cacca95fdfb` |
| `yolo26x-sem.ModelGraph.bin.txt` | 35,286 | `95f0894946b2cd55091a6fa338e8f3e507b50cfd7731f54918751f359d3a421f` |
| `yolo26x-sem.meta` | 1,816 | `1469f8e855bb922faa5087a4595b6f451aa4286b8c6c71d0f45059ffdc62ae3d` |
| `yolo26x-sem.sdag.bin` | 186,368 | `c188cf2ba8bfccfc6c5a939aedb12ef741aa3b66767c18f8f11f7c112d94fcf2` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26x-sem
sh tools/benchmark.sh yolo26x-sem --chip c1200
```
