# YOLO26 · `yolo26l-depth-part2-c1200`

Depth estimation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-depth`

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
| Latency (median) | **34.641 ms** (rounds: 34.641, 34.648, 34.623 ms, 20 inferences per round) |
| Equivalent rate | **28.87 FPS** |
| Probe latency | 34.666 ms |
| NPU memory | 141.2 MiB (weights 14.8 MiB, internal 109.8 MiB, I/O 16.6 MiB) |
| Stability | 141 inferences in 5.03 s, 0 failures |
| `yolo26l-depth` (each package once) | **57.746 ms / 17.32 FPS** |
| Model UID | `0xeb3e60ae` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `/model.4/cv2/act/Mul_output_0` | 1x512x80x80 | INT8 | DEFAULT | DWH |
| input `/model.6/cv2/act/Mul_output_0` | 1x512x40x40 | INT8 | DEFAULT | DWH |
| input `/model.9/Add_output_0` | 1x512x20x20 | INT8 | DEFAULT | DWH |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/yolo26l-depth-part2-c1200/`, compiled from [`conversion/configs/c1200/yolo26l-depth-part2-c1200/depth.yaml`](../../../conversion/configs/c1200/yolo26l-depth-part2-c1200/depth.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 15,538,816 | `1a08cb33a9cd747378a960d4b9486ad494735a3747f980950821b6a432fc05ef` |
| `yolo26l-depth-part2.ModelGraph.bin` | 1,468 | `0fc1e9e992ec3537f02261e6e65a987290f1a17a153e6661d58913f6dc1ca349` |
| `yolo26l-depth-part2.ModelGraph.bin.txt` | 26,246 | `ff636a8421a520680776f3b0ae53aa6efe058c73e2276fff2e100d80e152b108` |
| `yolo26l-depth-part2.meta` | 2,754 | `5ce953cc171bbb89388d76e662c53c9d514f562d8543e27d4b56a076dda1a7e7` |
| `yolo26l-depth-part2.sdag.bin` | 134,144 | `3c16ef08f77c433f4361cf42a3575791f3be3531330ca344743a414b1c9c084a` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26l-depth
sh tools/benchmark.sh yolo26l-depth --chip c1200
```
