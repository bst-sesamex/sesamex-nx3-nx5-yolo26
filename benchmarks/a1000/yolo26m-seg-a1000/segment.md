# YOLO26 · `yolo26m-seg-a1000`

Instance segmentation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26m-seg`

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
| Latency (median) | **67.528 ms** (rounds: 67.528, 67.504, 67.581 ms, 20 inferences per round) |
| Equivalent rate | **14.81 FPS** |
| Probe latency | 67.534 ms |
| NPU memory | 241.5 MiB (weights 23.1 MiB, internal 213.6 MiB, I/O 4.8 MiB) |
| Stability | 74 inferences in 5.04 s, 0 failures |
| Model UID | `0x9e1cd3a1` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 4 tensors | | | |

## Package

Directory `model/a1000/yolo26m-seg-a1000/`, compiled from [`conversion/configs/a1000/yolo26m-seg-a1000/segment.yaml`](../../../conversion/configs/a1000/yolo26m-seg-a1000/segment.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 24,237,248 | `e9118ccdbae318745c41a2b7cd3f17336f21331ceda6bb56bc7e59c95871c714` |
| `yolo26m-seg.ModelGraph.bin` | 2,060 | `c3afe54a962a6dac8f647f8578261789905822906ed2eece32ea62ee9a23b5e0` |
| `yolo26m-seg.ModelGraph.bin.txt` | 36,943 | `439e4d071c2594cf9dac8fd8d82d68df8b81f93d5af15194d704236f3cae929e` |
| `yolo26m-seg.meta` | 3,292 | `b0e6e2d26cc2c8d7bd732568b51c6e07dde254b37368c6565e158b4e07b9908b` |
| `yolo26m-seg.sdag.bin` | 397,056 | `8aa5446c57408e3cf42da5096d54efa84929ce76e7c731a27a9479211e26b9bb` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26m-seg
sh tools/benchmark.sh yolo26m-seg --chip a1000
```
