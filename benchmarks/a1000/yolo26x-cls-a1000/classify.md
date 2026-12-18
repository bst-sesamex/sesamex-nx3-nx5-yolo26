# YOLO26 · `yolo26x-cls-a1000`

Image classification · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-cls`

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
| Latency (median) | **15.319 ms** (rounds: 15.314, 15.319, 15.325 ms, 20 inferences per round) |
| Equivalent rate | **65.28 FPS** |
| Probe latency | 15.382 ms |
| NPU memory | 58.9 MiB (weights 29.9 MiB, internal 28.9 MiB, I/O 0.1 MiB) |
| Stability | 326 inferences in 5.01 s, 0 failures |
| Model UID | `0x0bcd4cf0` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x224x224 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/yolo26x-cls-a1000/`, compiled from [`conversion/configs/a1000/yolo26x-cls-a1000/classify.yaml`](../../../conversion/configs/a1000/yolo26x-cls-a1000/classify.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 31,383,616 | `44cec1ba7931ed9225ce2ad1f63036d9dc4b4d27d600c0a924397f056bb6d9fc` |
| `yolo26x-cls.ModelGraph.bin` | 1,400 | `7c9ce7f9829a2c82d8c6c653f248d2362a6190523a87d3b14cb8916edc4a74a9` |
| `yolo26x-cls.ModelGraph.bin.txt` | 25,062 | `fa4dc9c41f855692e4f546cc48e0422bdbf5ad00dbf6ed093d16dc142e2de9f5` |
| `yolo26x-cls.meta` | 1,567 | `99e2acf184ebf88572b703017ced59bb83b5aa6e8950720a9064f4ff7d6a7c3c` |
| `yolo26x-cls.sdag.bin` | 174,848 | `217ded14c4e99373e6b389e6b9644dcace5978dc0084736129ca603f5a6ff2a0` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26x-cls
sh tools/benchmark.sh yolo26x-cls --chip a1000
```
