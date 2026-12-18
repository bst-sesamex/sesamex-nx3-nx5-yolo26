# YOLO26 · `yolo26l-sem-c1200`

Semantic segmentation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-sem`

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
| Latency (median) | **46.047 ms** (rounds: 46.062, 46.030, 46.047 ms, 20 inferences per round) |
| Equivalent rate | **21.72 FPS** |
| Probe latency | 46.120 ms |
| NPU memory | 297.8 MiB (weights 16.3 MiB, internal 279.8 MiB, I/O 1.8 MiB) |
| Stability | 108 inferences in 5.00 s, 0 failures |
| Model UID | `0x6e1426b9` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x512x1024 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/yolo26l-sem-c1200/`, compiled from [`conversion/configs/c1200/yolo26l-sem-c1200/semseg.yaml`](../../../conversion/configs/c1200/yolo26l-sem-c1200/semseg.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 17,049,408 | `d292ae3e5ff11ccafeb2f6a60c0011e3e051a3ffe3b3538c39a67cbe6347afe1` |
| `yolo26l-sem.ModelGraph.bin` | 1,956 | `528b6edc78c292f567616bf61f7543c755c61b5063efda905c0a3cacca95fdfb` |
| `yolo26l-sem.ModelGraph.bin.txt` | 35,286 | `95f0894946b2cd55091a6fa338e8f3e507b50cfd7731f54918751f359d3a421f` |
| `yolo26l-sem.meta` | 1,817 | `cc25d1ac30c9d8d93cbcc622737830352c11c105fff93e41823f644933a935a1` |
| `yolo26l-sem.sdag.bin` | 180,736 | `414c74472f95a00d4c66ed76944f7b32fec057cbeb1608182ee886f171bf50a7` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26l-sem
sh tools/benchmark.sh yolo26l-sem --chip c1200
```
