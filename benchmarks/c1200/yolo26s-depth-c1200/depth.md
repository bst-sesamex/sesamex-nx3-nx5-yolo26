# YOLO26 · `yolo26s-depth-c1200`

Depth estimation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26s-depth`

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
| Latency (median) | **34.117 ms** (rounds: 34.135, 34.117, 34.115 ms, 20 inferences per round) |
| Equivalent rate | **29.31 FPS** |
| Probe latency | 34.047 ms |
| NPU memory | 131.2 MiB (weights 11.8 MiB, internal 105.8 MiB, I/O 13.7 MiB) |
| Stability | 145 inferences in 5.02 s, 0 failures |
| Model UID | `0x96046d4f` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/yolo26s-depth-c1200/`, compiled from [`conversion/configs/c1200/yolo26s-depth-c1200/depth.yaml`](../../../conversion/configs/c1200/yolo26s-depth-c1200/depth.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 12,347,072 | `8c594c3910a198b1bfa31a4265adfcfd6c80ed8e78aeac172a199055f69a87fb` |
| `yolo26s-depth.ModelGraph.bin` | 1,560 | `d9e1ede5ec03e3df5feb9551508229cea1faba0eaede971618f6086d327b15f6` |
| `yolo26s-depth.ModelGraph.bin.txt` | 27,948 | `0c5185184af227448d88513721ca611df09031e9f7e3841cbe22ea6e990dc8be` |
| `yolo26s-depth.meta` | 1,574 | `5da77f4b7db80229a5625b1371cd9bbbfcf6aff2c2c8aedecd7d5958ea5f23fb` |
| `yolo26s-depth.sdag.bin` | 141,312 | `938c0ff1558abdde7a187f3a5542e911bcae2aec91e7aeb7f0a7ca022120a10b` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26s-depth
sh tools/benchmark.sh yolo26s-depth --chip c1200
```
