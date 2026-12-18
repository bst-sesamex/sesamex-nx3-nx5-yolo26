# YOLO26 · `yolo26m-det-a1000`

Object detection · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26m-det`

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
| Latency (median) | **59.269 ms** (rounds: 59.442, 59.266, 59.269 ms, 20 inferences per round) |
| Equivalent rate | **16.87 FPS** |
| Probe latency | 59.288 ms |
| NPU memory | 215.3 MiB (weights 20.2 MiB, internal 192.4 MiB, I/O 2.7 MiB) |
| Stability | 84 inferences in 5.01 s, 0 failures |
| Model UID | `0x997e32f5` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 2 tensors | | | |

## Package

Directory `model/a1000/yolo26m-det-a1000/`, compiled from [`conversion/configs/a1000/yolo26m-det-a1000/detect.yaml`](../../../conversion/configs/a1000/yolo26m-det-a1000/detect.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 21,183,744 | `a6549fc370c75bdbec96b6458a6e4dcdf20b6d345691734a51b64dd3b794d0d5` |
| `yolo26m-det.ModelGraph.bin` | 1,840 | `e7c32077353f9210619d7cde6bae322c2b5e62605b1efa3c81a5599485be5227` |
| `yolo26m-det.ModelGraph.bin.txt` | 33,110 | `ae50bb71e7550533a16e000eca08593377233a1bb8fa9eb9272ef634ace47946` |
| `yolo26m-det.meta` | 2,146 | `2498d226b24b8f5cd73c2980b50ab9e7f6e0687eb500bfee021bdb1d7029c967` |
| `yolo26m-det.sdag.bin` | 414,976 | `48c53ed3910b9c3a12650b92240be9fbe0361d88d3d66e4924ef170256bc54f1` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26m-det
sh tools/benchmark.sh yolo26m-det --chip a1000
```
