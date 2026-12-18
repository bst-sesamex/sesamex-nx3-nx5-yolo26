# YOLO26 · `yolo26n-sem-a1000`

Semantic segmentation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26n-sem`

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
| Latency (median) | **31.420 ms** (rounds: 31.418, 31.420, 31.430 ms, 20 inferences per round) |
| Equivalent rate | **31.83 FPS** |
| Probe latency | 31.407 ms |
| NPU memory | 52.3 MiB (weights 1.6 MiB, internal 49.0 MiB, I/O 1.8 MiB) |
| Stability | 158 inferences in 5.03 s, 0 failures |
| Model UID | `0x55fc0003` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x512x1024 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/yolo26n-sem-a1000/`, compiled from [`conversion/configs/a1000/yolo26n-sem-a1000/semseg.yaml`](../../../conversion/configs/a1000/yolo26n-sem-a1000/semseg.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 1,685,696 | `7487c995a003e85d92f7384f3f13ddba194f7ede7e39cc458696bb76d77129f2` |
| `yolo26n-sem.ModelGraph.bin` | 1,072 | `d7b0e820833037b85b792645ff27a281b8dc3d0fcdfd1b490c50c0022f9df6b7` |
| `yolo26n-sem.ModelGraph.bin.txt` | 18,980 | `f53e47cb43c2dcc464aa89d9bc255c68b60df40caab4a342571be9aa2c6caf8e` |
| `yolo26n-sem.meta` | 1,824 | `fe3b61251b1142c40bdc267d3fae178e53a9efee4735f04414dd5817741566f9` |
| `yolo26n-sem.sdag.bin` | 225,536 | `f720c164c2851e9dd0882e3800a0a26e2a9569a3365de084b2416b85f108cf16` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26n-sem
sh tools/benchmark.sh yolo26n-sem --chip a1000
```
