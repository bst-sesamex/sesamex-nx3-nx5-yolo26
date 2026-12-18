# YOLO26 · `yolo26x-depth-part2-a1000`

Depth estimation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-depth`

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
| Latency (median) | **64.140 ms** (rounds: 64.137, 64.144, 64.140 ms, 20 inferences per round) |
| Equivalent rate | **15.59 FPS** |
| Probe latency | 64.282 ms |
| NPU memory | 191.2 MiB (weights 29.3 MiB, internal 143.2 MiB, I/O 18.7 MiB) |
| Stability | 75 inferences in 5.01 s, 0 failures |
| `yolo26x-depth` (each package once) | **129.827 ms / 7.70 FPS** |
| Model UID | `0x016a930c` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `/model.4/cv2/act/Mul_output_0` | 1x768x80x80 | INT8 | DEFAULT | DWH |
| input `/model.6/cv2/act/Mul_output_0` | 1x768x40x40 | INT8 | DEFAULT | DWH |
| input `/model.9/Add_output_0` | 1x768x20x20 | INT8 | DEFAULT | DWH |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/yolo26x-depth-part2-a1000/`, compiled from [`conversion/configs/a1000/yolo26x-depth-part2-a1000/depth.yaml`](../../../conversion/configs/a1000/yolo26x-depth-part2-a1000/depth.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 30,773,184 | `637737b95bd39624898c2b7f39ab499cd454bedb1ebd8af2fc80a9452a3affa2` |
| `yolo26x-depth-part2.ModelGraph.bin` | 1,492 | `1c3b8b2a6f2fdcd026f668252f2f43b514f00d1673c896ae8545ddaf4b495c15` |
| `yolo26x-depth-part2.ModelGraph.bin.txt` | 26,683 | `16f22e1180b8bb337be19f519fe00a05374da288e72a0a072f90fd19e94e560c` |
| `yolo26x-depth-part2.meta` | 2,759 | `8ac44140bf25420b06a214da946942cac158caa4f2a5200e022d374b077f119c` |
| `yolo26x-depth-part2.sdag.bin` | 222,976 | `ad6affc3661c19965fa508fea1b36275df2c2bc7d09f7e59bab9acad13c8000e` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26x-depth
sh tools/benchmark.sh yolo26x-depth --chip a1000
```
