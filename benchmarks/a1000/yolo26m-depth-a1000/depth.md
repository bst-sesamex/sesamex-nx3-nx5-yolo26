# YOLO26 · `yolo26m-depth-a1000`

Depth estimation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26m-depth`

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
| Latency (median) | **74.000 ms** (rounds: 74.000, 74.138, 74.000 ms, 20 inferences per round) |
| Equivalent rate | **13.51 FPS** |
| Probe latency | 74.007 ms |
| NPU memory | 217.2 MiB (weights 21.4 MiB, internal 182.2 MiB, I/O 13.7 MiB) |
| Stability | 67 inferences in 5.02 s, 0 failures |
| Model UID | `0x15569227` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/yolo26m-depth-a1000/`, compiled from [`conversion/configs/a1000/yolo26m-depth-a1000/depth.yaml`](../../../conversion/configs/a1000/yolo26m-depth-a1000/depth.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 22,438,784 | `a3e8e50a36a700dec592a02238e9807faf15e0fbb5bfdd616d052f5d2fc77949` |
| `yolo26m-depth.ModelGraph.bin` | 1,720 | `a3e7fc92f6c22811ea289729152f82a8923beadf2bef572e4da3f8f2cc1be8b3` |
| `yolo26m-depth.ModelGraph.bin.txt` | 30,905 | `0e358d6b230c32875955732857d770d7517cefd266e3f88bc7f11fce87de1151` |
| `yolo26m-depth.meta` | 1,576 | `00529758a3722d03148ec3f4c5aac701ea1e191a3b5e6cc94c37fad00e7260c8` |
| `yolo26m-depth.sdag.bin` | 369,152 | `701ca479711aa2fad64fd75715116231b87e2efd87a898200b0dfb9f27d9024b` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26m-depth
sh tools/benchmark.sh yolo26m-depth --chip a1000
```
