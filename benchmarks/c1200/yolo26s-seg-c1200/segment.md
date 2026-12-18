# YOLO26 · `yolo26s-seg-c1200`

Instance segmentation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26s-seg`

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
| Latency (median) | **23.446 ms** (rounds: 23.440, 23.454, 23.446 ms, 20 inferences per round) |
| Equivalent rate | **42.65 FPS** |
| Probe latency | 23.459 ms |
| NPU memory | 121.5 MiB (weights 10.4 MiB, internal 106.3 MiB, I/O 4.8 MiB) |
| Stability | 211 inferences in 5.01 s, 0 failures |
| Model UID | `0xbd7bec66` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 4 tensors | | | |

## Package

Directory `model/c1200/yolo26s-seg-c1200/`, compiled from [`conversion/configs/c1200/yolo26s-seg-c1200/segment.yaml`](../../../conversion/configs/c1200/yolo26s-seg-c1200/segment.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 10,899,776 | `a240b00d3eb0d36540b29395dbe376e508b72669878b067642977a7c71ab760c` |
| `yolo26s-seg.ModelGraph.bin` | 1,876 | `6764ae9fc38076676aeb0dc4fd67f6fa413d92c3ae3ed2ab460b4ffb3daae9b6` |
| `yolo26s-seg.ModelGraph.bin.txt` | 33,551 | `036ed1f0cf38d9341d7161b91c198ce62f3734ed1533f495bb1dcb0d5e74587e` |
| `yolo26s-seg.meta` | 3,289 | `276331f66431521e30787bd7498eed19eee90a09bd4355535f9f5e3e0e31c15d` |
| `yolo26s-seg.sdag.bin` | 165,632 | `2adab201d3ab9a2e6e95c43695fdbea5c351f02e53f5d8c714507bd94b3c2511` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26s-seg
sh tools/benchmark.sh yolo26s-seg --chip c1200
```
