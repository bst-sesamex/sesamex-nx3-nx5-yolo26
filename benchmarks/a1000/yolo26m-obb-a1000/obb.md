# YOLO26 · `yolo26m-obb-a1000`

Oriented object detection · NX-3000-D008-M · BSTNNX `8.3.1-de1720ad` · model `yolo26m-obb`

## Test environment

| Item | Value |
|---|---|
| Board | NX-3000-D008-M |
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
| Latency (median) | **152.350 ms** (rounds: 152.350, 152.425, 152.181 ms, 8 inferences per round) |
| Equivalent rate | **6.56 FPS** |
| Probe latency | 152.124 ms |
| NPU memory | 538.0 MiB (weights 20.9 MiB, internal 512.1 MiB, I/O 5.0 MiB) |
| Stability | 33 inferences in 5.06 s, 0 failures |
| Timing run | Repeat benchmark on NX-3000-D008-M |
| Model UID | `0x9f97970a` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x1024x1024 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26m-obb-a1000/`, compiled from [`conversion/configs/a1000/yolo26m-obb-a1000/obb.yaml`](../../../conversion/configs/a1000/yolo26m-obb-a1000/obb.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 21,921,920 | `b829c35371a4923d2a32efd0f3a349884e2c51f5dc389f3e21a6e92504a03836` |
| `yolo26m-obb.ModelGraph.bin` | 1,964 | `311ef4fea57dac1c65122ddb0ff3dc3a7a26f8e1c322b14a367a4f8e0fad73b9` |
| `yolo26m-obb.ModelGraph.bin.txt` | 35,197 | `152536e5808ec08204e199a6da4dc1a673ee533fc08d5c1a012deb350d5d607e` |
| `yolo26m-obb.meta` | 2,723 | `54e0835e2b3328ebbee23b6df5dcc54c466ee137d38874aa4934661466f9567d` |
| `yolo26m-obb.sdag.bin` | 724,224 | `7710402459e477288bff82fffb4d364a9ae9b85c465abb071b13e8518061fd32` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26m-obb
sh tools/benchmark.sh yolo26m-obb --chip a1000
```
