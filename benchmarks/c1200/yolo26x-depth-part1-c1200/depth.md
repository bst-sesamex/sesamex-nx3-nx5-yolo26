# YOLO26 · `yolo26x-depth-part1-c1200`

Depth estimation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-depth`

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
| Latency (median) | **36.938 ms** (rounds: 36.972, 36.913, 36.938 ms, 20 inferences per round) |
| Equivalent rate | **27.07 FPS** |
| Probe latency | 37.202 ms |
| NPU memory | 264.6 MiB (weights 24.5 MiB, internal 232.5 MiB, I/O 7.6 MiB) |
| Stability | 134 inferences in 5.00 s, 0 failures |
| `yolo26x-depth` (each package once) | **81.088 ms / 12.33 FPS** |
| Model UID | `0x62585a16` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/c1200/yolo26x-depth-part1-c1200/`, compiled from [`conversion/configs/c1200/yolo26x-depth-part1-c1200/depth.yaml`](../../../conversion/configs/c1200/yolo26x-depth-part1-c1200/depth.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 25,686,528 | `95fa58156bf9b85b462426059046bd59ab56d9ac6d4b032ced40922cef0b3537` |
| `yolo26x-depth-part1.ModelGraph.bin` | 1,128 | `4437387eb59ba3f84758812d05aaad8a0c42ad3cb0d4c697f8a19228a3e8b33b` |
| `yolo26x-depth-part1.ModelGraph.bin.txt` | 20,193 | `06b047d9316a37e6b3d6f207d3761ba67f24a3bd5e051e5f10f72c9c685eb0e9` |
| `yolo26x-depth-part1.meta` | 2,755 | `0b69515d0dc78bcf8091b64909ccee8f312d959259bd3595f9d0d05dc795af23` |
| `yolo26x-depth-part1.sdag.bin` | 104,192 | `fbe032246b7dbc9ac2066f39140f014bb3169290b5c05622b4cff8294d97b021` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26x-depth
sh tools/benchmark.sh yolo26x-depth --chip c1200
```
