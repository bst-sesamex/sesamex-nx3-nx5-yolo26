# YOLO26 · `yolo26m-obb-c1200`

Oriented object detection · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26m-obb`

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
| Latency (median) | **82.205 ms** (rounds: 82.228, 82.205, 82.114 ms, 8 inferences per round) |
| Equivalent rate | **12.16 FPS** |
| Probe latency | 82.182 ms |
| NPU memory | 555.9 MiB (weights 20.9 MiB, internal 530.0 MiB, I/O 5.0 MiB) |
| Stability | 61 inferences in 5.04 s, 0 failures |
| Model UID | `0xf14ec58a` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x1024x1024 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/c1200/yolo26m-obb-c1200/`, compiled from [`conversion/configs/c1200/yolo26m-obb-c1200/obb.yaml`](../../../conversion/configs/c1200/yolo26m-obb-c1200/obb.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 21,921,920 | `84e3be441a03181ace26e17fff748e9940b850fa09143d032dbe3c68e662c2c0` |
| `yolo26m-obb.ModelGraph.bin` | 1,964 | `311ef4fea57dac1c65122ddb0ff3dc3a7a26f8e1c322b14a367a4f8e0fad73b9` |
| `yolo26m-obb.ModelGraph.bin.txt` | 35,197 | `152536e5808ec08204e199a6da4dc1a673ee533fc08d5c1a012deb350d5d607e` |
| `yolo26m-obb.meta` | 2,719 | `b20f4a5d76e702ca289063756bb8717a92725b824dd9cab6c9f250c764941021` |
| `yolo26m-obb.sdag.bin` | 181,504 | `eb8e41fe4b233eac2f9b5329c643809e1ef2d7e6a31db3fc5e187bc079c8a4ca` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26m-obb
sh tools/benchmark.sh yolo26m-obb --chip c1200
```
