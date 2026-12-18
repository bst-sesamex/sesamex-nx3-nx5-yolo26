# YOLO26 · `yolo26n-seg-c1200`

Instance segmentation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26n-seg`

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
| Latency (median) | **15.832 ms** (rounds: 15.832, 15.849, 15.829 ms, 20 inferences per round) |
| Equivalent rate | **63.17 FPS** |
| Probe latency | 16.105 ms |
| NPU memory | 72.7 MiB (weights 2.9 MiB, internal 65.0 MiB, I/O 4.8 MiB) |
| Stability | 311 inferences in 5.01 s, 0 failures |
| Model UID | `0x0832ac1d` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 4 tensors | | | |

## Package

Directory `model/c1200/yolo26n-seg-c1200/`, compiled from [`conversion/configs/c1200/yolo26n-seg-c1200/segment.yaml`](../../../conversion/configs/c1200/yolo26n-seg-c1200/segment.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 3,051,520 | `4c4f942be51a2e709e33385c138165ddaa63044bd64158031c517b78a252101b` |
| `yolo26n-seg.ModelGraph.bin` | 1,876 | `6764ae9fc38076676aeb0dc4fd67f6fa413d92c3ae3ed2ab460b4ffb3daae9b6` |
| `yolo26n-seg.ModelGraph.bin.txt` | 33,551 | `036ed1f0cf38d9341d7161b91c198ce62f3734ed1533f495bb1dcb0d5e74587e` |
| `yolo26n-seg.meta` | 3,286 | `4c5b66ba105f4463334348ddf2d35a739056b6c6a1ec4b4da58a8bc4116d2fee` |
| `yolo26n-seg.sdag.bin` | 163,584 | `7ad4c1a119f3d03d303daf78758eaa6f6e49595d07516701dee1f2bca10e2bdf` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26n-seg
sh tools/benchmark.sh yolo26n-seg --chip c1200
```
