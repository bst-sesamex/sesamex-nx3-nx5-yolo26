# YOLO26 · `yolo26x-sem-a1000`

Semantic segmentation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-sem`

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
| Latency (median) | **123.744 ms** (rounds: 123.749, 123.732, 123.744 ms, 8 inferences per round) |
| Equivalent rate | **8.08 FPS** |
| Probe latency | 123.697 ms |
| NPU memory | 451.0 MiB (weights 36.2 MiB, internal 413.0 MiB, I/O 1.8 MiB) |
| Stability | 41 inferences in 5.10 s, 0 failures |
| Model UID | `0x8029ca19` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x512x1024 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/yolo26x-sem-a1000/`, compiled from [`conversion/configs/a1000/yolo26x-sem-a1000/semseg.yaml`](../../../conversion/configs/a1000/yolo26x-sem-a1000/semseg.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 37,980,864 | `883c524d44acb676db45649b629e40fa07926d8e84f9c5b32662a917e5e38ce1` |
| `yolo26x-sem.ModelGraph.bin` | 1,956 | `528b6edc78c292f567616bf61f7543c755c61b5063efda905c0a3cacca95fdfb` |
| `yolo26x-sem.ModelGraph.bin.txt` | 35,286 | `95f0894946b2cd55091a6fa338e8f3e507b50cfd7731f54918751f359d3a421f` |
| `yolo26x-sem.meta` | 1,819 | `156d73d402e63861ba8b6cc14c4b4b082c2fe16bc59d825b6818b78718ca0955` |
| `yolo26x-sem.sdag.bin` | 605,696 | `05a73b3935a2fd66d1de42f6af68a89eceb27343b6314588e94063adbf41ae3a` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26x-sem
sh tools/benchmark.sh yolo26x-sem --chip a1000
```
