# YOLO26 · `yolo26n-depth-c1200`

Depth estimation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26n-depth`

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
| Latency (median) | **28.029 ms** (rounds: 28.009, 28.045, 28.029 ms, 20 inferences per round) |
| Equivalent rate | **35.68 FPS** |
| Probe latency | 28.152 ms |
| NPU memory | 89.8 MiB (weights 5.2 MiB, internal 70.9 MiB, I/O 13.7 MiB) |
| Stability | 176 inferences in 5.02 s, 0 failures |
| Model UID | `0x88409075` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x640x640 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/yolo26n-depth-c1200/`, compiled from [`conversion/configs/c1200/yolo26n-depth-c1200/depth.yaml`](../../../conversion/configs/c1200/yolo26n-depth-c1200/depth.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 5,401,344 | `52e7c66698ef846344553108dadd7155238cea039fe7bf9f22b88b3b74c5fd00` |
| `yolo26n-depth.ModelGraph.bin` | 1,576 | `695c8d643aab4d8703b4ad070ccde2ed1dcd05b058e5795634e107083c5eb2c7` |
| `yolo26n-depth.ModelGraph.bin.txt` | 28,238 | `080fc094cfb678352ec2915f242b99ee311c063dcbe23b9839360f3d34e28fc0` |
| `yolo26n-depth.meta` | 1,572 | `e93d85bd1bb22523712702805c766290f64dcd63dcc89e4e9d56e857aad015a2` |
| `yolo26n-depth.sdag.bin` | 140,032 | `5e53abe96573e5cb455fdb6cb70e9c298b18d1990ee3ee089b72de55b1e65581` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26n-depth
sh tools/benchmark.sh yolo26n-depth --chip c1200
```
