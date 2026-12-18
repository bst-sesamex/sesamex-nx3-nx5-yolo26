# YOLO26 · `yolo26l-cls-a1000`

Image classification · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-cls`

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
| Latency (median) | **10.946 ms** (rounds: 10.946, 10.944, 10.956 ms, 50 inferences per round) |
| Equivalent rate | **91.35 FPS** |
| Probe latency | 10.986 ms |
| NPU memory | 34.7 MiB (weights 15.0 MiB, internal 19.5 MiB, I/O 0.1 MiB) |
| Stability | 455 inferences in 5.00 s, 0 failures |
| Model UID | `0x2f200812` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x224x224 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/yolo26l-cls-a1000/`, compiled from [`conversion/configs/a1000/yolo26l-cls-a1000/classify.yaml`](../../../conversion/configs/a1000/yolo26l-cls-a1000/classify.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 15,753,408 | `76e8c9bebd994a0b571f2adfaf1b8277dc72912bb2cf72f3253a35d7ea19c994` |
| `yolo26l-cls.ModelGraph.bin` | 1,400 | `7c9ce7f9829a2c82d8c6c653f248d2362a6190523a87d3b14cb8916edc4a74a9` |
| `yolo26l-cls.ModelGraph.bin.txt` | 25,062 | `fa4dc9c41f855692e4f546cc48e0422bdbf5ad00dbf6ed093d16dc142e2de9f5` |
| `yolo26l-cls.meta` | 1,567 | `04065a14b424e292828a446d6964e98600abaf60b67f9a173fe2b603c1c629c9` |
| `yolo26l-cls.sdag.bin` | 166,912 | `c51337763b936952dde558d750e299e45ae292910d64d1cf7a0b28b3738cb3a5` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26l-cls
sh tools/benchmark.sh yolo26l-cls --chip a1000
```
