# YOLO26 · `yolo26x-obb-part2-a1000`

Oriented object detection · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-obb`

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
| Latency (median) | **106.468 ms** (rounds: 106.447, 106.468, 106.482 ms, 8 inferences per round) |
| Equivalent rate | **9.39 FPS** |
| Probe latency | 106.356 ms |
| NPU memory | 445.6 MiB (weights 28.1 MiB, internal 399.8 MiB, I/O 17.7 MiB) |
| Stability | 45 inferences in 5.04 s, 0 failures |
| `yolo26x-obb` (each package once) | **299.653 ms / 3.34 FPS** |
| Model UID | `0xe0ba5cb1` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `p3` | 1x768x128x128 | INT8 | DEFAULT | DWH |
| input `p4` | 1x768x64x64 | INT8 | DEFAULT | DWH |
| input `p5` | 1x768x32x32 | INT8 | DEFAULT | DWH |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26x-obb-part2-a1000/`, compiled from [`conversion/configs/a1000/yolo26x-obb-part2-a1000/obb.yaml`](../../../conversion/configs/a1000/yolo26x-obb-part2-a1000/obb.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 29,491,520 | `a21985ec216245126f7cf466a308e58946028fc59be4247ff982997ea1cd7c20` |
| `yolo26x-obb-part2.ModelGraph.bin` | 1,436 | `573a7ae1282dba2e24403f94e92822fe0fec2436cd14945cc6e6dea1c57fde62` |
| `yolo26x-obb-part2.ModelGraph.bin.txt` | 25,621 | `4720573b85481a16f9b8850ef30c295d8d58d6be6a8c6f1c7b5db1b55ec81ac3` |
| `yolo26x-obb-part2.meta` | 3,830 | `f62ffd49ae9ac0d563d97d87e16fb26b731de7300488dda92c2261b8135f4002` |
| `yolo26x-obb-part2.sdag.bin` | 338,176 | `bee3b07ac526525bbbb5de5093b5a944ac0b17134835a70dc8511baca7d367e0` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26x-obb
sh tools/benchmark.sh yolo26x-obb --chip a1000
```
