# YOLO26 · `yolo26n-depth-a1000`

Depth estimation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26n-depth`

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
| Latency (median) | **49.455 ms** (rounds: 49.430, 49.490, 49.455 ms, 20 inferences per round) |
| Equivalent rate | **20.22 FPS** |
| Probe latency | 49.528 ms |
| NPU memory | 75.9 MiB (weights 5.2 MiB, internal 57.0 MiB, I/O 13.7 MiB) |
| Stability | 100 inferences in 5.03 s, 0 failures |
| Model UID | `0xf96e42ca` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/yolo26n-depth-a1000/`, compiled from [`conversion/configs/a1000/yolo26n-depth-a1000/depth.yaml`](../../../conversion/configs/a1000/yolo26n-depth-a1000/depth.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 5,401,152 | `3221298d4ce10b880a2d69f92eaaefe7f2c71c2ad34d98a63eb0e4e093df530f` |
| `yolo26n-depth.ModelGraph.bin` | 1,592 | `69ebb8c16104fff5f02a3798ca4effa0ea1034cc5820ce06fd5fbd4faf62d070` |
| `yolo26n-depth.ModelGraph.bin.txt` | 28,529 | `beef087061e7eaf7b22901fc15f560df4226f689185049db137c01b8aaa5b81c` |
| `yolo26n-depth.meta` | 1,575 | `ce35b046400fa525e43e56c2dbe1c5e5f0c0254bd8074fe9b102678f1971bf99` |
| `yolo26n-depth.sdag.bin` | 256,768 | `f0c867ec4b99eaf38c2444d0f5bd7e764dac86b0513fb3803e32edf0b403b274` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26n-depth
sh tools/benchmark.sh yolo26n-depth --chip a1000
```
