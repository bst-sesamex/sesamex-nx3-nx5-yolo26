# YOLO26 · `yolo26l-obb-part1-c1200`

Oriented object detection · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-obb`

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
| Latency (median) | **71.347 ms** (rounds: 71.251, 71.378, 71.347 ms, 20 inferences per round) |
| Equivalent rate | **14.02 FPS** |
| Probe latency | 71.397 ms |
| NPU memory | 426.0 MiB (weights 12.5 MiB, internal 399.5 MiB, I/O 14.0 MiB) |
| Stability | 70 inferences in 5.05 s, 0 failures |
| `yolo26l-obb` (each package once) | **113.719 ms / 8.79 FPS** |
| Model UID | `0xf230cc7d` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x1024x1024 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/c1200/yolo26l-obb-part1-c1200/`, compiled from [`conversion/configs/c1200/yolo26l-obb-part1-c1200/obb.yaml`](../../../conversion/configs/c1200/yolo26l-obb-part1-c1200/obb.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 13,155,456 | `08941513f4788870ab0593e4353dd3fef2af792c5c9db4e1f24d70561e1b7a3a` |
| `yolo26l-obb-part1.ModelGraph.bin` | 1,420 | `820e3b89bc7c29f470f049d792f80282e9a07b8008f76bf44b82c5a2df8a17af` |
| `yolo26l-obb-part1.ModelGraph.bin.txt` | 25,411 | `67fd781a897a6e595999696f95486e62923f9ba2afcbf1cab1899bce6c327e68` |
| `yolo26l-obb-part1.meta` | 2,694 | `025d548908db7103c274f8c0a05b640a66e2ef8d64be30e752e27e734235dae3` |
| `yolo26l-obb-part1.sdag.bin` | 135,424 | `a04d133cb32389b5674f1db4d96e9d902e68efe35e74f09ae506db6f64d0a6de` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26l-obb
sh tools/benchmark.sh yolo26l-obb --chip c1200
```
