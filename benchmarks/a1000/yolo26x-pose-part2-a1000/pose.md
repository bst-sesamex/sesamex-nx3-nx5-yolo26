# YOLO26 · `yolo26x-pose-part2-a1000`

Pose estimation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-pose`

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
| Latency (median) | **50.760 ms** (rounds: 50.750, 50.765, 50.760 ms, 20 inferences per round) |
| Equivalent rate | **19.70 FPS** |
| Probe latency | 50.715 ms |
| NPU memory | 203.0 MiB (weights 31.5 MiB, internal 163.8 MiB, I/O 7.7 MiB) |
| Stability | 95 inferences in 5.02 s, 0 failures |
| `yolo26x-pose` (each package once) | **116.493 ms / 8.58 FPS** |
| Model UID | `0x7107b73a` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `/model.4/cv2/act/Mul_output_0` | 1x768x80x80 | INT8 | DEFAULT | DWH |
| input `/model.6/cv2/act/Mul_output_0` | 1x768x40x40 | INT8 | DEFAULT | DWH |
| input `/model.9/Add_output_0` | 1x768x20x20 | INT8 | DEFAULT | DWH |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26x-pose-part2-a1000/`, compiled from [`conversion/configs/a1000/yolo26x-pose-part2-a1000/pose.yaml`](../../../conversion/configs/a1000/yolo26x-pose-part2-a1000/pose.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 33,048,448 | `829097aed34eee97ebb1d9a9886defe17f37088862a51cccfaac9741b6e85f86` |
| `yolo26x-pose-part2.ModelGraph.bin` | 1,724 | `c49481a9f80c7c6c3876274079122e4072c29a3161f4eac49e679f0706889d3c` |
| `yolo26x-pose-part2.ModelGraph.bin.txt` | 30,803 | `250ae87114b2d0d70878e8e4ff13b02913da3368ed671778c7f7aac596fbf75f` |
| `yolo26x-pose-part2.meta` | 3,893 | `6c43675b456310cbc83cbc89089ed5b89d37f90cb1ff50f6800d9bfb3d1f8882` |
| `yolo26x-pose-part2.sdag.bin` | 243,200 | `59eda50340363b864bf2a6c24e2ab20d2939d73b402cf2af0fa3931e174fbc13` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26x-pose
sh tools/benchmark.sh yolo26x-pose --chip a1000
```
