# YOLO26 · `yolo26x-seg-part1-c1200`

Instance segmentation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-seg`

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
| Latency (median) | **37.317 ms** (rounds: 37.293, 37.323, 37.317 ms, 20 inferences per round) |
| Equivalent rate | **26.80 FPS** |
| Probe latency | 37.237 ms |
| NPU memory | 274.6 MiB (weights 24.5 MiB, internal 242.4 MiB, I/O 7.6 MiB) |
| Stability | 133 inferences in 5.01 s, 0 failures |
| `yolo26x-seg` (each package once) | **80.471 ms / 12.43 FPS** |
| Model UID | `0x673c3a75` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/c1200/yolo26x-seg-part1-c1200/`, compiled from [`conversion/configs/c1200/yolo26x-seg-part1-c1200/segment.yaml`](../../../conversion/configs/c1200/yolo26x-seg-part1-c1200/segment.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 25,722,240 | `0e7c36070a0a12fcbd68e6572a6804ef560b1c7102dc3f5eef1c463e9a63a454` |
| `yolo26x-seg-part1.ModelGraph.bin` | 1,148 | `3a00ccab0a71c0c7f4674ace2bd58769d7f5b03e22833cc84eef7a598bb2aa79` |
| `yolo26x-seg-part1.ModelGraph.bin.txt` | 20,514 | `8bcb43947b87c5794ef2ac176e7bbc52220e2f646a09a1728fb0fe2e0690b4f8` |
| `yolo26x-seg-part1.meta` | 2,754 | `77274fc095729b004ba7adba4aa58c3a0b863449f28562eae2e685c7b403b7d8` |
| `yolo26x-seg-part1.sdag.bin` | 106,496 | `51917888559a5b602a7c61f7c38a14158eaa984e85db4d7446c75d779facc267` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26x-seg
sh tools/benchmark.sh yolo26x-seg --chip c1200
```
