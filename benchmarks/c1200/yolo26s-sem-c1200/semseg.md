# YOLO26 · `yolo26s-sem-c1200`

Semantic segmentation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26s-sem`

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
| Latency (median) | **19.553 ms** (rounds: 19.553, 19.584, 19.548 ms, 20 inferences per round) |
| Equivalent rate | **51.14 FPS** |
| Probe latency | 19.712 ms |
| NPU memory | 109.3 MiB (weights 6.1 MiB, internal 101.4 MiB, I/O 1.8 MiB) |
| Stability | 253 inferences in 5.01 s, 0 failures |
| Model UID | `0xf25fe360` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x512x1024 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/yolo26s-sem-c1200/`, compiled from [`conversion/configs/c1200/yolo26s-sem-c1200/semseg.yaml`](../../../conversion/configs/c1200/yolo26s-sem-c1200/semseg.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 6,392,192 | `f9901e4a4744c26404b33910bff2768d0b3d1481d35984261055c395aea0787b` |
| `yolo26s-sem.ModelGraph.bin` | 1,072 | `d7b0e820833037b85b792645ff27a281b8dc3d0fcdfd1b490c50c0022f9df6b7` |
| `yolo26s-sem.ModelGraph.bin.txt` | 18,980 | `f53e47cb43c2dcc464aa89d9bc255c68b60df40caab4a342571be9aa2c6caf8e` |
| `yolo26s-sem.meta` | 1,819 | `918b56de6fa7ea754f11874998eafb690ccf473f2cdb22bafcdefce5822e124c` |
| `yolo26s-sem.sdag.bin` | 97,536 | `9c76b7ca67d08fb86d93f294aa6520fd51fb6a10f7792c5eba9e9f0f12f514a2` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26s-sem
sh tools/benchmark.sh yolo26s-sem --chip c1200
```
