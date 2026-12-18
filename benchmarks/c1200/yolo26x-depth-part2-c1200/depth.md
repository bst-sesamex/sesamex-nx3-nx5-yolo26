# YOLO26 · `yolo26x-depth-part2-c1200`

Depth estimation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-depth`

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
| Latency (median) | **44.150 ms** (rounds: 44.158, 44.150, 44.141 ms, 20 inferences per round) |
| Equivalent rate | **22.65 FPS** |
| Probe latency | 44.084 ms |
| NPU memory | 210.0 MiB (weights 29.3 MiB, internal 162.0 MiB, I/O 18.7 MiB) |
| Stability | 110 inferences in 5.00 s, 0 failures |
| `yolo26x-depth` (each package once) | **81.088 ms / 12.33 FPS** |
| Model UID | `0x9a21b5e3` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `/model.4/cv2/act/Mul_output_0` | 1x768x80x80 | INT8 | DEFAULT | DWH |
| input `/model.6/cv2/act/Mul_output_0` | 1x768x40x40 | INT8 | DEFAULT | DWH |
| input `/model.9/Add_output_0` | 1x768x20x20 | INT8 | DEFAULT | DWH |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/yolo26x-depth-part2-c1200/`, compiled from [`conversion/configs/c1200/yolo26x-depth-part2-c1200/depth.yaml`](../../../conversion/configs/c1200/yolo26x-depth-part2-c1200/depth.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 30,773,376 | `8ced34e2636f94d520c3925395124fd3096f032920db79753fee39b283511093` |
| `yolo26x-depth-part2.ModelGraph.bin` | 1,468 | `0fc1e9e992ec3537f02261e6e65a987290f1a17a153e6661d58913f6dc1ca349` |
| `yolo26x-depth-part2.ModelGraph.bin.txt` | 26,246 | `ff636a8421a520680776f3b0ae53aa6efe058c73e2276fff2e100d80e152b108` |
| `yolo26x-depth-part2.meta` | 2,753 | `9e3c1ca793d5ef400bde9c548623673d1274d60df30c65c46ab5799c4abe2212` |
| `yolo26x-depth-part2.sdag.bin` | 141,824 | `70372670f8d14cf2d5f6ad2a30356eeaaacd28ad5848d4b7a262bd25c946a7fe` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26x-depth
sh tools/benchmark.sh yolo26x-depth --chip c1200
```
