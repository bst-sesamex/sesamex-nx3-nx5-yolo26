# YOLO26 · `yolo26n-pose-a1000`

Pose estimation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26n-pose`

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
| Latency (median) | **31.680 ms** (rounds: 31.673, 31.680, 31.684 ms, 20 inferences per round) |
| Equivalent rate | **31.57 FPS** |
| Probe latency | 31.696 ms |
| NPU memory | 56.9 MiB (weights 3.2 MiB, internal 51.0 MiB, I/O 2.7 MiB) |
| Stability | 157 inferences in 5.03 s, 0 failures |
| Model UID | `0x8501203a` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26n-pose-a1000/`, compiled from [`conversion/configs/a1000/yolo26n-pose-a1000/pose.yaml`](../../../conversion/configs/a1000/yolo26n-pose-a1000/pose.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 3,348,096 | `24adbb72e3fac52ef6451d446c3553f570d14ae91c99351149b2aa03b5c44342` |
| `yolo26n-pose.ModelGraph.bin` | 1,836 | `7d4e667c9a2f5b0fa73bd73a8448444142fa64804ef939f5d0d98ada236d081f` |
| `yolo26n-pose.ModelGraph.bin.txt` | 32,822 | `a7ab4579586b8a6775b719fa37187e5320b6adacae7679976e5a04599995565a` |
| `yolo26n-pose.meta` | 2,704 | `966b98d35a578f82d1ec131933a7cb9d7b4329f91e3704f95fda93ec3190e908` |
| `yolo26n-pose.sdag.bin` | 279,552 | `efbb3602841b370c8eada41b7d82eea919536d6072d6f988f2ea9084a289a498` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26n-pose
sh tools/benchmark.sh yolo26n-pose --chip a1000
```
