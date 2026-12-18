# YOLO26 · `yolo26n-pose-c1200`

Pose estimation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26n-pose`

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
| Latency (median) | **15.280 ms** (rounds: 15.280, 15.264, 15.330 ms, 20 inferences per round) |
| Equivalent rate | **65.45 FPS** |
| Probe latency | 15.264 ms |
| NPU memory | 69.8 MiB (weights 3.2 MiB, internal 63.9 MiB, I/O 2.7 MiB) |
| Stability | 323 inferences in 5.01 s, 0 failures |
| Model UID | `0x5d869602` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/c1200/yolo26n-pose-c1200/`, compiled from [`conversion/configs/c1200/yolo26n-pose-c1200/pose.yaml`](../../../conversion/configs/c1200/yolo26n-pose-c1200/pose.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 3,348,096 | `1e5605d1ef275fd2832ea437de14a28f149f1a8a290a7ee1552b9116434e7f87` |
| `yolo26n-pose.ModelGraph.bin` | 1,820 | `999036ef82e111907424d2c278ec21bbaf98fc209fa369055f8d86bea8d1e991` |
| `yolo26n-pose.ModelGraph.bin.txt` | 32,532 | `09ccebca6828685b51ae1277da3cd630daa6be768d6c197e1dcc167023ae58f7` |
| `yolo26n-pose.meta` | 2,701 | `653446949e6dfb733c71a3eed6007d10d6f1ca88efeabea82008d6872fdd84c0` |
| `yolo26n-pose.sdag.bin` | 161,280 | `0e5d03cd1d6a95b3fa04e8e8bd9bab5f736b9c58c01360aed36bdbc961809ac5` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26n-pose
sh tools/benchmark.sh yolo26n-pose --chip c1200
```
