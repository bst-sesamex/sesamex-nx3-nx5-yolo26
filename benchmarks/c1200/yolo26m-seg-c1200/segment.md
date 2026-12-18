# YOLO26 · `yolo26m-seg-c1200`

Instance segmentation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26m-seg`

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
| Latency (median) | **37.529 ms** (rounds: 37.552, 37.529, 37.522 ms, 20 inferences per round) |
| Equivalent rate | **26.65 FPS** |
| Probe latency | 37.560 ms |
| NPU memory | 239.0 MiB (weights 23.1 MiB, internal 211.1 MiB, I/O 4.8 MiB) |
| Stability | 133 inferences in 5.03 s, 0 failures |
| Model UID | `0x6360fcf4` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 4 tensors | | | |

## Package

Directory `model/c1200/yolo26m-seg-c1200/`, compiled from [`conversion/configs/c1200/yolo26m-seg-c1200/segment.yaml`](../../../conversion/configs/c1200/yolo26m-seg-c1200/segment.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 24,237,248 | `29a458cf3705265fc8765cbb1fdfc0747a49960c732ca028b7afb44753028370` |
| `yolo26m-seg.ModelGraph.bin` | 2,020 | `35c33166fa40db202c6a45b03ac7e344073a80020f83f3dcfaaf71cbe3f4f813` |
| `yolo26m-seg.ModelGraph.bin.txt` | 36,217 | `c9cd6e583cffa145a90bc9a95df5562f64daa43d63d688a4083f55e85e37191a` |
| `yolo26m-seg.meta` | 3,289 | `6b0e10e5ed28b5a78c4842209ce5fe4814c07a86f1835e561cd148942033037c` |
| `yolo26m-seg.sdag.bin` | 180,224 | `f20abb9bf2db114ae0b4546bdf05882efadbded68dfbac82efa31fca0132fd8d` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26m-seg
sh tools/benchmark.sh yolo26m-seg --chip c1200
```
