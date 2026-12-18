# YOLO26 · `yolo26s-cls-c1200`

Image classification · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26s-cls`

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
| Latency (median) | **2.862 ms** (rounds: 2.854, 2.870, 2.862 ms, 50 inferences per round) |
| Equivalent rate | **349.45 FPS** |
| Probe latency | 2.877 ms |
| NPU memory | 14.8 MiB (weights 7.8 MiB, internal 6.8 MiB, I/O 0.1 MiB) |
| Stability | 1735 inferences in 5.00 s, 0 failures |
| Model UID | `0x23a2a6be` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x224x224 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/yolo26s-cls-c1200/`, compiled from [`conversion/configs/c1200/yolo26s-cls-c1200/classify.yaml`](../../../conversion/configs/c1200/yolo26s-cls-c1200/classify.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 8,176,832 | `6c6bfbcbd77c72ea4af542517cd2f8907f18c812316d1da6a3b7caa252f8486d` |
| `yolo26s-cls.ModelGraph.bin` | 692 | `bc8432eab728fff068c507a17c4a2ee7c15f12a493715d17ca83ad9b021f60b2` |
| `yolo26s-cls.ModelGraph.bin.txt` | 12,090 | `2edcee5ae67a6a52aa852a50f796f62ba7a933ebb505037418bb4199acab9d6a` |
| `yolo26s-cls.meta` | 1,562 | `8eca004b8c3d06adb90cd74ee4e47d6534713c885e5a3ea7b33108c27244f187` |
| `yolo26s-cls.sdag.bin` | 61,952 | `591a6a5b8a660af5dfff5548f013e183b5144954bd7257672577b574c8385d5c` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26s-cls
sh tools/benchmark.sh yolo26s-cls --chip c1200
```
