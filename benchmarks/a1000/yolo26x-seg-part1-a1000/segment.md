# YOLO26 · `yolo26x-seg-part1-a1000`

Instance segmentation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-seg`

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
| Latency (median) | **65.593 ms** (rounds: 65.585, 65.593, 65.598 ms, 20 inferences per round) |
| Equivalent rate | **15.25 FPS** |
| Probe latency | 65.577 ms |
| NPU memory | 240.2 MiB (weights 24.5 MiB, internal 208.1 MiB, I/O 7.6 MiB) |
| Stability | 76 inferences in 5.04 s, 0 failures |
| `yolo26x-seg` (each package once) | **134.636 ms / 7.43 FPS** |
| Model UID | `0xd7a997b3` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26x-seg-part1-a1000/`, compiled from [`conversion/configs/a1000/yolo26x-seg-part1-a1000/segment.yaml`](../../../conversion/configs/a1000/yolo26x-seg-part1-a1000/segment.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 25,722,240 | `ebc2da598fd95b84cd57409855e59c13e7cfc201f211d47c35f92dbea0ef62bc` |
| `yolo26x-seg-part1.ModelGraph.bin` | 1,148 | `3a00ccab0a71c0c7f4674ace2bd58769d7f5b03e22833cc84eef7a598bb2aa79` |
| `yolo26x-seg-part1.ModelGraph.bin.txt` | 20,514 | `8bcb43947b87c5794ef2ac176e7bbc52220e2f646a09a1728fb0fe2e0690b4f8` |
| `yolo26x-seg-part1.meta` | 2,757 | `d8427eb96a31f4240bc9a781241adecafb88c2184df8e3d0ca048af6c8564ebf` |
| `yolo26x-seg-part1.sdag.bin` | 373,760 | `1609ea2ed0dc755b545ff8f01c65a095df8f07f9515250c2232e311eb8748797` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26x-seg
sh tools/benchmark.sh yolo26x-seg --chip a1000
```
