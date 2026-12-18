# YOLO26 · `yolo26s-seg-a1000`

Instance segmentation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26s-seg`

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
| Latency (median) | **42.780 ms** (rounds: 42.809, 42.780, 42.780 ms, 20 inferences per round) |
| Equivalent rate | **23.38 FPS** |
| Probe latency | 42.794 ms |
| NPU memory | 119.3 MiB (weights 10.4 MiB, internal 104.1 MiB, I/O 4.8 MiB) |
| Stability | 116 inferences in 5.02 s, 0 failures |
| Model UID | `0xa02edae7` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 4 tensors | | | |

## Package

Directory `model/a1000/yolo26s-seg-a1000/`, compiled from [`conversion/configs/a1000/yolo26s-seg-a1000/segment.yaml`](../../../conversion/configs/a1000/yolo26s-seg-a1000/segment.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 10,899,776 | `8c0c794cd945456052d9eb370413da5f79fe9b7d0e6e84b5b5596722908c731f` |
| `yolo26s-seg.ModelGraph.bin` | 1,916 | `e53ff71fed51831add62c43603aa26e7a9fd99ef0d5ee3addfed83879d065d48` |
| `yolo26s-seg.ModelGraph.bin.txt` | 34,277 | `2fcde5d6e5e8a0b942d1b68223849de79218198e2c2ce85e73855e00f46524db` |
| `yolo26s-seg.meta` | 3,292 | `45a0ce166ce9cd0963613f843b5720ef141c895d92bc6242ea3711313aa93bad` |
| `yolo26s-seg.sdag.bin` | 285,952 | `d1d076a63cb7ebbdc2aa06341c13fd43caf084b61844fde5dc70ef8d0887aaed` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26s-seg
sh tools/benchmark.sh yolo26s-seg --chip a1000
```
