# YOLO26 · `yolo26x-det-part2-c1200`

Object detection · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-det`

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
| Latency (median) | **33.171 ms** (rounds: 33.178, 33.170, 33.171 ms, 20 inferences per round) |
| Equivalent rate | **30.15 FPS** |
| Probe latency | 33.198 ms |
| NPU memory | 214.9 MiB (weights 29.7 MiB, internal 177.5 MiB, I/O 7.7 MiB) |
| Stability | 147 inferences in 5.03 s, 0 failures |
| `yolo26x-det` (each package once) | **70.586 ms / 14.17 FPS** |
| Model UID | `0x923251bb` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `/model.4/cv2/act/Mul_output_0` | 1x768x80x80 | INT8 | DEFAULT | DWH |
| input `/model.6/cv2/act/Mul_output_0` | 1x768x40x40 | INT8 | DEFAULT | DWH |
| input `/model.9/Add_output_0` | 1x768x20x20 | INT8 | DEFAULT | DWH |
| outputs | 2 tensors | | | |

## Package

Directory `model/c1200/yolo26x-det-part2-c1200/`, compiled from [`conversion/configs/c1200/yolo26x-det-part2-c1200/detect.yaml`](../../../conversion/configs/c1200/yolo26x-det-part2-c1200/detect.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 31,191,808 | `89da03ca9e64b6ab9344803b659c3dbcea1591cc72823e3f45743a7f605c17bc` |
| `yolo26x-det-part2.ModelGraph.bin` | 1,588 | `7023dc20432f82b1f8d86b6549bd7b85637285935036d2aa6bb8a2ef649e3cad` |
| `yolo26x-det-part2.ModelGraph.bin.txt` | 28,451 | `9ca34819c0dd0139e84d47bff358eda7d64c4079e563c887586803d448b92f47` |
| `yolo26x-det-part2.meta` | 3,326 | `992a73078ee54ee157f0320a2dfa6623c25090cd516be3286760a8f179fd826c` |
| `yolo26x-det-part2.sdag.bin` | 151,552 | `dbc280dbc71cf6c54297e4ff199f84cd42d71ed2e7ecda83448e22d94047c85c` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26x-det
sh tools/benchmark.sh yolo26x-det --chip c1200
```
