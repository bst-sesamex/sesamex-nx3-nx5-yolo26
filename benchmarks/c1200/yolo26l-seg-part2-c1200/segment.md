# YOLO26 · `yolo26l-seg-part2-c1200`

Instance segmentation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-seg`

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
| Latency (median) | **28.046 ms** (rounds: 28.055, 28.032, 28.046 ms, 20 inferences per round) |
| Equivalent rate | **35.66 FPS** |
| Probe latency | 28.084 ms |
| NPU memory | 165.7 MiB (weights 16.6 MiB, internal 141.4 MiB, I/O 7.7 MiB) |
| Stability | 174 inferences in 5.02 s, 0 failures |
| `yolo26l-seg` (each package once) | **51.419 ms / 19.45 FPS** |
| Model UID | `0xcdb2beb9` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `/model.4/cv2/act/Mul_output_0` | 1x512x80x80 | INT8 | DEFAULT | DWH |
| input `/model.6/cv2/act/Mul_output_0` | 1x512x40x40 | INT8 | DEFAULT | DWH |
| input `/model.9/Add_output_0` | 1x512x20x20 | INT8 | DEFAULT | DWH |
| outputs | 4 tensors | | | |

## Package

Directory `model/c1200/yolo26l-seg-part2-c1200/`, compiled from [`conversion/configs/c1200/yolo26l-seg-part2-c1200/segment.yaml`](../../../conversion/configs/c1200/yolo26l-seg-part2-c1200/segment.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 17,367,040 | `5799c0886fc15c0be40b5b76d081464608d46b3fb79a609a1b2bc683594e9b1f` |
| `yolo26l-seg-part2.ModelGraph.bin` | 1,816 | `a0952a8a0b0ceef813b68515a2801524b7f5f738362b5fc6025c0cc0e22dce5a` |
| `yolo26l-seg-part2.ModelGraph.bin.txt` | 32,427 | `a2ea530232e9c624272dab5a6d092f7075eb069b2822daca32d39a328a5c80f5` |
| `yolo26l-seg-part2.meta` | 4,471 | `7008dfc43b04fb0e8cdbb432002b23ae1a605851c63a61228b6f3e1ac63e824c` |
| `yolo26l-seg-part2.sdag.bin` | 162,048 | `976f448905fd287a8a70a5ec6d6900faf43fee0f6a350828fadfcd6f64ec6a54` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26l-seg
sh tools/benchmark.sh yolo26l-seg --chip c1200
```
