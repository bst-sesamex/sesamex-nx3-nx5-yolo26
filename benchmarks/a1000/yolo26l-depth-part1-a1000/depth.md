# YOLO26 · `yolo26l-depth-part1-a1000`

Depth estimation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-depth`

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
| Latency (median) | **47.633 ms** (rounds: 47.734, 47.631, 47.633 ms, 20 inferences per round) |
| Equivalent rate | **20.99 FPS** |
| Probe latency | 48.033 ms |
| NPU memory | 149.5 MiB (weights 10.9 MiB, internal 133.1 MiB, I/O 5.5 MiB) |
| Stability | 104 inferences in 5.01 s, 0 failures |
| `yolo26l-depth` (each package once) | **98.022 ms / 10.20 FPS** |
| Model UID | `0x9140e474` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26l-depth-part1-a1000/`, compiled from [`conversion/configs/a1000/yolo26l-depth-part1-a1000/depth.yaml`](../../../conversion/configs/a1000/yolo26l-depth-part1-a1000/depth.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 11,447,296 | `e7ac37da62c81889aa91a694e9c7d39c97021846bf85300204d122a6d09073ab` |
| `yolo26l-depth-part1.ModelGraph.bin` | 1,128 | `4437387eb59ba3f84758812d05aaad8a0c42ad3cb0d4c697f8a19228a3e8b33b` |
| `yolo26l-depth-part1.ModelGraph.bin.txt` | 20,193 | `06b047d9316a37e6b3d6f207d3761ba67f24a3bd5e051e5f10f72c9c685eb0e9` |
| `yolo26l-depth-part1.meta` | 2,758 | `24b1e862a2470e48986110f57a1c89709e6a6033eae132a78767feb43d3278d0` |
| `yolo26l-depth-part1.sdag.bin` | 370,432 | `ead73dc52c3d53a6607028b354b2c2ca63f8c5de53725e31fd630892d001f4e0` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26l-depth
sh tools/benchmark.sh yolo26l-depth --chip a1000
```
