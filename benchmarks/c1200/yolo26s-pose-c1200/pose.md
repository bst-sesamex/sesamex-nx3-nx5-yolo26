# YOLO26 · `yolo26s-pose-c1200`

Pose estimation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26s-pose`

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
| Latency (median) | **22.371 ms** (rounds: 22.366, 22.371, 22.381 ms, 20 inferences per round) |
| Equivalent rate | **44.70 FPS** |
| Probe latency | 22.286 ms |
| NPU memory | 118.1 MiB (weights 10.5 MiB, internal 104.9 MiB, I/O 2.7 MiB) |
| Stability | 222 inferences in 5.01 s, 0 failures |
| Model UID | `0x82790e9a` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/c1200/yolo26s-pose-c1200/`, compiled from [`conversion/configs/c1200/yolo26s-pose-c1200/pose.yaml`](../../../conversion/configs/c1200/yolo26s-pose-c1200/pose.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 11,025,728 | `214a4417195a80abf87db353454456e325a15b7877432336a5a99013c2f35457` |
| `yolo26s-pose.ModelGraph.bin` | 1,820 | `999036ef82e111907424d2c278ec21bbaf98fc209fa369055f8d86bea8d1e991` |
| `yolo26s-pose.ModelGraph.bin.txt` | 32,532 | `09ccebca6828685b51ae1277da3cd630daa6be768d6c197e1dcc167023ae58f7` |
| `yolo26s-pose.meta` | 2,705 | `5cef2bfc388364dc9e236afc9e2d0e1e731b866e55eac3abd9251a9d0811a9e9` |
| `yolo26s-pose.sdag.bin` | 163,328 | `41cb6e021623d9c54194aeeeb4ba699be46aba87d342203472febe62a6e95670` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26s-pose
sh tools/benchmark.sh yolo26s-pose --chip c1200
```
