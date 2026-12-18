# YOLO26 · `yolo26s-depth-a1000`

Depth estimation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26s-depth`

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
| Latency (median) | **55.955 ms** (rounds: 55.955, 55.944, 55.991 ms, 20 inferences per round) |
| Equivalent rate | **17.87 FPS** |
| Probe latency | 55.953 ms |
| NPU memory | 122.5 MiB (weights 11.8 MiB, internal 97.0 MiB, I/O 13.7 MiB) |
| Stability | 88 inferences in 5.00 s, 0 failures |
| Model UID | `0xb0baebf8` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/yolo26s-depth-a1000/`, compiled from [`conversion/configs/a1000/yolo26s-depth-a1000/depth.yaml`](../../../conversion/configs/a1000/yolo26s-depth-a1000/depth.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 12,346,880 | `25f850f02d92bf0790c3e2e2e573d923e6a7c8932a9bfdb8ff2d353c67caeb74` |
| `yolo26s-depth.ModelGraph.bin` | 1,576 | `efd433cd5a92131a0e4fb7960f4b24b52e670f465602ccf1bea6e1fef4fe82fd` |
| `yolo26s-depth.ModelGraph.bin.txt` | 28,239 | `8414ff8c4e89cd0357021883b2cd17b7c8c7611405996e323c2eba17611f740d` |
| `yolo26s-depth.meta` | 1,577 | `b99d3cfd672abb3a1c18346df505a1baea8f786a049816188b2b953416e3f290` |
| `yolo26s-depth.sdag.bin` | 258,048 | `9bb5e5b6bc4634cbc2c5f94f9d3dfd19858b720356250221a22f0efabc339fdb` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26s-depth
sh tools/benchmark.sh yolo26s-depth --chip a1000
```
