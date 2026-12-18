# YOLO26 · `yolo26m-cls-c1200`

Image classification · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26m-cls`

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
| Latency (median) | **4.438 ms** (rounds: 4.433, 4.447, 4.438 ms, 50 inferences per round) |
| Equivalent rate | **225.35 FPS** |
| Probe latency | 4.439 ms |
| NPU memory | 26.9 MiB (weights 12.5 MiB, internal 14.3 MiB, I/O 0.1 MiB) |
| Stability | 1121 inferences in 5.00 s, 0 failures |
| Model UID | `0x4cd11626` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x224x224 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/yolo26m-cls-c1200/`, compiled from [`conversion/configs/c1200/yolo26m-cls-c1200/classify.yaml`](../../../conversion/configs/c1200/yolo26m-cls-c1200/classify.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 13,112,128 | `fb727d8612d474f133cc5d815c89df54f0b2f89068bf50b9f595f9f3203ba46c` |
| `yolo26m-cls.ModelGraph.bin` | 836 | `8b390ce98a55fb0aca13fe05d9cd05ea7d482b21c1748e3ec10c5abfc6a73929` |
| `yolo26m-cls.ModelGraph.bin.txt` | 14,696 | `23b5d23c121f275bd2d58436221d4587fe4a48a2b11b2f2ef2c3740fd6fd6466` |
| `yolo26m-cls.meta` | 1,566 | `22c7ec404abc68dc0808e58ecd1c1f829eef8f793463ba7f0353d76c308d5a71` |
| `yolo26m-cls.sdag.bin` | 76,288 | `7783aa79a4264506a39241a44cc4a2d44dea7f9224f2df337bfbd018b4ec9fa6` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26m-cls
sh tools/benchmark.sh yolo26m-cls --chip c1200
```
