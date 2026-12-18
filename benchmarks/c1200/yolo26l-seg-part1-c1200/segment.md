# YOLO26 · `yolo26l-seg-part1-c1200`

Instance segmentation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-seg`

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
| Latency (median) | **23.373 ms** (rounds: 23.373, 23.345, 23.377 ms, 20 inferences per round) |
| Equivalent rate | **42.78 FPS** |
| Probe latency | 23.300 ms |
| NPU memory | 155.1 MiB (weights 10.9 MiB, internal 138.7 MiB, I/O 5.5 MiB) |
| Stability | 212 inferences in 5.02 s, 0 failures |
| `yolo26l-seg` (each package once) | **51.419 ms / 19.45 FPS** |
| Model UID | `0x3d7845fc` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/c1200/yolo26l-seg-part1-c1200/`, compiled from [`conversion/configs/c1200/yolo26l-seg-part1-c1200/segment.yaml`](../../../conversion/configs/c1200/yolo26l-seg-part1-c1200/segment.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 11,470,848 | `8a38a87d5a84fe3fd4183745a0751b0cc11ccedce0ff5da541833f6666639cde` |
| `yolo26l-seg-part1.ModelGraph.bin` | 1,148 | `3a00ccab0a71c0c7f4674ace2bd58769d7f5b03e22833cc84eef7a598bb2aa79` |
| `yolo26l-seg-part1.ModelGraph.bin.txt` | 20,514 | `8bcb43947b87c5794ef2ac176e7bbc52220e2f646a09a1728fb0fe2e0690b4f8` |
| `yolo26l-seg-part1.meta` | 2,754 | `6fdbfdd691f7ab2390311f6d0980e2455524359849cad4cbde03de0158e69efd` |
| `yolo26l-seg-part1.sdag.bin` | 105,472 | `e83c6bf0d913416e8c364b877a6c5fa9b061667eace45c2c20e1b40d80fb6d68` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26l-seg
sh tools/benchmark.sh yolo26l-seg --chip c1200
```
