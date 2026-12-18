# YOLO26 · `yolo26x-seg-part2-a1000`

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
| Latency (median) | **69.043 ms** (rounds: 69.024, 69.044, 69.043 ms, 20 inferences per round) |
| Equivalent rate | **14.48 FPS** |
| Probe latency | 68.990 ms |
| NPU memory | 250.4 MiB (weights 36.5 MiB, internal 204.1 MiB, I/O 9.8 MiB) |
| Stability | 70 inferences in 5.00 s, 0 failures |
| `yolo26x-seg` (each package once) | **134.636 ms / 7.43 FPS** |
| Model UID | `0xdd7985c9` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `/model.4/cv2/act/Mul_output_0` | 1x768x80x80 | INT8 | DEFAULT | DWH |
| input `/model.6/cv2/act/Mul_output_0` | 1x768x40x40 | INT8 | DEFAULT | DWH |
| input `/model.9/Add_output_0` | 1x768x20x20 | INT8 | DEFAULT | DWH |
| outputs | 4 tensors | | | |

## Package

Directory `model/a1000/yolo26x-seg-part2-a1000/`, compiled from [`conversion/configs/a1000/yolo26x-seg-part2-a1000/segment.yaml`](../../../conversion/configs/a1000/yolo26x-seg-part2-a1000/segment.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 38,306,048 | `7ab9130a21bfa868521998133bf35dc3a1202e9a7488cb1811c4b0da4741f4fa` |
| `yolo26x-seg-part2.ModelGraph.bin` | 1,840 | `fab1d5895d7b0229612db3cb4c17aeea92b79223032f086a4f01492eee90eea0` |
| `yolo26x-seg-part2.ModelGraph.bin.txt` | 32,863 | `f9237c76362a30e347b35eb51a0b20ec58af5cf81ac7f2dbb0f0d801f4a6a8db` |
| `yolo26x-seg-part2.meta` | 4,477 | `c30b409d119aa9e2cda67098856f84bd08c62069ade6574d49b0d1e8964c23ff` |
| `yolo26x-seg-part2.sdag.bin` | 252,672 | `3f58fc2dd1589305737ee7d7a198c7efce6f7b9c53d763f3637b9f19a022a058` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26x-seg
sh tools/benchmark.sh yolo26x-seg --chip a1000
```
