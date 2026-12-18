# YOLO26 · `yolo26l-det-part2-c1200`

Object detection · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-det`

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
| Latency (median) | **22.561 ms** (rounds: 22.544, 22.561, 22.566 ms, 20 inferences per round) |
| Equivalent rate | **44.32 FPS** |
| Probe latency | 22.534 ms |
| NPU memory | 132.0 MiB (weights 13.5 MiB, internal 112.8 MiB, I/O 5.6 MiB) |
| Stability | 215 inferences in 5.01 s, 0 failures |
| `yolo26l-det` (each package once) | **46.019 ms / 21.73 FPS** |
| Model UID | `0x71593945` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `/model.4/cv2/act/Mul_output_0` | 1x512x80x80 | INT8 | DEFAULT | DWH |
| input `/model.6/cv2/act/Mul_output_0` | 1x512x40x40 | INT8 | DEFAULT | DWH |
| input `/model.9/Add_output_0` | 1x512x20x20 | INT8 | DEFAULT | DWH |
| outputs | 2 tensors | | | |

## Package

Directory `model/c1200/yolo26l-det-part2-c1200/`, compiled from [`conversion/configs/c1200/yolo26l-det-part2-c1200/detect.yaml`](../../../conversion/configs/c1200/yolo26l-det-part2-c1200/detect.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 14,194,688 | `bdba431920893866238c7b69c6407f79721d662f4edcdc95c0825ac0b81d4a93` |
| `yolo26l-det-part2.ModelGraph.bin` | 1,588 | `7023dc20432f82b1f8d86b6549bd7b85637285935036d2aa6bb8a2ef649e3cad` |
| `yolo26l-det-part2.ModelGraph.bin.txt` | 28,451 | `9ca34819c0dd0139e84d47bff358eda7d64c4079e563c887586803d448b92f47` |
| `yolo26l-det-part2.meta` | 3,325 | `a67f7c1b9fd6216ebec37626705bcc9a751d83a55f6bba7f6d54df8f5a4708a3` |
| `yolo26l-det-part2.sdag.bin` | 143,872 | `c53b0271ef6164daa9dd8cd09bf4af2af9b34fe6f629b3cad5525372afe6e9a0` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26l-det
sh tools/benchmark.sh yolo26l-det --chip c1200
```
