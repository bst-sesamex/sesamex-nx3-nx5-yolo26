# YOLO26 · `yolo26l-det-part1-a1000`

Object detection · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-det`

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
| Latency (median) | **48.320 ms** (rounds: 48.322, 48.320, 48.317 ms, 20 inferences per round) |
| Equivalent rate | **20.70 FPS** |
| Probe latency | 48.330 ms |
| NPU memory | 155.5 MiB (weights 10.9 MiB, internal 139.1 MiB, I/O 5.5 MiB) |
| Stability | 103 inferences in 5.03 s, 0 failures |
| `yolo26l-det` (each package once) | **87.548 ms / 11.42 FPS** |
| Model UID | `0x783de8d5` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26l-det-part1-a1000/`, compiled from [`conversion/configs/a1000/yolo26l-det-part1-a1000/detect.yaml`](../../../conversion/configs/a1000/yolo26l-det-part1-a1000/detect.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 11,470,848 | `2857c5c9a75d26bed7a3c6c0af98f6dc3bac6fcbf74ed64888b3b3386ac8925d` |
| `yolo26l-det-part1.ModelGraph.bin` | 1,156 | `36d6d71fe3f2d7cf0e8ae0e21210ee21c9f9f2ce62b3e92d256a956ccecc55ce` |
| `yolo26l-det-part1.ModelGraph.bin.txt` | 20,659 | `21db1a65a002f42cbac2f6b72a62e0f992f7a42a19bc27b12bd9e93c1b801add` |
| `yolo26l-det-part1.meta` | 2,757 | `bfa6da285910d4120de12c7afb7dfca87e2f7ac408d142f01809523bed53e8e4` |
| `yolo26l-det-part1.sdag.bin` | 373,760 | `e8695f00c4edc010757ebe30253223ab599573b198e9dd83951378c8c4c74655` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26l-det
sh tools/benchmark.sh yolo26l-det --chip a1000
```
