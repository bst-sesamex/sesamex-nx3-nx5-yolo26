# YOLO26 · `yolo26n-sem-c1200`

Semantic segmentation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26n-sem`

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
| Latency (median) | **13.211 ms** (rounds: 13.186, 13.213, 13.211 ms, 50 inferences per round) |
| Equivalent rate | **75.69 FPS** |
| Probe latency | 13.353 ms |
| NPU memory | 65.5 MiB (weights 1.6 MiB, internal 62.1 MiB, I/O 1.8 MiB) |
| Stability | 372 inferences in 5.00 s, 0 failures |
| Model UID | `0x1ca153f6` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x512x1024 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/yolo26n-sem-c1200/`, compiled from [`conversion/configs/c1200/yolo26n-sem-c1200/semseg.yaml`](../../../conversion/configs/c1200/yolo26n-sem-c1200/semseg.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 1,685,696 | `19baa38aac633f3699ecf25ec0a9343096dcbf86666607c8a2beddc9253debb1` |
| `yolo26n-sem.ModelGraph.bin` | 1,072 | `d7b0e820833037b85b792645ff27a281b8dc3d0fcdfd1b490c50c0022f9df6b7` |
| `yolo26n-sem.ModelGraph.bin.txt` | 18,980 | `f53e47cb43c2dcc464aa89d9bc255c68b60df40caab4a342571be9aa2c6caf8e` |
| `yolo26n-sem.meta` | 1,820 | `8df255a67a33db942fee9ac721cde611f763d654c48002ae7bb8079040c1dc40` |
| `yolo26n-sem.sdag.bin` | 96,512 | `e8757bb6e49ef09bde6deaca588764601cd260a086ea1cb2abfbf28fc59c8004` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26n-sem
sh tools/benchmark.sh yolo26n-sem --chip c1200
```
