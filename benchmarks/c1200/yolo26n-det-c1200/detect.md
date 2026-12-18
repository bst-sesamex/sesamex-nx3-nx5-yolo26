# YOLO26 · `yolo26n-det-c1200`

Object detection · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26n-det`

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
| Latency (median) | **15.225 ms** (rounds: 15.225, 15.261, 15.207 ms, 20 inferences per round) |
| Equivalent rate | **65.68 FPS** |
| Probe latency | 15.165 ms |
| NPU memory | 73.9 MiB (weights 2.6 MiB, internal 68.7 MiB, I/O 2.7 MiB) |
| Stability | 324 inferences in 5.01 s, 0 failures |
| Model UID | `0xf77af4a9` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 2 tensors | | | |

## Package

Directory `model/c1200/yolo26n-det-c1200/`, compiled from [`conversion/configs/c1200/yolo26n-det-c1200/detect.yaml`](../../../conversion/configs/c1200/yolo26n-det-c1200/detect.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 2,690,624 | `376ec2a2136bf433a4c1a1c6c47cc9fbf46e981ff2f67b71c4a4a1562e28cbbb` |
| `yolo26n-det.ModelGraph.bin` | 1,680 | `b6fc88276e2f3c20c679199f5ef21caa272120c287c075291351a46aef898128` |
| `yolo26n-det.ModelGraph.bin.txt` | 30,153 | `788be1646f13d3f06750554f266beb2a3ed38f92fdbeb9d31fe3226376fe921d` |
| `yolo26n-det.meta` | 2,140 | `79296c2bbe5983473a62ccc7050d0717ced4244896052e67f59dbbe33ad892d7` |
| `yolo26n-det.sdag.bin` | 155,648 | `5cc08a6012e1f98c7fab9b78a83e3375012d4beb55798342cc7dd4da3f98384a` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26n-det
sh tools/benchmark.sh yolo26n-det --chip c1200
```
