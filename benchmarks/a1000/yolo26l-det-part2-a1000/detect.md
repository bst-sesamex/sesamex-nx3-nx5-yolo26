# YOLO26 · `yolo26l-det-part2-a1000`

Object detection · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-det`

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
| Latency (median) | **39.228 ms** (rounds: 39.219, 39.313, 39.228 ms, 20 inferences per round) |
| Equivalent rate | **25.49 FPS** |
| Probe latency | 39.185 ms |
| NPU memory | 145.0 MiB (weights 19.4 MiB, internal 119.9 MiB, I/O 5.6 MiB) |
| Stability | 124 inferences in 5.04 s, 0 failures |
| `yolo26l-det` (each package once) | **87.548 ms / 11.42 FPS** |
| Model UID | `0xa867f4bc` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `/model.4/cv2/act/Mul_output_0` | 1x512x80x80 | INT8 | DEFAULT | DWH |
| input `/model.6/cv2/act/Mul_output_0` | 1x512x40x40 | INT8 | DEFAULT | DWH |
| input `/model.9/Add_output_0` | 1x512x20x20 | INT8 | DEFAULT | DWH |
| outputs | 2 tensors | | | |

## Package

Directory `model/a1000/yolo26l-det-part2-a1000/`, compiled from [`conversion/configs/a1000/yolo26l-det-part2-a1000/detect.yaml`](../../../conversion/configs/a1000/yolo26l-det-part2-a1000/detect.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 20,356,544 | `08d2b065136b4307837a6857036f2845f2d2cb17d469f3e73effdcbb4b55e4da` |
| `yolo26l-det-part2.ModelGraph.bin` | 1,644 | `d0c30f7a7a001d9775c96edc160e4dd2651a80624794f6ca26ea4066e31ed8d9` |
| `yolo26l-det-part2.ModelGraph.bin.txt` | 29,467 | `aaa62bdebe38e9025dfe57a453737ca97379614b20cbdd2cf40c3ff749deabc0` |
| `yolo26l-det-part2.meta` | 3,333 | `8df2d960fccdbab1c768e54d417291d4bd2319f660eea12dfa89cd7111ba35e8` |
| `yolo26l-det-part2.sdag.bin` | 259,840 | `2c95ce74498562f5f0bca8de168dca7755b74e385c87c46bcca38cd3440b76df` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26l-det
sh tools/benchmark.sh yolo26l-det --chip a1000
```
