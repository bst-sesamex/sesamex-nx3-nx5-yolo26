# YOLO26 · `yolo26x-cls-c1200`

Image classification · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-cls`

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
| Latency (median) | **9.739 ms** (rounds: 9.741, 9.722, 9.739 ms, 50 inferences per round) |
| Equivalent rate | **102.68 FPS** |
| Probe latency | 9.725 ms |
| NPU memory | 62.8 MiB (weights 29.9 MiB, internal 32.7 MiB, I/O 0.1 MiB) |
| Stability | 511 inferences in 5.00 s, 0 failures |
| Model UID | `0x34c3fa68` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x224x224 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/yolo26x-cls-c1200/`, compiled from [`conversion/configs/c1200/yolo26x-cls-c1200/classify.yaml`](../../../conversion/configs/c1200/yolo26x-cls-c1200/classify.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 31,336,192 | `327253fc3fa0a37422604380cd18dbd2bd4ed476a3ad2b0119614bba45c186a3` |
| `yolo26x-cls.ModelGraph.bin` | 1,368 | `6e88425a84812a82d5e239f65d5cffa2320f61d5796aeda6b35edd13d4aa7f6a` |
| `yolo26x-cls.ModelGraph.bin.txt` | 24,482 | `99d9cfba866e64a61ec30139a9df569f60cc9c388296eb67a84e3667e706696b` |
| `yolo26x-cls.meta` | 1,565 | `801eed0acd0927c128bdb0f6fa8bd12ef666d6c4b49728125cbfceb9082e8c87` |
| `yolo26x-cls.sdag.bin` | 131,840 | `f64e6c80a3437d441801e14a0046ee8830c259d2eec9f4ec7ee1526818438ba5` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26x-cls
sh tools/benchmark.sh yolo26x-cls --chip c1200
```
