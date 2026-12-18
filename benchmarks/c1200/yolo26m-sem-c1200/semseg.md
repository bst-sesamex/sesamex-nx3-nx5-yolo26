# YOLO26 · `yolo26m-sem-c1200`

Semantic segmentation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26m-sem`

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
| Latency (median) | **31.997 ms** (rounds: 31.997, 31.978, 32.002 ms, 20 inferences per round) |
| Equivalent rate | **31.25 FPS** |
| Probe latency | 31.931 ms |
| NPU memory | 221.4 MiB (weights 12.7 MiB, internal 206.9 MiB, I/O 1.8 MiB) |
| Stability | 155 inferences in 5.00 s, 0 failures |
| Model UID | `0xa6a09b01` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x512x1024 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/yolo26m-sem-c1200/`, compiled from [`conversion/configs/c1200/yolo26m-sem-c1200/semseg.yaml`](../../../conversion/configs/c1200/yolo26m-sem-c1200/semseg.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 13,362,432 | `c3d41ced5e03d3df5e4abad9a9121e1c820d79ad748cbd557ab1d600ad8177cf` |
| `yolo26m-sem.ModelGraph.bin` | 1,216 | `a9f4b5654b616561524a866cb8cefa0ec06499b073e21def2da27151fdd6a740` |
| `yolo26m-sem.ModelGraph.bin.txt` | 21,644 | `4c1d5bb546b583efc593f47c1da99713011cd9f37b195b91280feab86a3d53ba` |
| `yolo26m-sem.meta` | 1,817 | `097dfee4c7e98aaf01f41d62371a0f9ddbce69929cbd4fafe1609f12e1891422` |
| `yolo26m-sem.sdag.bin` | 111,360 | `75dbd2f2d745156c1bbab69d94bf572e910f43902d57cbac58a392207d9189e0` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26m-sem
sh tools/benchmark.sh yolo26m-sem --chip c1200
```
