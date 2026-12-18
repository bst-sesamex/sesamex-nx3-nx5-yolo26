# YOLO26 · `yolo26n-det-a1000`

Object detection · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26n-det`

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
| Latency (median) | **31.386 ms** (rounds: 31.387, 31.383, 31.386 ms, 20 inferences per round) |
| Equivalent rate | **31.86 FPS** |
| Probe latency | 31.390 ms |
| NPU memory | 58.3 MiB (weights 2.6 MiB, internal 53.0 MiB, I/O 2.7 MiB) |
| Stability | 158 inferences in 5.02 s, 0 failures |
| Model UID | `0x0f08ffc4` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 2 tensors | | | |

## Package

Directory `model/a1000/yolo26n-det-a1000/`, compiled from [`conversion/configs/a1000/yolo26n-det-a1000/detect.yaml`](../../../conversion/configs/a1000/yolo26n-det-a1000/detect.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 2,690,624 | `17481da954887905ba9c390431fa334942a3593613ca13ece645cdb98d16d6e8` |
| `yolo26n-det.ModelGraph.bin` | 1,696 | `f14ca101a8f541a96be4a44e56632ae8903310ebd2f4eaa25f1c849ee3cf0b6e` |
| `yolo26n-det.ModelGraph.bin.txt` | 30,444 | `e57c8cf0a6783dc3747eedd6d0fb7605380f68c242d367538b0d66867f158f40` |
| `yolo26n-det.meta` | 2,142 | `6a7aec470be8e686e916ba7bd4dd685d79f1f662c1f295d4c384934d6c333d84` |
| `yolo26n-det.sdag.bin` | 304,640 | `383219140617d98ee89ee1a0a0a68079af14281cc18d80ed599ca06e31d94352` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26n-det
sh tools/benchmark.sh yolo26n-det --chip a1000
```
