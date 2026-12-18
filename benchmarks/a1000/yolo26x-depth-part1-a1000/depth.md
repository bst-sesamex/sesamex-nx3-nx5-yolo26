# YOLO26 · `yolo26x-depth-part1-a1000`

Depth estimation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-depth`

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
| Latency (median) | **65.687 ms** (rounds: 65.692, 65.683, 65.687 ms, 20 inferences per round) |
| Equivalent rate | **15.22 FPS** |
| Probe latency | 65.710 ms |
| NPU memory | 231.8 MiB (weights 24.5 MiB, internal 199.7 MiB, I/O 7.6 MiB) |
| Stability | 76 inferences in 5.04 s, 0 failures |
| `yolo26x-depth` (each package once) | **129.827 ms / 7.70 FPS** |
| Model UID | `0x1131b562` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26x-depth-part1-a1000/`, compiled from [`conversion/configs/a1000/yolo26x-depth-part1-a1000/depth.yaml`](../../../conversion/configs/a1000/yolo26x-depth-part1-a1000/depth.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 25,686,528 | `830871e4f977b308cf0054aae4944d342a29f6d7a271788a4919d311456f9abb` |
| `yolo26x-depth-part1.ModelGraph.bin` | 1,128 | `4437387eb59ba3f84758812d05aaad8a0c42ad3cb0d4c697f8a19228a3e8b33b` |
| `yolo26x-depth-part1.ModelGraph.bin.txt` | 20,193 | `06b047d9316a37e6b3d6f207d3761ba67f24a3bd5e051e5f10f72c9c685eb0e9` |
| `yolo26x-depth-part1.meta` | 2,757 | `4d9c1aee1602f1f060d798ca956cae2d8636b375b6c0d9902e7fc662c35d47c4` |
| `yolo26x-depth-part1.sdag.bin` | 371,456 | `fd539b12b5072c2349e56b12e16d809ff6647913e40f7095a82b4cd58992060f` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26x-depth
sh tools/benchmark.sh yolo26x-depth --chip a1000
```
