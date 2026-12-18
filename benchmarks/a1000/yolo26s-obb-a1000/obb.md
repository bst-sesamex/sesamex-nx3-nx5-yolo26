# YOLO26 · `yolo26s-obb-a1000`

Oriented object detection · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26s-obb`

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
| Latency (median) | **100.689 ms** (rounds: 100.689, 100.679, 100.725 ms, 8 inferences per round) |
| Equivalent rate | **9.93 FPS** |
| Probe latency | 100.757 ms |
| NPU memory | 270.8 MiB (weights 9.8 MiB, internal 256.0 MiB, I/O 5.0 MiB) |
| Stability | 50 inferences in 5.09 s, 0 failures |
| Model UID | `0xf8c92c71` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x1024x1024 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26s-obb-a1000/`, compiled from [`conversion/configs/a1000/yolo26s-obb-a1000/obb.yaml`](../../../conversion/configs/a1000/yolo26s-obb-a1000/obb.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 10,290,176 | `53e208e47e57856f807abe8f29e04a901e70f5a4cc5fbf959270ced4f120dd84` |
| `yolo26s-obb.ModelGraph.bin` | 1,820 | `f8f456d26faaa39b47c90a9acf25d52850e55b5a401ede79a5474795c6b00ecb` |
| `yolo26s-obb.ModelGraph.bin.txt` | 32,532 | `c58e83c755f8f364aebadf79e2c8806531f84768059d2b40131c15c59946db16` |
| `yolo26s-obb.meta` | 2,722 | `61512f9a8fe396a154321ce53cd2f842fc47f64bb38d086965d7b204ad111358` |
| `yolo26s-obb.sdag.bin` | 459,008 | `0ddca7a0b26bc5cc87b68a97ce6db445923134b165b6fb640780d42b80ef7267` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26s-obb
sh tools/benchmark.sh yolo26s-obb --chip a1000
```
