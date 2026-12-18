# YOLO26 · `yolo26x-pose-part2-c1200`

Pose estimation · NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolo26x-pose`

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
| Latency (median) | **34.186 ms** (rounds: 34.210, 34.186, 34.186 ms, 20 inferences per round) |
| Equivalent rate | **29.25 FPS** |
| Probe latency | 34.225 ms |
| NPU memory | 220.6 MiB (weights 31.5 MiB, internal 181.4 MiB, I/O 7.7 MiB) |
| Stability | 142 inferences in 5.01 s, 0 failures |
| `yolo26x-pose` (each package once) | **71.569 ms / 13.97 FPS** |
| Model UID | `0x607a425f` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape | Type | Format | Layout |
|-|-|-|-|-|
| input `/model.4/cv2/act/Mul_output_0` | 1x768x80x80 | INT8 | DEFAULT | DWH |
| input `/model.6/cv2/act/Mul_output_0` | 1x768x40x40 | INT8 | DEFAULT | DWH |
| input `/model.9/Add_output_0` | 1x768x20x20 | INT8 | DEFAULT | DWH |
| outputs | 3 tensors | | | |

## Package

Directory `model/c1200/yolo26x-pose-part2-c1200/`, compiled from [`conversion/configs/c1200/yolo26x-pose-part2-c1200/pose.yaml`](../../../conversion/configs/c1200/yolo26x-pose-part2-c1200/pose.yaml).

| File | Size (bytes) | SHA256 |
|-|-:|-|
| `weights.bin` | 33,048,448 | `bc3f927ed1db0176b405a8d20d956fa2df4137caf9875b45f74f917787abaac3` |
| `yolo26x-pose-part2.ModelGraph.bin` | 1,700 | `999985d38fafb73e9cc0a2e29073fb9a988aa7c03343936e37450b54056b86ae` |
| `yolo26x-pose-part2.ModelGraph.bin.txt` | 30,367 | `19c81a48d7080611d96aa9f2e15929bd991b0b7c1a64f729d8a5a1c02d1514ff` |
| `yolo26x-pose-part2.meta` | 3,885 | `526532435a083ad8570bf161171e11063a33750897fdef5ce2c598a6f6584f58` |
| `yolo26x-pose-part2.sdag.bin` | 160,512 | `8bffb627613ebb48508ed5b90aa8de76b1f013ab5aef996b774bb42d763601a2` |

## Reproduce

On the board, from the repository root:

```bash
sh tools/verify.sh --chip c1200 yolo26x-pose
sh tools/benchmark.sh yolo26x-pose --chip c1200
```
