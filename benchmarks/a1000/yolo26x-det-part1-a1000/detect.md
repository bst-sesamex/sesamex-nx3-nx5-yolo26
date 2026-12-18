# YOLO26 · `yolo26x-det-part1-a1000`

Object detection · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-det`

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
| Latency (median) | **65.736 ms** (rounds: 65.736, 65.728, 65.746 ms, 20 inferences per round) |
| Equivalent rate | **15.21 FPS** |
| Probe latency | 65.766 ms |
| NPU memory | 240.8 MiB (weights 24.5 MiB, internal 208.7 MiB, I/O 7.6 MiB) |
| Stability | 76 inferences in 5.05 s, 0 failures |
| `yolo26x-det` (each package once) | **124.059 ms / 8.06 FPS** |
| Model UID | `0x351d408d` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26x-det-part1-a1000/`, compiled from [`conversion/configs/a1000/yolo26x-det-part1-a1000/detect.yaml`](../../../conversion/configs/a1000/yolo26x-det-part1-a1000/detect.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 25,722,240 | `f3cbfdffb4f569b858a3d153cd15ee5482efeef8b0990ae2671dd4e98ff81b99` |
| `yolo26x-det-part1.ModelGraph.bin` | 1,156 | `36d6d71fe3f2d7cf0e8ae0e21210ee21c9f9f2ce62b3e92d256a956ccecc55ce` |
| `yolo26x-det-part1.ModelGraph.bin.txt` | 20,659 | `21db1a65a002f42cbac2f6b72a62e0f992f7a42a19bc27b12bd9e93c1b801add` |
| `yolo26x-det-part1.meta` | 2,755 | `885a92811c1e18eb842e848233c8f4859b35ffb6e5369424d7db5d94034fa096` |
| `yolo26x-det-part1.sdag.bin` | 374,784 | `1665def08fd693427e147b9a625d58e74acfbd7aaf637ed1b3f19eaef0669ee8` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26x-det
sh tools/benchmark.sh yolo26x-det --chip a1000
```
