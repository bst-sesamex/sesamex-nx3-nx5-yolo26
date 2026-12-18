# YOLO26 · `yolo26l-sem-a1000`

Semantic segmentation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26l-sem`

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
| Latency (median) | **92.982 ms** (rounds: 92.973, 92.982, 92.986 ms, 8 inferences per round) |
| Equivalent rate | **10.75 FPS** |
| Probe latency | 92.930 ms |
| NPU memory | 293.3 MiB (weights 16.3 MiB, internal 275.2 MiB, I/O 1.8 MiB) |
| Stability | 54 inferences in 5.05 s, 0 failures |
| Model UID | `0xe72a19e2` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x512x1024 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/yolo26l-sem-a1000/`, compiled from [`conversion/configs/a1000/yolo26l-sem-a1000/semseg.yaml`](../../../conversion/configs/a1000/yolo26l-sem-a1000/semseg.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 17,049,408 | `5eb10d3d43f35eb948aaa83a0e6efa51eb0e924b9d458021751c54ed8d9835e6` |
| `yolo26l-sem.ModelGraph.bin` | 1,956 | `528b6edc78c292f567616bf61f7543c755c61b5063efda905c0a3cacca95fdfb` |
| `yolo26l-sem.ModelGraph.bin.txt` | 35,286 | `95f0894946b2cd55091a6fa338e8f3e507b50cfd7731f54918751f359d3a421f` |
| `yolo26l-sem.meta` | 1,820 | `c8b567b417071c8d091eddda44f15f24bcd6023c3bfacc7ac6cc61ab2a4356a1` |
| `yolo26l-sem.sdag.bin` | 600,064 | `ab7ae56cbf3b4ab4f0bcabd23973be5d5f3d2978f73f35c1722a3ccfc1697f11` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26l-sem
sh tools/benchmark.sh yolo26l-sem --chip a1000
```
