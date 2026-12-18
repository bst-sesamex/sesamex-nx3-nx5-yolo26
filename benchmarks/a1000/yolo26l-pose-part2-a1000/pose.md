# YOLO26 · `yolo26l-pose-part2-a1000`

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
| Latency (median) | **35.025 ms** (rounds: 35.024, 35.104, 35.025 ms, 20 inferences per round) |
| Equivalent rate | **28.55 FPS** |
| Probe latency | 35.024 ms |
| NPU memory | 130.4 MiB (weights 14.8 MiB, internal 109.9 MiB, I/O 5.6 MiB) |
| Stability | 138 inferences in 5.03 s, 0 failures |
| `yolo26l-pose` (each package once) | **83.347 ms / 12.00 FPS** |
| Model UID | `0xd84e1fe1` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `/model.4/cv2/act/Mul_output_0` | 1x512x80x80 | INT8 | DEFAULT | DWH |
| input `/model.6/cv2/act/Mul_output_0` | 1x512x40x40 | INT8 | DEFAULT | DWH |
| input `/model.9/Add_output_0` | 1x512x20x20 | INT8 | DEFAULT | DWH |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26l-pose-part2-a1000/`, compiled from [`conversion/configs/a1000/yolo26l-pose-part2-a1000/pose.yaml`](../../../conversion/configs/a1000/yolo26l-pose-part2-a1000/pose.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 15,500,288 | `d902c59b1981699002c14d43e7d6fd14ba05884b90199cbcb2c988f8958c33ab` |
| `yolo26l-pose-part2.ModelGraph.bin` | 1,724 | `c49481a9f80c7c6c3876274079122e4072c29a3161f4eac49e679f0706889d3c` |
| `yolo26l-pose-part2.ModelGraph.bin.txt` | 30,803 | `250ae87114b2d0d70878e8e4ff13b02913da3368ed671778c7f7aac596fbf75f` |
| `yolo26l-pose-part2.meta` | 3,892 | `7de383467fdc1c412a5b48f3f665b2791cf99b40a562449907bbd093188fb25b` |
| `yolo26l-pose-part2.sdag.bin` | 235,520 | `1652dde247c156ab9da685e855a076fa01e1e0b8d75277b24cf5382472f578a9` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26l-pose
sh tools/benchmark.sh yolo26l-pose --chip a1000
```
