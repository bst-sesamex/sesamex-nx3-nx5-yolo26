# YOLO26 · `yolo26s-sem-a1000`

Semantic segmentation · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26s-sem`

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
| Latency (median) | **38.920 ms** (rounds: 38.936, 38.920, 38.912 ms, 20 inferences per round) |
| Equivalent rate | **25.69 FPS** |
| Probe latency | 38.915 ms |
| NPU memory | 105.0 MiB (weights 6.1 MiB, internal 97.2 MiB, I/O 1.8 MiB) |
| Stability | 128 inferences in 5.04 s, 0 failures |
| Model UID | `0x0ad02e5b` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x512x1024 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/yolo26s-sem-a1000/`, compiled from [`conversion/configs/a1000/yolo26s-sem-a1000/semseg.yaml`](../../../conversion/configs/a1000/yolo26s-sem-a1000/semseg.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 6,392,192 | `f7e7ce5415b46c9d0cc4774af02c4c3fc5e74e3a6ef78007777cb6dc740f787a` |
| `yolo26s-sem.ModelGraph.bin` | 1,072 | `d7b0e820833037b85b792645ff27a281b8dc3d0fcdfd1b490c50c0022f9df6b7` |
| `yolo26s-sem.ModelGraph.bin.txt` | 18,980 | `f53e47cb43c2dcc464aa89d9bc255c68b60df40caab4a342571be9aa2c6caf8e` |
| `yolo26s-sem.meta` | 1,821 | `a186a19abbc608e8bce4793982a4c20c415c0b80280b58586569d7bfd700676f` |
| `yolo26s-sem.sdag.bin` | 226,560 | `a60e81d4191fec60093a6469e54bed8abdf806ebc2e0f34a9f7bb53b45295530` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26s-sem
sh tools/benchmark.sh yolo26s-sem --chip a1000
```
