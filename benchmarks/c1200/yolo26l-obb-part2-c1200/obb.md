# YOLO26 · `yolo26l-obb-part2-c1200`

Oriented object detection · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-obb`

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
| Latency (median) | **42.372 ms** (rounds: 42.376, 42.372, 42.346 ms, 20 inferences per round) |
| Equivalent rate | **23.60 FPS** |
| Probe latency | 42.313 ms |
| NPU memory | 300.8 MiB (weights 12.7 MiB, internal 275.7 MiB, I/O 12.5 MiB) |
| Stability | 114 inferences in 5.02 s, 0 failures |
| `yolo26l-obb` (each package once) | **113.719 ms / 8.79 FPS** |
| Model UID | `0x4e590890` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `p3` | 1x512x128x128 | INT8 | DEFAULT | DWH |
| input `p4` | 1x512x64x64 | INT8 | DEFAULT | DWH |
| input `p5` | 1x512x32x32 | INT8 | DEFAULT | DWH |
| outputs | 3 tensors | | | |

## Package

Directory `model/c1200/yolo26l-obb-part2-c1200/`, compiled from [`conversion/configs/c1200/yolo26l-obb-part2-c1200/obb.yaml`](../../../conversion/configs/c1200/yolo26l-obb-part2-c1200/obb.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 13,313,600 | `6142ff7023a7ce742ac04bbfa6a4f51b55aa9d8d80acabce45af44b6b68de9f5` |
| `yolo26l-obb-part2.ModelGraph.bin` | 1,436 | `573a7ae1282dba2e24403f94e92822fe0fec2436cd14945cc6e6dea1c57fde62` |
| `yolo26l-obb-part2.ModelGraph.bin.txt` | 25,621 | `4720573b85481a16f9b8850ef30c295d8d58d6be6a8c6f1c7b5db1b55ec81ac3` |
| `yolo26l-obb-part2.meta` | 3,828 | `98286719e36bc0ec566c557d81a4040a45c0224daeadfc76151defb0e3381ba8` |
| `yolo26l-obb-part2.sdag.bin` | 129,280 | `f9c87fb60969d64816271112ec60f0ebf217146d54ecfd68c38f37fbe253d8c4` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26l-obb
sh tools/benchmark.sh yolo26l-obb --chip c1200
```
