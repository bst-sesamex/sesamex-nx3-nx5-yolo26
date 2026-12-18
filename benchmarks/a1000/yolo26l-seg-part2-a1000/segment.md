# YOLO26 · `yolo26l-seg-part2-a1000`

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
| Latency (median) | **44.070 ms** (rounds: 44.056, 44.072, 44.070 ms, 20 inferences per round) |
| Equivalent rate | **22.69 FPS** |
| Probe latency | 43.997 ms |
| NPU memory | 159.7 MiB (weights 16.6 MiB, internal 135.4 MiB, I/O 7.7 MiB) |
| Stability | 110 inferences in 5.02 s, 0 failures |
| `yolo26l-seg` (each package once) | **92.307 ms / 10.83 FPS** |
| Model UID | `0x0a94e085` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `/model.4/cv2/act/Mul_output_0` | 1x512x80x80 | INT8 | DEFAULT | DWH |
| input `/model.6/cv2/act/Mul_output_0` | 1x512x40x40 | INT8 | DEFAULT | DWH |
| input `/model.9/Add_output_0` | 1x512x20x20 | INT8 | DEFAULT | DWH |
| outputs | 4 tensors | | | |

## Package

Directory `model/a1000/yolo26l-seg-part2-a1000/`, compiled from [`conversion/configs/a1000/yolo26l-seg-part2-a1000/segment.yaml`](../../../conversion/configs/a1000/yolo26l-seg-part2-a1000/segment.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 17,367,040 | `d2e2820c0c79f05f6d5e73e4cb30d450b61b392894b89e4af1d2a9a1053e80f6` |
| `yolo26l-seg-part2.ModelGraph.bin` | 1,840 | `fab1d5895d7b0229612db3cb4c17aeea92b79223032f086a4f01492eee90eea0` |
| `yolo26l-seg-part2.ModelGraph.bin.txt` | 32,863 | `f9237c76362a30e347b35eb51a0b20ec58af5cf81ac7f2dbb0f0d801f4a6a8db` |
| `yolo26l-seg-part2.meta` | 4,477 | `1c63fa5a8cb47b44f6661e7033811b9805b63146601173e8ab9eef36c2774fdb` |
| `yolo26l-seg-part2.sdag.bin` | 244,736 | `32bdbbce87d92c376052ced708d0bb05784aace7cd372d98c2044c881acb9b9a` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26l-seg
sh tools/benchmark.sh yolo26l-seg --chip a1000
```
