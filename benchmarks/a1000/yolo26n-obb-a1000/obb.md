# YOLO26 · `yolo26n-obb-a1000`

Oriented object detection · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26n-obb`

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
| Latency (median) | **77.988 ms** (rounds: 77.981, 77.988, 77.994 ms, 20 inferences per round) |
| Equivalent rate | **12.82 FPS** |
| Probe latency | 77.966 ms |
| NPU memory | 136.1 MiB (weights 2.7 MiB, internal 128.5 MiB, I/O 5.0 MiB) |
| Stability | 64 inferences in 5.06 s, 0 failures |
| Model UID | `0x7a6b404f` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x1024x1024 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26n-obb-a1000/`, compiled from [`conversion/configs/a1000/yolo26n-obb-a1000/obb.yaml`](../../../conversion/configs/a1000/yolo26n-obb-a1000/obb.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 2,783,808 | `d7386dfeb92ec4c999ffa5d1fa3a25afe1b04c56810e7a84d3f781632ecf51ae` |
| `yolo26n-obb.ModelGraph.bin` | 1,820 | `f8f456d26faaa39b47c90a9acf25d52850e55b5a401ede79a5474795c6b00ecb` |
| `yolo26n-obb.ModelGraph.bin.txt` | 32,532 | `c58e83c755f8f364aebadf79e2c8806531f84768059d2b40131c15c59946db16` |
| `yolo26n-obb.meta` | 2,721 | `76379f724c778f8d56638810b52e600f14f4cd320ff56f903918f6252f195252` |
| `yolo26n-obb.sdag.bin` | 456,960 | `2b4286e4af4a0de946938da0b263acb369435cc5c84a16e11df16677c4d00d36` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26n-obb
sh tools/benchmark.sh yolo26n-obb --chip a1000
```
