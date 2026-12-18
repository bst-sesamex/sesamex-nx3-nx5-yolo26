# YOLO26 · `yolo26s-det-a1000`

Object detection · NX-3 (A1000) · BSTNNX `8.3.1-402c08bd` · model `yolo26s-det`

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
| Latency (median) | **37.508 ms** (rounds: 37.510, 37.508, 37.501 ms, 20 inferences per round) |
| Equivalent rate | **26.66 FPS** |
| Probe latency | 37.535 ms |
| NPU memory | 18.4 MiB (weights 9.5 MiB, internal 6.2 MiB, I/O 2.7 MiB) |
| Stability | 133 inferences in 5.04 s, 0 failures |
| Model UID | `0xefe110e2` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 2 tensors | | | |

## Package

Directory `model/a1000/yolo26s-det-a1000/`, compiled from [`conversion/configs/a1000/yolo26s-det-a1000/detect.yaml`](../../../conversion/configs/a1000/yolo26s-det-a1000/detect.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 9,936,512 | `95bc0e070f9c4d5bd1e331f39105c07865adc4b20f9e26ff41b1b30443e34f5f` |
| `yolo26s-det.ModelGraph.bin` | 1,696 | `f14ca101a8f541a96be4a44e56632ae8903310ebd2f4eaa25f1c849ee3cf0b6e` |
| `yolo26s-det.ModelGraph.bin.txt` | 30,444 | `e57c8cf0a6783dc3747eedd6d0fb7605380f68c242d367538b0d66867f158f40` |
| `yolo26s-det.meta` | 2,141 | `aff3e61d24f3db3562154fe7bc75e540f97f5ca965b331fabaab7a59d3a27dcc` |
| `yolo26s-det.sdag.bin` | 303,872 | `ee31b8a84ed98249ae5ae39687b12611ebaa51ac5f4074664668cd03f746fd2f` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26s-det
sh tools/benchmark.sh yolo26s-det --chip a1000
```
