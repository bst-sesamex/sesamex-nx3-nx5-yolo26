# YOLO26 · `yolo26x-obb-part1-c1200`

Oriented object detection · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-obb`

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
| Latency (median) | **116.311 ms** (rounds: 116.311, 115.986, 116.332 ms, 8 inferences per round) |
| Equivalent rate | **8.60 FPS** |
| Probe latency | 116.722 ms |
| NPU memory | 123.4 MiB (weights 27.9 MiB, internal 76.0 MiB, I/O 19.5 MiB) |
| Stability | 43 inferences in 5.04 s, 0 failures |
| `yolo26x-obb` (each package once) | **183.599 ms / 5.45 FPS** |
| Model UID | `0xa1b909d3` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x1024x1024 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/c1200/yolo26x-obb-part1-c1200/`, compiled from [`conversion/configs/c1200/yolo26x-obb-part1-c1200/obb.yaml`](../../../conversion/configs/c1200/yolo26x-obb-part1-c1200/obb.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 29,264,384 | `45cb1005488a6e44b0b611498e8e5fbe4928d04922317b2f4073114bc5816bc5` |
| `yolo26x-obb-part1.ModelGraph.bin` | 1,420 | `820e3b89bc7c29f470f049d792f80282e9a07b8008f76bf44b82c5a2df8a17af` |
| `yolo26x-obb-part1.ModelGraph.bin.txt` | 25,411 | `67fd781a897a6e595999696f95486e62923f9ba2afcbf1cab1899bce6c327e68` |
| `yolo26x-obb-part1.meta` | 2,692 | `8a3dd813cd12311bd235a2c82f8d8203f25871e6c472bb7a8ad2b0d05d61ceca` |
| `yolo26x-obb-part1.sdag.bin` | 142,080 | `c6608d9ce206a4e4221f8e6eb470a235ef06747bf25e3dd2231baf43a607d0c5` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26x-obb
sh tools/benchmark.sh yolo26x-obb --chip c1200
```
