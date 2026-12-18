# YOLO26 · `yolo26m-cls-a1000`

Image classification · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26m-cls`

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
| Latency (median) | **7.449 ms** (rounds: 7.454, 7.446, 7.449 ms, 50 inferences per round) |
| Equivalent rate | **134.24 FPS** |
| Probe latency | 7.434 ms |
| NPU memory | 27.0 MiB (weights 12.5 MiB, internal 14.4 MiB, I/O 0.1 MiB) |
| Stability | 668 inferences in 5.01 s, 0 failures |
| Model UID | `0xcfbfa6ab` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x224x224 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/yolo26m-cls-a1000/`, compiled from [`conversion/configs/a1000/yolo26m-cls-a1000/classify.yaml`](../../../conversion/configs/a1000/yolo26m-cls-a1000/classify.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 13,127,808 | `a02fbeb92d6cc4cfd01a5e0811e805e9afa30133a40a69a82d804d9369933eb4` |
| `yolo26m-cls.ModelGraph.bin` | 852 | `29c55ea644a401cb7f581d2c972367f5433ff73c622de6c886b90ddb431ffbba` |
| `yolo26m-cls.ModelGraph.bin.txt` | 14,986 | `0222ff2db05a05208305d6cc03b6dc33b4f529fe70efbdbf4257040d9be7937d` |
| `yolo26m-cls.meta` | 1,568 | `4c04f79545f6ec278161036b14afcdda8a444bfac6ff92c51e548a69b785bc21` |
| `yolo26m-cls.sdag.bin` | 100,096 | `db1d15946e6316b617a285e2772dc8ea4372ccf53bb60cdf699b1a7b79b8c707` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26m-cls
sh tools/benchmark.sh yolo26m-cls --chip a1000
```
