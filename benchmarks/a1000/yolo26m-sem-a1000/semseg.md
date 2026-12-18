# YOLO26 · `yolo26m-sem-a1000`

Semantic segmentation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26m-sem`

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
| Latency (median) | **62.180 ms** (rounds: 62.218, 62.164, 62.180 ms, 20 inferences per round) |
| Equivalent rate | **16.08 FPS** |
| Probe latency | 62.148 ms |
| NPU memory | 219.2 MiB (weights 12.7 MiB, internal 204.7 MiB, I/O 1.8 MiB) |
| Stability | 80 inferences in 5.02 s, 0 failures |
| Model UID | `0xa57446da` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x512x1024 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/yolo26m-sem-a1000/`, compiled from [`conversion/configs/a1000/yolo26m-sem-a1000/semseg.yaml`](../../../conversion/configs/a1000/yolo26m-sem-a1000/semseg.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 13,362,432 | `dc17cdc04b09c833d616407023dafdf367e7a2dec0fd39abf50e43ceec6f7497` |
| `yolo26m-sem.ModelGraph.bin` | 1,216 | `a9f4b5654b616561524a866cb8cefa0ec06499b073e21def2da27151fdd6a740` |
| `yolo26m-sem.ModelGraph.bin.txt` | 21,644 | `4c1d5bb546b583efc593f47c1da99713011cd9f37b195b91280feab86a3d53ba` |
| `yolo26m-sem.meta` | 1,820 | `f278997418da255626cbbbcf21d30a7f8f282db2657cf3484448c7a1fdead8d8` |
| `yolo26m-sem.sdag.bin` | 365,056 | `e62855ee197268224857a1bcbedefc3152c8026934f9e6b098da493879b347fb` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26m-sem
sh tools/benchmark.sh yolo26m-sem --chip a1000
```
