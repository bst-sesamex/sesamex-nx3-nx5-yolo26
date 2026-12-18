# YOLO26 · `yolo26l-det-part1-c1200`

Object detection · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-det`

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
| Latency (median) | **23.458 ms** (rounds: 23.458, 23.444, 23.478 ms, 20 inferences per round) |
| Equivalent rate | **42.63 FPS** |
| Probe latency | 23.445 ms |
| NPU memory | 155.5 MiB (weights 10.9 MiB, internal 139.1 MiB, I/O 5.5 MiB) |
| Stability | 211 inferences in 5.01 s, 0 failures |
| `yolo26l-det` (each package once) | **46.019 ms / 21.73 FPS** |
| Model UID | `0x8bd015ac` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/c1200/yolo26l-det-part1-c1200/`, compiled from [`conversion/configs/c1200/yolo26l-det-part1-c1200/detect.yaml`](../../../conversion/configs/c1200/yolo26l-det-part1-c1200/detect.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 11,470,848 | `fb99f180439ce8a35380ef021b717455cd681e56822891bdced272e4f5079446` |
| `yolo26l-det-part1.ModelGraph.bin` | 1,156 | `36d6d71fe3f2d7cf0e8ae0e21210ee21c9f9f2ce62b3e92d256a956ccecc55ce` |
| `yolo26l-det-part1.ModelGraph.bin.txt` | 20,659 | `21db1a65a002f42cbac2f6b72a62e0f992f7a42a19bc27b12bd9e93c1b801add` |
| `yolo26l-det-part1.meta` | 2,754 | `e0a881e55d88bdc56c8fa50c9561bc045b7f30fa3c16b596ce385e45ededcb6c` |
| `yolo26l-det-part1.sdag.bin` | 106,496 | `bb54e387ea4271280b30254c0d38309fcf3796563b859d54e6689ab2d8e9be72` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26l-det
sh tools/benchmark.sh yolo26l-det --chip c1200
```
