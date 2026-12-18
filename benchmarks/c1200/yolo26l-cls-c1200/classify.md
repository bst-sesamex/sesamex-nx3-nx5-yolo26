# YOLO26 · `yolo26l-cls-c1200`

Image classification · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-cls`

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
| Latency (median) | **6.396 ms** (rounds: 6.396, 6.396, 6.385 ms, 50 inferences per round) |
| Equivalent rate | **156.34 FPS** |
| Probe latency | 6.398 ms |
| NPU memory | 34.5 MiB (weights 15.0 MiB, internal 19.3 MiB, I/O 0.1 MiB) |
| Stability | 779 inferences in 5.00 s, 0 failures |
| Model UID | `0x714ecef9` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x224x224 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/yolo26l-cls-c1200/`, compiled from [`conversion/configs/c1200/yolo26l-cls-c1200/classify.yaml`](../../../conversion/configs/c1200/yolo26l-cls-c1200/classify.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 15,721,856 | `12991cb9de54dd991bd6462a91926f22fe57199910f0cb62957164071752f563` |
| `yolo26l-cls.ModelGraph.bin` | 1,368 | `6e88425a84812a82d5e239f65d5cffa2320f61d5796aeda6b35edd13d4aa7f6a` |
| `yolo26l-cls.ModelGraph.bin.txt` | 24,482 | `99d9cfba866e64a61ec30139a9df569f60cc9c388296eb67a84e3667e706696b` |
| `yolo26l-cls.meta` | 1,566 | `9ac3fba93759a995bdf5ef9a63ad0db81147536169ba967e6de6c06c674465bf` |
| `yolo26l-cls.sdag.bin` | 126,464 | `d20cdcece046c7f8edb76aa4a53f4ea9a903681f261a84897533387a57fe38aa` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26l-cls
sh tools/benchmark.sh yolo26l-cls --chip c1200
```
