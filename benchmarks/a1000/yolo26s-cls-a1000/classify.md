# YOLO26 · `yolo26s-cls-a1000`

Image classification · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26s-cls`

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
| Latency (median) | **4.731 ms** (rounds: 4.733, 4.731, 4.724 ms, 50 inferences per round) |
| Equivalent rate | **211.39 FPS** |
| Probe latency | 4.728 ms |
| NPU memory | 14.7 MiB (weights 7.8 MiB, internal 6.7 MiB, I/O 0.1 MiB) |
| Stability | 1049 inferences in 5.00 s, 0 failures |
| Model UID | `0x1e07b24b` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x224x224 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/yolo26s-cls-a1000/`, compiled from [`conversion/configs/a1000/yolo26s-cls-a1000/classify.yaml`](../../../conversion/configs/a1000/yolo26s-cls-a1000/classify.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 8,192,512 | `7cf3945f1726b706559c351ec02002ed09af5003211ab0ac842a0c7185d7c52f` |
| `yolo26s-cls.ModelGraph.bin` | 708 | `952b9cbd088e3346eb6bcb9d85c61b9ad32b89f3ae21162323118298cb809383` |
| `yolo26s-cls.ModelGraph.bin.txt` | 12,374 | `64974ba0f12952d8f7db4447c53ec1f3b40e9e2b97ca5edca95e46e5814594d4` |
| `yolo26s-cls.meta` | 1,564 | `21ce324e7fa60613a9dae221b5e44bcff9d865974b9daf4f7b2cf100119fd451` |
| `yolo26s-cls.sdag.bin` | 72,960 | `2f7cdea83e2b45b9e3ab541bb41c5ffc818dd8433a2e6c626b70c8b843c9f259` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26s-cls
sh tools/benchmark.sh yolo26s-cls --chip a1000
```
