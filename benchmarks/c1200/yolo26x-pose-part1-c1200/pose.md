# YOLO26 · `yolo26x-pose-part1-c1200`

Pose estimation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-pose`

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
| Latency (median) | **37.383 ms** (rounds: 37.383, 37.362, 37.383 ms, 20 inferences per round) |
| Equivalent rate | **26.75 FPS** |
| Probe latency | 37.344 ms |
| NPU memory | 275.2 MiB (weights 24.5 MiB, internal 243.0 MiB, I/O 7.6 MiB) |
| Stability | 133 inferences in 5.02 s, 0 failures |
| `yolo26x-pose` (each package once) | **71.569 ms / 13.97 FPS** |
| Model UID | `0xbfa02236` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/c1200/yolo26x-pose-part1-c1200/`, compiled from [`conversion/configs/c1200/yolo26x-pose-part1-c1200/pose.yaml`](../../../conversion/configs/c1200/yolo26x-pose-part1-c1200/pose.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 25,722,240 | `bc8daa130fe364f9f8c699af0c85b64a0aa1ccdee4ad37f257407b03079bd872` |
| `yolo26x-pose-part1.ModelGraph.bin` | 1,156 | `36d6d71fe3f2d7cf0e8ae0e21210ee21c9f9f2ce62b3e92d256a956ccecc55ce` |
| `yolo26x-pose-part1.ModelGraph.bin.txt` | 20,659 | `21db1a65a002f42cbac2f6b72a62e0f992f7a42a19bc27b12bd9e93c1b801add` |
| `yolo26x-pose-part1.meta` | 2,755 | `cf6b319f25a0f486a6b2c57fb4c1040becae109b86cfba34898a40770f76044e` |
| `yolo26x-pose-part1.sdag.bin` | 107,520 | `b9ccfae16a6e2e9485d3667620988ba6f86a97f1311b3259b7c7e66904c20e28` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26x-pose
sh tools/benchmark.sh yolo26x-pose --chip c1200
```
