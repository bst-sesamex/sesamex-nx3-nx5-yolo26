# YOLO26 · `yolo26s-obb-c1200`

Oriented object detection · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26s-obb`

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
| Latency (median) | **54.841 ms** (rounds: 54.811, 54.841, 54.878 ms, 20 inferences per round) |
| Equivalent rate | **18.23 FPS** |
| Probe latency | 54.840 ms |
| NPU memory | 292.8 MiB (weights 9.8 MiB, internal 278.0 MiB, I/O 5.0 MiB) |
| Stability | 91 inferences in 5.04 s, 0 failures |
| Model UID | `0x4cccab1c` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x1024x1024 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/c1200/yolo26s-obb-c1200/`, compiled from [`conversion/configs/c1200/yolo26s-obb-c1200/obb.yaml`](../../../conversion/configs/c1200/yolo26s-obb-c1200/obb.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 10,290,176 | `f61809ed6fc85d9d54d181b894f0ab9cb25cb5555beb070328bdbea475d79d8a` |
| `yolo26s-obb.ModelGraph.bin` | 1,820 | `f8f456d26faaa39b47c90a9acf25d52850e55b5a401ede79a5474795c6b00ecb` |
| `yolo26s-obb.ModelGraph.bin.txt` | 32,532 | `c58e83c755f8f364aebadf79e2c8806531f84768059d2b40131c15c59946db16` |
| `yolo26s-obb.meta` | 2,719 | `30dc817ad59daf92b1f6a83d5b68c4a9fd1c14d061ab786544bb6ebf563101fc` |
| `yolo26s-obb.sdag.bin` | 166,912 | `a792eb97d4e5d2f97e75d663d099c8a78e142afe1c5f3f6bc43458341efba60f` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26s-obb
sh tools/benchmark.sh yolo26s-obb --chip c1200
```
