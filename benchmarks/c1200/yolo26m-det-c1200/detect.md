# YOLO26 · `yolo26m-det-c1200`

Object detection · NX-5 (C1200) · BSTNNX `8.3.1-402c08bd` · model `yolo26m-det`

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
| Latency (median) | **34.084 ms** (rounds: 34.102, 34.084, 34.067 ms, 20 inferences per round) |
| Equivalent rate | **29.34 FPS** |
| Probe latency | 34.054 ms |
| NPU memory | 38.5 MiB (weights 20.2 MiB, internal 15.6 MiB, I/O 2.7 MiB) |
| Stability | 146 inferences in 5.01 s, 0 failures |
| Model UID | `0xbed51663` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 2 tensors | | | |

## Package

Directory `model/c1200/yolo26m-det-c1200/`, compiled from [`conversion/configs/c1200/yolo26m-det-c1200/detect.yaml`](../../../conversion/configs/c1200/yolo26m-det-c1200/detect.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 21,183,744 | `6fe2c80dc889ec6219027b07b05a9c40ec60b0824a12141c9367e60147adee91` |
| `yolo26m-det.ModelGraph.bin` | 1,824 | `73a6bc54fe9b6c6bd64ab837699516bf6f3bf7864f8d7e9584dec18a1ea6929f` |
| `yolo26m-det.ModelGraph.bin.txt` | 32,820 | `923867b509ba3e057dea2938f308631d933343e88030a1e8ad5d9502d89b464a` |
| `yolo26m-det.meta` | 2,142 | `9d59af9463d242727e5f0370d66f2e948dd155a785184eca8ab7d16c3d38776c` |
| `yolo26m-det.sdag.bin` | 171,264 | `1cd2fe059f62c9e8814694a32379f8f11c4d8763193f20845387006ea6e91514` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26m-det
sh tools/benchmark.sh yolo26m-det --chip c1200
```
