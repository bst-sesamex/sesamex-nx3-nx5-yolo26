# YOLO26 · `yolo26m-depth-c1200`

Depth estimation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26m-depth`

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
| Latency (median) | **44.686 ms** (rounds: 44.691, 44.686, 44.663 ms, 20 inferences per round) |
| Equivalent rate | **22.38 FPS** |
| Probe latency | 44.879 ms |
| NPU memory | 224.4 MiB (weights 21.4 MiB, internal 189.4 MiB, I/O 13.7 MiB) |
| Stability | 111 inferences in 5.02 s, 0 failures |
| Model UID | `0x10410a37` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/yolo26m-depth-c1200/`, compiled from [`conversion/configs/c1200/yolo26m-depth-c1200/depth.yaml`](../../../conversion/configs/c1200/yolo26m-depth-c1200/depth.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 22,438,976 | `3437da2c4e76d842516040e051ab759b3ee5e431ede22a1cf39e3e58c16528d1` |
| `yolo26m-depth.ModelGraph.bin` | 1,704 | `016ef1a3a9970ffb3e24d5d5c4bbe47d3b413d885912d1cec12d2b3a92c59392` |
| `yolo26m-depth.ModelGraph.bin.txt` | 30,615 | `2fdf2dae4cac27d31cdfee5c3d0828526689d348e2df9085729957874e7e8630` |
| `yolo26m-depth.meta` | 1,573 | `9ee9d8ebf740e301ae15316e0e3682166b3b78ab6c0905c746c1e0517d7cc552` |
| `yolo26m-depth.sdag.bin` | 155,904 | `c867f1ccd71d084aab6abff4d927df0387b6c4049d565b1afdb7da6df91a1c75` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26m-depth
sh tools/benchmark.sh yolo26m-depth --chip c1200
```
