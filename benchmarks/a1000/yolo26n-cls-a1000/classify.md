# YOLO26 · `yolo26n-cls-a1000`

Image classification · NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolo26n-cls`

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
| Latency (median) | **4.044 ms** (rounds: 4.048, 4.044, 4.043 ms, 50 inferences per round) |
| Equivalent rate | **247.27 FPS** |
| Probe latency | 4.049 ms |
| NPU memory | 7.8 MiB (weights 4.0 MiB, internal 3.6 MiB, I/O 0.1 MiB) |
| Stability | 1222 inferences in 5.00 s, 0 failures |
| Model UID | `0x526bbc5c` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x224x224 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/a1000/yolo26n-cls-a1000/`, compiled from [`conversion/configs/a1000/yolo26n-cls-a1000/classify.yaml`](../../../conversion/configs/a1000/yolo26n-cls-a1000/classify.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 4,225,088 | `67e0abd0713156e9620d8a38c7ec0985915ce7e36a3129c491e93a34875f43a7` |
| `yolo26n-cls.ModelGraph.bin` | 708 | `952b9cbd088e3346eb6bcb9d85c61b9ad32b89f3ae21162323118298cb809383` |
| `yolo26n-cls.ModelGraph.bin.txt` | 12,374 | `64974ba0f12952d8f7db4447c53ec1f3b40e9e2b97ca5edca95e46e5814594d4` |
| `yolo26n-cls.meta` | 1,565 | `c88304d34ebaca68d4600a24b2b693beb46d4a22281b3295b0123e19ea3b4ddc` |
| `yolo26n-cls.sdag.bin` | 70,400 | `a6843a2c6ea2ec51091b838f455851e40d316e09ee76ecc787e9bb530fa179c1` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip a1000 yolo26n-cls
sh tools/benchmark.sh yolo26n-cls --chip a1000
```
