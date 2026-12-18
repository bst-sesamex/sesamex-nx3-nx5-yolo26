# YOLO26 · `yolo26s-pose-a1000`

Pose estimation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26s-pose`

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
| Latency (median) | **39.509 ms** (rounds: 39.513, 39.509, 39.503 ms, 20 inferences per round) |
| Equivalent rate | **25.31 FPS** |
| Probe latency | 39.511 ms |
| NPU memory | 111.6 MiB (weights 10.5 MiB, internal 98.4 MiB, I/O 2.7 MiB) |
| Stability | 126 inferences in 5.03 s, 0 failures |
| Model UID | `0x2a54c2b0` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26s-pose-a1000/`, compiled from [`conversion/configs/a1000/yolo26s-pose-a1000/pose.yaml`](../../../conversion/configs/a1000/yolo26s-pose-a1000/pose.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 11,025,728 | `1cda06a8d41940c4c0c42b71e06ec5751ff805662c9e1d19cb2e14f646aa9255` |
| `yolo26s-pose.ModelGraph.bin` | 1,836 | `7d4e667c9a2f5b0fa73bd73a8448444142fa64804ef939f5d0d98ada236d081f` |
| `yolo26s-pose.ModelGraph.bin.txt` | 32,822 | `a7ab4579586b8a6775b719fa37187e5320b6adacae7679976e5a04599995565a` |
| `yolo26s-pose.meta` | 2,707 | `f214c3abcd114bafc869d8839703204b0fc1571d2ff1cab254d77175d31323f7` |
| `yolo26s-pose.sdag.bin` | 281,600 | `8e1d9e26f0234a540319935967f74b4a3d5c529395280cc1f4c0b43e3f7f7d60` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26s-pose
sh tools/benchmark.sh yolo26s-pose --chip a1000
```
