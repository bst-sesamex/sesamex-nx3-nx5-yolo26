# YOLO26 · `yolo26l-obb-part2-a1000`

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
| Latency (median) | **71.923 ms** (rounds: 72.015, 71.902, 71.923 ms, 20 inferences per round) |
| Equivalent rate | **13.90 FPS** |
| Probe latency | 71.856 ms |
| NPU memory | 291.4 MiB (weights 12.7 MiB, internal 266.2 MiB, I/O 12.5 MiB) |
| Stability | 67 inferences in 5.05 s, 0 failures |
| `yolo26l-obb` (each package once) | **220.148 ms / 4.54 FPS** |
| Model UID | `0x794053f3` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `p3` | 1x512x128x128 | INT8 | DEFAULT | DWH |
| input `p4` | 1x512x64x64 | INT8 | DEFAULT | DWH |
| input `p5` | 1x512x32x32 | INT8 | DEFAULT | DWH |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26l-obb-part2-a1000/`, compiled from [`conversion/configs/a1000/yolo26l-obb-part2-a1000/obb.yaml`](../../../conversion/configs/a1000/yolo26l-obb-part2-a1000/obb.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 13,313,600 | `43b44c985d9c8f079b4919f747418334eb02e167a929882ca1a0f7a8eaf31609` |
| `yolo26l-obb-part2.ModelGraph.bin` | 1,436 | `573a7ae1282dba2e24403f94e92822fe0fec2436cd14945cc6e6dea1c57fde62` |
| `yolo26l-obb-part2.ModelGraph.bin.txt` | 25,621 | `4720573b85481a16f9b8850ef30c295d8d58d6be6a8c6f1c7b5db1b55ec81ac3` |
| `yolo26l-obb-part2.meta` | 3,831 | `3a58076efc124303981d8c22febe45fb5a32a359575a87e7a6c7cdcd9c293c2e` |
| `yolo26l-obb-part2.sdag.bin` | 335,104 | `3e99bf0b24c5bd25a5fc7ad7d4efedcd003ae290ec0f3023875cad521f4c557b` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26l-obb
sh tools/benchmark.sh yolo26l-obb --chip a1000
```
