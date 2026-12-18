# YOLO26 · `yolo26x-det-part2-a1000`

Object detection · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-det`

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
| Latency (median) | **58.323 ms** (rounds: 58.322, 58.328, 58.323 ms, 20 inferences per round) |
| Equivalent rate | **17.15 FPS** |
| Probe latency | 58.279 ms |
| NPU memory | 224.8 MiB (weights 37.9 MiB, internal 179.1 MiB, I/O 7.7 MiB) |
| Stability | 83 inferences in 5.02 s, 0 failures |
| `yolo26x-det` (each package once) | **124.059 ms / 8.06 FPS** |
| Model UID | `0x66b941b8` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `/model.4/cv2/act/Mul_output_0` | 1x768x80x80 | INT8 | DEFAULT | DWH |
| input `/model.6/cv2/act/Mul_output_0` | 1x768x40x40 | INT8 | DEFAULT | DWH |
| input `/model.9/Add_output_0` | 1x768x20x20 | INT8 | DEFAULT | DWH |
| outputs | 2 tensors | | | |

## Package

Directory `model/a1000/yolo26x-det-part2-a1000/`, compiled from [`conversion/configs/a1000/yolo26x-det-part2-a1000/detect.yaml`](../../../conversion/configs/a1000/yolo26x-det-part2-a1000/detect.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 39,777,472 | `2b1f7004ffabb0b862764d447ea24a2d52baf4dd9fc0346b57639723ba808976` |
| `yolo26x-det-part2.ModelGraph.bin` | 1,644 | `d0c30f7a7a001d9775c96edc160e4dd2651a80624794f6ca26ea4066e31ed8d9` |
| `yolo26x-det-part2.ModelGraph.bin.txt` | 29,467 | `aaa62bdebe38e9025dfe57a453737ca97379614b20cbdd2cf40c3ff749deabc0` |
| `yolo26x-det-part2.meta` | 3,333 | `7d0f38570749a3bbfe54854288412da2ea453deef234c8457854abdd9e15c36f` |
| `yolo26x-det-part2.sdag.bin` | 267,520 | `046a65b0d6d46397e76188e88edca13ad6b37f89c3d632adc3d4c6d78e66bcff` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26x-det
sh tools/benchmark.sh yolo26x-det --chip a1000
```
