# YOLO26 · `yolo26l-pose-part2-c1200`

Pose estimation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-pose`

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
| Latency (median) | **23.384 ms** (rounds: 23.386, 23.371, 23.384 ms, 20 inferences per round) |
| Equivalent rate | **42.76 FPS** |
| Probe latency | 23.357 ms |
| NPU memory | 137.1 MiB (weights 14.8 MiB, internal 116.7 MiB, I/O 5.6 MiB) |
| Stability | 208 inferences in 5.02 s, 0 failures |
| `yolo26l-pose` (each package once) | **46.820 ms / 21.36 FPS** |
| Model UID | `0xe48924ce` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `/model.4/cv2/act/Mul_output_0` | 1x512x80x80 | INT8 | DEFAULT | DWH |
| input `/model.6/cv2/act/Mul_output_0` | 1x512x40x40 | INT8 | DEFAULT | DWH |
| input `/model.9/Add_output_0` | 1x512x20x20 | INT8 | DEFAULT | DWH |
| outputs | 3 tensors | | | |

## Package

Directory `model/c1200/yolo26l-pose-part2-c1200/`, compiled from [`conversion/configs/c1200/yolo26l-pose-part2-c1200/pose.yaml`](../../../conversion/configs/c1200/yolo26l-pose-part2-c1200/pose.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 15,500,288 | `8b6634778f0145513d506bf7b5adf028c51af78fe1749c5444e7134e42180145` |
| `yolo26l-pose-part2.ModelGraph.bin` | 1,700 | `999985d38fafb73e9cc0a2e29073fb9a988aa7c03343936e37450b54056b86ae` |
| `yolo26l-pose-part2.ModelGraph.bin.txt` | 30,367 | `19c81a48d7080611d96aa9f2e15929bd991b0b7c1a64f729d8a5a1c02d1514ff` |
| `yolo26l-pose-part2.meta` | 3,883 | `8f441d72397152580efbce9e6e6901add55895e823a628cdf0a2772dfd6026e5` |
| `yolo26l-pose-part2.sdag.bin` | 152,832 | `89842f710232b056e39556f51bc76f9fe23a4d3b48f40dfe39990fd738b76c28` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26l-pose
sh tools/benchmark.sh yolo26l-pose --chip c1200
```
