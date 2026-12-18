# YOLO26 · `yolo26x-pose-part1-a1000`

Pose estimation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-pose`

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
| Latency (median) | **65.733 ms** (rounds: 65.745, 65.730, 65.733 ms, 20 inferences per round) |
| Equivalent rate | **15.21 FPS** |
| Probe latency | 65.763 ms |
| NPU memory | 240.8 MiB (weights 24.5 MiB, internal 208.7 MiB, I/O 7.6 MiB) |
| Stability | 76 inferences in 5.05 s, 0 failures |
| `yolo26x-pose` (each package once) | **116.493 ms / 8.58 FPS** |
| Model UID | `0x36c93f47` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26x-pose-part1-a1000/`, compiled from [`conversion/configs/a1000/yolo26x-pose-part1-a1000/pose.yaml`](../../../conversion/configs/a1000/yolo26x-pose-part1-a1000/pose.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 25,722,240 | `ab876a9cf4d513a75b43ea6d5943132ccf73c4b7b02d68185f142b36dfc700e6` |
| `yolo26x-pose-part1.ModelGraph.bin` | 1,156 | `36d6d71fe3f2d7cf0e8ae0e21210ee21c9f9f2ce62b3e92d256a956ccecc55ce` |
| `yolo26x-pose-part1.ModelGraph.bin.txt` | 20,659 | `21db1a65a002f42cbac2f6b72a62e0f992f7a42a19bc27b12bd9e93c1b801add` |
| `yolo26x-pose-part1.meta` | 2,757 | `eefa52e9763cce3f03fe4cbcde17245829828410ee0b743e604531c0f8e9abd5` |
| `yolo26x-pose-part1.sdag.bin` | 374,784 | `15de52d6004920a7ec8d6507e52b695b20fb7aec105de3470520a39155843c9b` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26x-pose
sh tools/benchmark.sh yolo26x-pose --chip a1000
```
