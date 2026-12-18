# YOLO26 · `yolo26l-depth-part1-c1200`

Depth estimation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-depth`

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
| Latency (median) | **23.105 ms** (rounds: 23.124, 23.079, 23.105 ms, 20 inferences per round) |
| Equivalent rate | **43.28 FPS** |
| Probe latency | 23.277 ms |
| NPU memory | 149.5 MiB (weights 10.9 MiB, internal 133.1 MiB, I/O 5.5 MiB) |
| Stability | 214 inferences in 5.01 s, 0 failures |
| `yolo26l-depth` (each package once) | **57.746 ms / 17.32 FPS** |
| Model UID | `0x0e00e87f` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/c1200/yolo26l-depth-part1-c1200/`, compiled from [`conversion/configs/c1200/yolo26l-depth-part1-c1200/depth.yaml`](../../../conversion/configs/c1200/yolo26l-depth-part1-c1200/depth.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 11,447,296 | `9530bbc8404776ba30f4589d9014691e743fb6f540440597ff880c2d3350c0c6` |
| `yolo26l-depth-part1.ModelGraph.bin` | 1,128 | `4437387eb59ba3f84758812d05aaad8a0c42ad3cb0d4c697f8a19228a3e8b33b` |
| `yolo26l-depth-part1.ModelGraph.bin.txt` | 20,193 | `06b047d9316a37e6b3d6f207d3761ba67f24a3bd5e051e5f10f72c9c685eb0e9` |
| `yolo26l-depth-part1.meta` | 2,754 | `f06f021dc7aae21481a3c3548f72e3a684511b2469ea6f404b6be4870a5613bb` |
| `yolo26l-depth-part1.sdag.bin` | 103,168 | `d1c5dafb5d782782ede82b8847101be4a382dda107ea81f8ff30e1e7836f267a` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26l-depth
sh tools/benchmark.sh yolo26l-depth --chip c1200
```
