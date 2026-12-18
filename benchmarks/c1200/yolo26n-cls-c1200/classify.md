# YOLO26 · `yolo26n-cls-c1200`

Image classification · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26n-cls`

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
| Latency (median) | **2.260 ms** (rounds: 2.260, 2.266, 2.242 ms, 50 inferences per round) |
| Equivalent rate | **442.39 FPS** |
| Probe latency | 2.269 ms |
| NPU memory | 8.6 MiB (weights 4.0 MiB, internal 4.5 MiB, I/O 0.1 MiB) |
| Stability | 2197 inferences in 5.00 s, 0 failures |
| Model UID | `0x9d92cfc4` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `images` | 1x3x224x224 | INT8 | DEFAULT | WHD |
| outputs | 1 tensor | | | |

## Package

Directory `model/c1200/yolo26n-cls-c1200/`, compiled from [`conversion/configs/c1200/yolo26n-cls-c1200/classify.yaml`](../../../conversion/configs/c1200/yolo26n-cls-c1200/classify.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 4,217,344 | `126e6aabf2fad2a19651c44c75d0b61e079eaf2fe4d9914e10893a02c4fa6f0d` |
| `yolo26n-cls.ModelGraph.bin` | 692 | `bc8432eab728fff068c507a17c4a2ee7c15f12a493715d17ca83ad9b021f60b2` |
| `yolo26n-cls.ModelGraph.bin.txt` | 12,090 | `2edcee5ae67a6a52aa852a50f796f62ba7a933ebb505037418bb4199acab9d6a` |
| `yolo26n-cls.meta` | 1,563 | `4f17863c3e1719204f28c6095343caba72f10a4186631627568b3ab94c85da55` |
| `yolo26n-cls.sdag.bin` | 60,672 | `1d48f6d239a7fd444cdc9aeeb770162a6d890860afcd710f73da8627e9906038` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26n-cls
sh tools/benchmark.sh yolo26n-cls --chip c1200
```
