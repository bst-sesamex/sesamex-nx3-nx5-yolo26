# YOLO26 · `yolo26m-pose-c1200`

Pose estimation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26m-pose`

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
| Latency (median) | **34.271 ms** (rounds: 34.267, 34.271, 34.272 ms, 20 inferences per round) |
| Equivalent rate | **29.18 FPS** |
| Probe latency | 34.364 ms |
| NPU memory | 226.4 MiB (weights 21.4 MiB, internal 202.3 MiB, I/O 2.7 MiB) |
| Stability | 145 inferences in 5.00 s, 0 failures |
| Model UID | `0x0b97a8ff` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/c1200/yolo26m-pose-c1200/`, compiled from [`conversion/configs/c1200/yolo26m-pose-c1200/pose.yaml`](../../../conversion/configs/c1200/yolo26m-pose-c1200/pose.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 22,424,000 | `7f8fc9922d69d2c9d3632cd3de48560e8470ed0d5dc57640f36f8c98e9e5df0e` |
| `yolo26m-pose.ModelGraph.bin` | 1,964 | `5426196dbc23115d8052fd8c0acdc8178f7b0b7e70070af231b5654846709e3b` |
| `yolo26m-pose.ModelGraph.bin.txt` | 35,197 | `943a726c2633a348ff3c8003cddc5ede4f2bf4fd431c9b82fb90d9805d4272b6` |
| `yolo26m-pose.meta` | 2,703 | `2b2f6fddc515056be042360332cc007f853cb68b88ff2a5cab661d0f009b8374` |
| `yolo26m-pose.sdag.bin` | 177,920 | `7c2271dbf2615a11284ec897cb35d7805a0843ba1802647eee242125b168316b` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26m-pose
sh tools/benchmark.sh yolo26m-pose --chip c1200
```
