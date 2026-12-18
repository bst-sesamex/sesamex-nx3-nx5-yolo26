# YOLO26 · `yolo26s-det-c1200`

Object detection · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26s-det`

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
| Latency (median) | **20.939 ms** (rounds: 20.957, 20.937, 20.939 ms, 20 inferences per round) |
| Equivalent rate | **47.76 FPS** |
| Probe latency | 20.918 ms |
| NPU memory | 112.8 MiB (weights 9.5 MiB, internal 100.6 MiB, I/O 2.7 MiB) |
| Stability | 237 inferences in 5.02 s, 0 failures |
| Model UID | `0x763bdb02` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 2 tensors | | | |

## Package

Directory `model/c1200/yolo26s-det-c1200/`, compiled from [`conversion/configs/c1200/yolo26s-det-c1200/detect.yaml`](../../../conversion/configs/c1200/yolo26s-det-c1200/detect.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 9,936,512 | `771f90e6acfc24a4e23d976c613e69de77db147f8f6f1caad5f39ff6106bdde2` |
| `yolo26s-det.ModelGraph.bin` | 1,680 | `b6fc88276e2f3c20c679199f5ef21caa272120c287c075291351a46aef898128` |
| `yolo26s-det.ModelGraph.bin.txt` | 30,153 | `788be1646f13d3f06750554f266beb2a3ed38f92fdbeb9d31fe3226376fe921d` |
| `yolo26s-det.meta` | 2,142 | `7127d67690bc5b29705b1b8aab74b117323e1dae21771cbcb8a8adccd74c8725` |
| `yolo26s-det.sdag.bin` | 155,392 | `8ffed9ceeae45289655a6a646cdf32dc10786b28140f6b661f4d448dec01afcc` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26s-det
sh tools/benchmark.sh yolo26s-det --chip c1200
```
