# YOLO26 · `yolo26x-seg-part2-c1200`

Instance segmentation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-seg`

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
| Latency (median) | **43.154 ms** (rounds: 43.154, 43.154, 43.146 ms, 20 inferences per round) |
| Equivalent rate | **23.17 FPS** |
| Probe latency | 43.133 ms |
| NPU memory | 268.3 MiB (weights 36.5 MiB, internal 222.0 MiB, I/O 9.8 MiB) |
| Stability | 113 inferences in 5.00 s, 0 failures |
| `yolo26x-seg` (each package once) | **80.471 ms / 12.43 FPS** |
| Model UID | `0x2e4d6a34` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `/model.4/cv2/act/Mul_output_0` | 1x768x80x80 | INT8 | DEFAULT | DWH |
| input `/model.6/cv2/act/Mul_output_0` | 1x768x40x40 | INT8 | DEFAULT | DWH |
| input `/model.9/Add_output_0` | 1x768x20x20 | INT8 | DEFAULT | DWH |
| outputs | 4 tensors | | | |

## Package

Directory `model/c1200/yolo26x-seg-part2-c1200/`, compiled from [`conversion/configs/c1200/yolo26x-seg-part2-c1200/segment.yaml`](../../../conversion/configs/c1200/yolo26x-seg-part2-c1200/segment.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 38,306,048 | `3685b3b6a20a400133e23d5db661c3989e4d47abfadb41eca04fec18423d5ac3` |
| `yolo26x-seg-part2.ModelGraph.bin` | 1,816 | `a0952a8a0b0ceef813b68515a2801524b7f5f738362b5fc6025c0cc0e22dce5a` |
| `yolo26x-seg-part2.ModelGraph.bin.txt` | 32,427 | `a2ea530232e9c624272dab5a6d092f7075eb069b2822daca32d39a328a5c80f5` |
| `yolo26x-seg-part2.meta` | 4,468 | `cbd9b87f76eb5dfbfa404794157fec4d50580e38492769ade55749eb36dce87d` |
| `yolo26x-seg-part2.sdag.bin` | 169,984 | `4c2977fc97e0176f3b5391ed47b6f13cf145dd1060ee56ecd98f77dd47b0a372` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26x-seg
sh tools/benchmark.sh yolo26x-seg --chip c1200
```
