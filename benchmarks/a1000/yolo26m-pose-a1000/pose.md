# YOLO26 · `yolo26m-pose-a1000`

Pose estimation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26m-pose`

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
| Latency (median) | **59.507 ms** (rounds: 59.507, 59.507, 59.499 ms, 20 inferences per round) |
| Equivalent rate | **16.80 FPS** |
| Probe latency | 59.554 ms |
| NPU memory | 221.4 MiB (weights 21.4 MiB, internal 197.3 MiB, I/O 2.7 MiB) |
| Stability | 84 inferences in 5.03 s, 0 failures |
| Model UID | `0xebbb01b1` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 3 tensors | | | |

## Package

Directory `model/a1000/yolo26m-pose-a1000/`, compiled from [`conversion/configs/a1000/yolo26m-pose-a1000/pose.yaml`](../../../conversion/configs/a1000/yolo26m-pose-a1000/pose.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 22,424,000 | `e54db3cd36bd6e5f4c6ec0deefdc0a5cb4e51c7cd69d154b5437108330de6e1a` |
| `yolo26m-pose.ModelGraph.bin` | 1,980 | `f3bb808c4392588f6c32742161ef9aa9a9c1c37218b236cbdaf15c39e3da0c8e` |
| `yolo26m-pose.ModelGraph.bin.txt` | 35,489 | `30ca1c1a5485431346a8b1dd47645f7f5739c3310436afba9b5f9f1f3310d753` |
| `yolo26m-pose.meta` | 2,707 | `85777709992b1161af1d8892ea0d7fdb7d986e5e9eea189076c0071b80b8d4b4` |
| `yolo26m-pose.sdag.bin` | 392,704 | `759f6a63c4fcc664632c16dca979da24af22ef610776147aab65baf1961043ad` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26m-pose
sh tools/benchmark.sh yolo26m-pose --chip a1000
```
