# YOLO26 · `yolo26l-pose-part1-a1000`

Pose estimation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-pose`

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
| Latency (median) | **48.322 ms** (rounds: 48.544, 48.318, 48.322 ms, 20 inferences per round) |
| Equivalent rate | **20.69 FPS** |
| Probe latency | 48.301 ms |
| NPU memory | 155.5 MiB (weights 10.9 MiB, internal 139.1 MiB, I/O 5.5 MiB) |
| Stability | 103 inferences in 5.03 s, 0 failures |
| `yolo26l-pose` (each package once) | **83.347 ms / 12.00 FPS** |
| Model UID | `0x95965062` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26l-pose-part1-a1000/`, compiled from [`conversion/configs/a1000/yolo26l-pose-part1-a1000/pose.yaml`](../../../conversion/configs/a1000/yolo26l-pose-part1-a1000/pose.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 11,470,848 | `c0b63034bf9e2840b168f913756d3154dc808c475cd636472f1e1ad4cec12bde` |
| `yolo26l-pose-part1.ModelGraph.bin` | 1,156 | `36d6d71fe3f2d7cf0e8ae0e21210ee21c9f9f2ce62b3e92d256a956ccecc55ce` |
| `yolo26l-pose-part1.ModelGraph.bin.txt` | 20,659 | `21db1a65a002f42cbac2f6b72a62e0f992f7a42a19bc27b12bd9e93c1b801add` |
| `yolo26l-pose-part1.meta` | 2,758 | `d213353e5238a9cd85407ec9f72914d0b3b9b1ab88ada39d986a646160487d3c` |
| `yolo26l-pose-part1.sdag.bin` | 373,760 | `271fc2c40c507249ee5a79c7d09fb2d326982b56081b9d71cfa47d588dcbb031` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26l-pose
sh tools/benchmark.sh yolo26l-pose --chip a1000
```
