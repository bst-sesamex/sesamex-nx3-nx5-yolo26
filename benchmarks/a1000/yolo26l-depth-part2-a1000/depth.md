# YOLO26 · `yolo26l-depth-part2-a1000`

Depth estimation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-depth`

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
| Latency (median) | **50.389 ms** (rounds: 50.566, 50.389, 50.381 ms, 20 inferences per round) |
| Equivalent rate | **19.85 FPS** |
| Probe latency | 50.346 ms |
| NPU memory | 132.2 MiB (weights 14.8 MiB, internal 100.7 MiB, I/O 16.6 MiB) |
| Stability | 96 inferences in 5.03 s, 0 failures |
| `yolo26l-depth` (each package once) | **98.022 ms / 10.20 FPS** |
| Model UID | `0xc200c569` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `/model.4/cv2/act/Mul_output_0` | 1x512x80x80 | INT8 | DEFAULT | DWH |
| input `/model.6/cv2/act/Mul_output_0` | 1x512x40x40 | INT8 | DEFAULT | DWH |
| input `/model.9/Add_output_0` | 1x512x20x20 | INT8 | DEFAULT | DWH |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/yolo26l-depth-part2-a1000/`, compiled from [`conversion/configs/a1000/yolo26l-depth-part2-a1000/depth.yaml`](../../../conversion/configs/a1000/yolo26l-depth-part2-a1000/depth.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 15,538,624 | `2943567780e8be496fa5a1a930b4147f72e5ce8f070b95f4bc90a41a4c4a62a6` |
| `yolo26l-depth-part2.ModelGraph.bin` | 1,492 | `1c3b8b2a6f2fdcd026f668252f2f43b514f00d1673c896ae8545ddaf4b495c15` |
| `yolo26l-depth-part2.ModelGraph.bin.txt` | 26,683 | `16f22e1180b8bb337be19f519fe00a05374da288e72a0a072f90fd19e94e560c` |
| `yolo26l-depth-part2.meta` | 2,762 | `e8ed8aefdae7f5f363cf76e97cee064bd09a0c79f8cba0b8bc99b2a32b8b8254` |
| `yolo26l-depth-part2.sdag.bin` | 215,552 | `ab523c231b13f5afbecdb73d8d78c039b66124e3a059fbaafea934c90a45a79d` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26l-depth
sh tools/benchmark.sh yolo26l-depth --chip a1000
```
