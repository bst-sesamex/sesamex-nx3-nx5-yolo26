# YOLO26 · `yolo26l-seg-part1-a1000`

Instance segmentation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-seg`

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
| Latency (median) | **48.237 ms** (rounds: 48.237, 48.236, 48.380 ms, 20 inferences per round) |
| Equivalent rate | **20.73 FPS** |
| Probe latency | 48.291 ms |
| NPU memory | 155.1 MiB (weights 10.9 MiB, internal 138.7 MiB, I/O 5.5 MiB) |
| Stability | 103 inferences in 5.02 s, 0 failures |
| `yolo26l-seg` (each package once) | **92.307 ms / 10.83 FPS** |
| Model UID | `0x53294d3a` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26l-seg-part1-a1000/`, compiled from [`conversion/configs/a1000/yolo26l-seg-part1-a1000/segment.yaml`](../../../conversion/configs/a1000/yolo26l-seg-part1-a1000/segment.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 11,470,848 | `2d4edeeab913dae8537bdc97b2fdd92a195043327ec99430b6715659ff4f8604` |
| `yolo26l-seg-part1.ModelGraph.bin` | 1,148 | `3a00ccab0a71c0c7f4674ace2bd58769d7f5b03e22833cc84eef7a598bb2aa79` |
| `yolo26l-seg-part1.ModelGraph.bin.txt` | 20,514 | `8bcb43947b87c5794ef2ac176e7bbc52220e2f646a09a1728fb0fe2e0690b4f8` |
| `yolo26l-seg-part1.meta` | 2,757 | `6d107665110b504f0a81b468ecfd6f48165db5aab61a0c83201c12cb9186087e` |
| `yolo26l-seg-part1.sdag.bin` | 372,736 | `c1333ef33ba4d0683c840af998144c3fbd12e5dc6a344e1c2ab6ea1c478d1b48` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26l-seg
sh tools/benchmark.sh yolo26l-seg --chip a1000
```
