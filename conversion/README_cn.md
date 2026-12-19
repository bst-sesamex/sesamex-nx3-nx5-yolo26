[English](./README.md) | 简体中文

# YOLO26 模型转换

`model/` 下的模型包由 `configs/` 中的配置经 BSTNNX 8.3.1 工具链（`bstnnx_run`，编译器版本 `8.3.1-de1720ad`）编译得到。训练代码不包含在本仓库中。

## 步骤

1. **浮点模型**：各发布模型包对应的浮点 ONNX 均归档在 `assets/` 下，配置中的 `model_path` 指向对应路径。
2. **校准数据**：校准数据集不随仓库提供，请按目标配置中 `input_data_set_path` 指定路径准备。
3. **编译**　在已安装 BSTNNX 8.3.1 的主机环境中，从仓库根目录执行以下命令。

```bash
cd conversion
bstnnx_run --config configs/c1200/yolo26l-cls-c1200/classify.yaml
```

4. **验证产物**　将新生成的模型包保存在独立目录中验证，保留发布包及原始校验值。维护者发布新版本时再一起更新模型、配置、校验清单和测试报告。

## 编译配置

| 平台 | 包目录 | 配置 | 浮点模型（`model_path`） | 随附 | 校准输入 |
|-|-|-|-|-|-|
| NX-3000-D008-M | `yolo26n-det-a1000` | [configs/a1000/yolo26n-det-a1000/detect.yaml](configs/a1000/yolo26n-det-a1000/detect.yaml) | `./assets/yolo26n-det/yolo26n-det-bst.onnx` | 是 | `./calibration_npy/yolo26n-det-a1000` |
| NX-5000-D016-M | `yolo26n-det-c1200` | [configs/c1200/yolo26n-det-c1200/detect.yaml](configs/c1200/yolo26n-det-c1200/detect.yaml) | `./assets/yolo26n-det/yolo26n-det-bst.onnx` | 是 | `./calibration_npy/yolo26n-det-c1200` |
| NX-3000-D008-M | `yolo26s-det-a1000` | [configs/a1000/yolo26s-det-a1000/detect.yaml](configs/a1000/yolo26s-det-a1000/detect.yaml) | `./assets/yolo26s-det/yolo26s-det-bst.onnx` | 是 | `./calibration_npy/yolo26s-det-a1000` |
| NX-5000-D016-M | `yolo26s-det-c1200` | [configs/c1200/yolo26s-det-c1200/detect.yaml](configs/c1200/yolo26s-det-c1200/detect.yaml) | `./assets/yolo26s-det/yolo26s-det-bst.onnx` | 是 | `./calibration_npy/yolo26s-det-c1200` |
| NX-3000-D008-M | `yolo26m-det-a1000` | [configs/a1000/yolo26m-det-a1000/detect.yaml](configs/a1000/yolo26m-det-a1000/detect.yaml) | `./assets/yolo26m-det/yolo26m-det-bst.onnx` | 是 | `./calibration_npy/yolo26m-det-a1000` |
| NX-5000-D016-M | `yolo26m-det-c1200` | [configs/c1200/yolo26m-det-c1200/detect.yaml](configs/c1200/yolo26m-det-c1200/detect.yaml) | `./assets/yolo26m-det/yolo26m-det-bst.onnx` | 是 | `./calibration_npy/yolo26m-det-c1200` |
| NX-3000-D008-M | `yolo26l-det-part1-a1000` | [configs/a1000/yolo26l-det-part1-a1000/detect.yaml](configs/a1000/yolo26l-det-part1-a1000/detect.yaml) | `./assets/yolo26l-det/yolo26l-det-part1.onnx` | 是 | `./calibration_npy/yolo26l-det-part1-a1000` |
| NX-3000-D008-M | `yolo26l-det-part2-a1000` | [configs/a1000/yolo26l-det-part2-a1000/detect.yaml](configs/a1000/yolo26l-det-part2-a1000/detect.yaml) | `./assets/yolo26l-det/yolo26l-det-part2.onnx` | 是 | `./calibration_npy/yolo26l-det-part2-a1000` |
| NX-5000-D016-M | `yolo26l-det-part1-c1200` | [configs/c1200/yolo26l-det-part1-c1200/detect.yaml](configs/c1200/yolo26l-det-part1-c1200/detect.yaml) | `./assets/yolo26l-det/yolo26l-det-part1.onnx` | 是 | `./calibration_npy/yolo26l-det-part1-c1200` |
| NX-5000-D016-M | `yolo26l-det-part2-c1200` | [configs/c1200/yolo26l-det-part2-c1200/detect.yaml](configs/c1200/yolo26l-det-part2-c1200/detect.yaml) | `./assets/yolo26l-det/yolo26l-det-part2.onnx` | 是 | `./calibration_npy/yolo26l-det-part2-c1200` |
| NX-3000-D008-M | `yolo26x-det-part1-a1000` | [configs/a1000/yolo26x-det-part1-a1000/detect.yaml](configs/a1000/yolo26x-det-part1-a1000/detect.yaml) | `./assets/yolo26x-det/yolo26x-det-part1.onnx` | 是 | `./calibration_npy/yolo26x-det-part1-a1000` |
| NX-3000-D008-M | `yolo26x-det-part2-a1000` | [configs/a1000/yolo26x-det-part2-a1000/detect.yaml](configs/a1000/yolo26x-det-part2-a1000/detect.yaml) | `./assets/yolo26x-det/yolo26x-det-part2.onnx` | 是 | `./calibration_npy/yolo26x-det-part2-a1000` |
| NX-5000-D016-M | `yolo26x-det-part1-c1200` | [configs/c1200/yolo26x-det-part1-c1200/detect.yaml](configs/c1200/yolo26x-det-part1-c1200/detect.yaml) | `./assets/yolo26x-det/yolo26x-det-part1.onnx` | 是 | `./calibration_npy/yolo26x-det-part1-c1200` |
| NX-5000-D016-M | `yolo26x-det-part2-c1200` | [configs/c1200/yolo26x-det-part2-c1200/detect.yaml](configs/c1200/yolo26x-det-part2-c1200/detect.yaml) | `./assets/yolo26x-det/yolo26x-det-part2.onnx` | 是 | `./calibration_npy/yolo26x-det-part2-c1200` |
| NX-3000-D008-M | `yolo26n-seg-a1000` | [configs/a1000/yolo26n-seg-a1000/segment.yaml](configs/a1000/yolo26n-seg-a1000/segment.yaml) | `./assets/yolo26n-seg/yolo26n-seg.onnx` | 是 | `./calibration_npy/yolo26n-seg` |
| NX-5000-D016-M | `yolo26n-seg-c1200` | [configs/c1200/yolo26n-seg-c1200/segment.yaml](configs/c1200/yolo26n-seg-c1200/segment.yaml) | `./assets/yolo26n-seg/yolo26n-seg.onnx` | 是 | `./calibration_npy/yolo26n-seg` |
| NX-3000-D008-M | `yolo26s-seg-a1000` | [configs/a1000/yolo26s-seg-a1000/segment.yaml](configs/a1000/yolo26s-seg-a1000/segment.yaml) | `./assets/yolo26s-seg/yolo26s-seg.onnx` | 是 | `./calibration_npy/yolo26s-seg` |
| NX-5000-D016-M | `yolo26s-seg-c1200` | [configs/c1200/yolo26s-seg-c1200/segment.yaml](configs/c1200/yolo26s-seg-c1200/segment.yaml) | `./assets/yolo26s-seg/yolo26s-seg.onnx` | 是 | `./calibration_npy/yolo26s-seg` |
| NX-3000-D008-M | `yolo26m-seg-a1000` | [configs/a1000/yolo26m-seg-a1000/segment.yaml](configs/a1000/yolo26m-seg-a1000/segment.yaml) | `./assets/yolo26m-seg/yolo26m-seg.onnx` | 是 | `./calibration_npy/yolo26m-seg` |
| NX-5000-D016-M | `yolo26m-seg-c1200` | [configs/c1200/yolo26m-seg-c1200/segment.yaml](configs/c1200/yolo26m-seg-c1200/segment.yaml) | `./assets/yolo26m-seg/yolo26m-seg.onnx` | 是 | `./calibration_npy/yolo26m-seg` |
| NX-3000-D008-M | `yolo26l-seg-part1-a1000` | [configs/a1000/yolo26l-seg-part1-a1000/segment.yaml](configs/a1000/yolo26l-seg-part1-a1000/segment.yaml) | `./assets/yolo26l-seg/yolo26l-seg-part1.onnx` | 是 | `./calib_npy` |
| NX-3000-D008-M | `yolo26l-seg-part2-a1000` | [configs/a1000/yolo26l-seg-part2-a1000/segment.yaml](configs/a1000/yolo26l-seg-part2-a1000/segment.yaml) | `./assets/yolo26l-seg/yolo26l-seg-part2.onnx` | 是 | `./calib_npy_l/f80` |
| NX-5000-D016-M | `yolo26l-seg-part1-c1200` | [configs/c1200/yolo26l-seg-part1-c1200/segment.yaml](configs/c1200/yolo26l-seg-part1-c1200/segment.yaml) | `./assets/yolo26l-seg/yolo26l-seg-part1.onnx` | 是 | `./calib_npy` |
| NX-5000-D016-M | `yolo26l-seg-part2-c1200` | [configs/c1200/yolo26l-seg-part2-c1200/segment.yaml](configs/c1200/yolo26l-seg-part2-c1200/segment.yaml) | `./assets/yolo26l-seg/yolo26l-seg-part2.onnx` | 是 | `./calib_npy_l/f80` |
| NX-3000-D008-M | `yolo26x-seg-part1-a1000` | [configs/a1000/yolo26x-seg-part1-a1000/segment.yaml](configs/a1000/yolo26x-seg-part1-a1000/segment.yaml) | `./assets/yolo26x-seg/yolo26x-seg-part1.onnx` | 是 | `./calib_npy` |
| NX-3000-D008-M | `yolo26x-seg-part2-a1000` | [configs/a1000/yolo26x-seg-part2-a1000/segment.yaml](configs/a1000/yolo26x-seg-part2-a1000/segment.yaml) | `./assets/yolo26x-seg/yolo26x-seg-part2.onnx` | 是 | `./calib_npy_x/f80` |
| NX-5000-D016-M | `yolo26x-seg-part1-c1200` | [configs/c1200/yolo26x-seg-part1-c1200/segment.yaml](configs/c1200/yolo26x-seg-part1-c1200/segment.yaml) | `./assets/yolo26x-seg/yolo26x-seg-part1.onnx` | 是 | `./calib_npy` |
| NX-5000-D016-M | `yolo26x-seg-part2-c1200` | [configs/c1200/yolo26x-seg-part2-c1200/segment.yaml](configs/c1200/yolo26x-seg-part2-c1200/segment.yaml) | `./assets/yolo26x-seg/yolo26x-seg-part2.onnx` | 是 | `./calib_npy_x/f80` |
| NX-3000-D008-M | `yolo26n-pose-a1000` | [configs/a1000/yolo26n-pose-a1000/pose.yaml](configs/a1000/yolo26n-pose-a1000/pose.yaml) | `./assets/yolo26n-pose/yolo26n-pose.onnx` | 是 | `./calibration_npy/yolo26n-pose` |
| NX-5000-D016-M | `yolo26n-pose-c1200` | [configs/c1200/yolo26n-pose-c1200/pose.yaml](configs/c1200/yolo26n-pose-c1200/pose.yaml) | `./assets/yolo26n-pose/yolo26n-pose.onnx` | 是 | `./calibration_npy/yolo26n-pose` |
| NX-3000-D008-M | `yolo26s-pose-a1000` | [configs/a1000/yolo26s-pose-a1000/pose.yaml](configs/a1000/yolo26s-pose-a1000/pose.yaml) | `./assets/yolo26s-pose/yolo26s-pose.onnx` | 是 | `./calibration_npy/yolo26s-pose` |
| NX-5000-D016-M | `yolo26s-pose-c1200` | [configs/c1200/yolo26s-pose-c1200/pose.yaml](configs/c1200/yolo26s-pose-c1200/pose.yaml) | `./assets/yolo26s-pose/yolo26s-pose.onnx` | 是 | `./calibration_npy/yolo26s-pose` |
| NX-3000-D008-M | `yolo26m-pose-a1000` | [configs/a1000/yolo26m-pose-a1000/pose.yaml](configs/a1000/yolo26m-pose-a1000/pose.yaml) | `./assets/yolo26m-pose/yolo26m-pose.onnx` | 是 | `./calibration_npy/yolo26m-pose` |
| NX-5000-D016-M | `yolo26m-pose-c1200` | [configs/c1200/yolo26m-pose-c1200/pose.yaml](configs/c1200/yolo26m-pose-c1200/pose.yaml) | `./assets/yolo26m-pose/yolo26m-pose.onnx` | 是 | `./calibration_npy/yolo26m-pose` |
| NX-3000-D008-M | `yolo26l-pose-part1-a1000` | [configs/a1000/yolo26l-pose-part1-a1000/pose.yaml](configs/a1000/yolo26l-pose-part1-a1000/pose.yaml) | `./assets/yolo26l-pose/yolo26l-pose-part1.onnx` | 是 | `./calib_npy` |
| NX-3000-D008-M | `yolo26l-pose-part2-a1000` | [configs/a1000/yolo26l-pose-part2-a1000/pose.yaml](configs/a1000/yolo26l-pose-part2-a1000/pose.yaml) | `./assets/yolo26l-pose/yolo26l-pose-part2.onnx` | 是 | `./calib_npy_l/f80` |
| NX-5000-D016-M | `yolo26l-pose-part1-c1200` | [configs/c1200/yolo26l-pose-part1-c1200/pose.yaml](configs/c1200/yolo26l-pose-part1-c1200/pose.yaml) | `./assets/yolo26l-pose/yolo26l-pose-part1.onnx` | 是 | `./calib_npy` |
| NX-5000-D016-M | `yolo26l-pose-part2-c1200` | [configs/c1200/yolo26l-pose-part2-c1200/pose.yaml](configs/c1200/yolo26l-pose-part2-c1200/pose.yaml) | `./assets/yolo26l-pose/yolo26l-pose-part2.onnx` | 是 | `./calib_npy_l/f80` |
| NX-3000-D008-M | `yolo26x-pose-part1-a1000` | [configs/a1000/yolo26x-pose-part1-a1000/pose.yaml](configs/a1000/yolo26x-pose-part1-a1000/pose.yaml) | `./assets/yolo26x-pose/yolo26x-pose-part1.onnx` | 是 | `./calib_npy` |
| NX-3000-D008-M | `yolo26x-pose-part2-a1000` | [configs/a1000/yolo26x-pose-part2-a1000/pose.yaml](configs/a1000/yolo26x-pose-part2-a1000/pose.yaml) | `./assets/yolo26x-pose/yolo26x-pose-part2.onnx` | 是 | `./calib_npy_x/f80` |
| NX-5000-D016-M | `yolo26x-pose-part1-c1200` | [configs/c1200/yolo26x-pose-part1-c1200/pose.yaml](configs/c1200/yolo26x-pose-part1-c1200/pose.yaml) | `./assets/yolo26x-pose/yolo26x-pose-part1.onnx` | 是 | `./calib_npy` |
| NX-5000-D016-M | `yolo26x-pose-part2-c1200` | [configs/c1200/yolo26x-pose-part2-c1200/pose.yaml](configs/c1200/yolo26x-pose-part2-c1200/pose.yaml) | `./assets/yolo26x-pose/yolo26x-pose-part2.onnx` | 是 | `./calib_npy_x/f80` |
| NX-3000-D008-M | `yolo26n-cls-a1000` | [configs/a1000/yolo26n-cls-a1000/classify.yaml](configs/a1000/yolo26n-cls-a1000/classify.yaml) | `./assets/yolo26n-cls/yolo26n-cls.onnx` | 是 | `./calibration_npy/yolo26n-cls` |
| NX-5000-D016-M | `yolo26n-cls-c1200` | [configs/c1200/yolo26n-cls-c1200/classify.yaml](configs/c1200/yolo26n-cls-c1200/classify.yaml) | `./assets/yolo26n-cls/yolo26n-cls.onnx` | 是 | `./calibration_npy/yolo26n-cls` |
| NX-3000-D008-M | `yolo26s-cls-a1000` | [configs/a1000/yolo26s-cls-a1000/classify.yaml](configs/a1000/yolo26s-cls-a1000/classify.yaml) | `./assets/yolo26s-cls/yolo26s-cls.onnx` | 是 | `./calibration_npy/yolo26s-cls` |
| NX-5000-D016-M | `yolo26s-cls-c1200` | [configs/c1200/yolo26s-cls-c1200/classify.yaml](configs/c1200/yolo26s-cls-c1200/classify.yaml) | `./assets/yolo26s-cls/yolo26s-cls.onnx` | 是 | `./calibration_npy/yolo26s-cls` |
| NX-3000-D008-M | `yolo26m-cls-a1000` | [configs/a1000/yolo26m-cls-a1000/classify.yaml](configs/a1000/yolo26m-cls-a1000/classify.yaml) | `./assets/yolo26m-cls/yolo26m-cls.onnx` | 是 | `./calibration_npy/yolo26m-cls` |
| NX-5000-D016-M | `yolo26m-cls-c1200` | [configs/c1200/yolo26m-cls-c1200/classify.yaml](configs/c1200/yolo26m-cls-c1200/classify.yaml) | `./assets/yolo26m-cls/yolo26m-cls.onnx` | 是 | `./calibration_npy/yolo26m-cls` |
| NX-3000-D008-M | `yolo26l-cls-a1000` | [configs/a1000/yolo26l-cls-a1000/classify.yaml](configs/a1000/yolo26l-cls-a1000/classify.yaml) | `./assets/yolo26l-cls/yolo26l-cls.onnx` | 是 | `./calibration_npy/yolo26l-cls` |
| NX-5000-D016-M | `yolo26l-cls-c1200` | [configs/c1200/yolo26l-cls-c1200/classify.yaml](configs/c1200/yolo26l-cls-c1200/classify.yaml) | `./assets/yolo26l-cls/yolo26l-cls.onnx` | 是 | `./calibration_npy/yolo26l-cls` |
| NX-3000-D008-M | `yolo26x-cls-a1000` | [configs/a1000/yolo26x-cls-a1000/classify.yaml](configs/a1000/yolo26x-cls-a1000/classify.yaml) | `./assets/yolo26x-cls/yolo26x-cls.onnx` | 是 | `./calibration_npy/yolo26x-cls` |
| NX-5000-D016-M | `yolo26x-cls-c1200` | [configs/c1200/yolo26x-cls-c1200/classify.yaml](configs/c1200/yolo26x-cls-c1200/classify.yaml) | `./assets/yolo26x-cls/yolo26x-cls.onnx` | 是 | `./calibration_npy/yolo26x-cls` |
| NX-3000-D008-M | `yolo26n-obb-a1000` | [configs/a1000/yolo26n-obb-a1000/obb.yaml](configs/a1000/yolo26n-obb-a1000/obb.yaml) | `./assets/yolo26n-obb/yolo26n-obb.onnx` | 是 | `./calibration_npy/yolo26n-obb` |
| NX-5000-D016-M | `yolo26n-obb-c1200` | [configs/c1200/yolo26n-obb-c1200/obb.yaml](configs/c1200/yolo26n-obb-c1200/obb.yaml) | `./assets/yolo26n-obb/yolo26n-obb.onnx` | 是 | `./calibration_npy/yolo26n-obb` |
| NX-3000-D008-M | `yolo26s-obb-a1000` | [configs/a1000/yolo26s-obb-a1000/obb.yaml](configs/a1000/yolo26s-obb-a1000/obb.yaml) | `./assets/yolo26s-obb/yolo26s-obb.onnx` | 是 | `./calibration_npy/yolo26s-obb` |
| NX-5000-D016-M | `yolo26s-obb-c1200` | [configs/c1200/yolo26s-obb-c1200/obb.yaml](configs/c1200/yolo26s-obb-c1200/obb.yaml) | `./assets/yolo26s-obb/yolo26s-obb.onnx` | 是 | `./calibration_npy/yolo26s-obb` |
| NX-3000-D008-M | `yolo26m-obb-a1000` | [configs/a1000/yolo26m-obb-a1000/obb.yaml](configs/a1000/yolo26m-obb-a1000/obb.yaml) | `./assets/yolo26m-obb/yolo26m-obb.onnx` | 是 | `./calibration_npy/yolo26m-obb` |
| NX-5000-D016-M | `yolo26m-obb-c1200` | [configs/c1200/yolo26m-obb-c1200/obb.yaml](configs/c1200/yolo26m-obb-c1200/obb.yaml) | `./assets/yolo26m-obb/yolo26m-obb.onnx` | 是 | `./calibration_npy/yolo26m-obb` |
| NX-3000-D008-M | `yolo26l-obb-part1-a1000` | [configs/a1000/yolo26l-obb-part1-a1000/obb.yaml](configs/a1000/yolo26l-obb-part1-a1000/obb.yaml) | `./assets/yolo26l-obb/yolo26l-obb-part1.onnx` | 是 | `./calibration_npy/yolo26l-obb` |
| NX-3000-D008-M | `yolo26l-obb-part2-a1000` | [configs/a1000/yolo26l-obb-part2-a1000/obb.yaml](configs/a1000/yolo26l-obb-part2-a1000/obb.yaml) | `./assets/yolo26l-obb/yolo26l-obb-part2.onnx` | 是 | `./calibration_npy/yolo26l-obb-part2/p3` |
| NX-5000-D016-M | `yolo26l-obb-part1-c1200` | [configs/c1200/yolo26l-obb-part1-c1200/obb.yaml](configs/c1200/yolo26l-obb-part1-c1200/obb.yaml) | `./assets/yolo26l-obb/yolo26l-obb-part1.onnx` | 是 | `./calibration_npy/yolo26l-obb` |
| NX-5000-D016-M | `yolo26l-obb-part2-c1200` | [configs/c1200/yolo26l-obb-part2-c1200/obb.yaml](configs/c1200/yolo26l-obb-part2-c1200/obb.yaml) | `./assets/yolo26l-obb/yolo26l-obb-part2.onnx` | 是 | `./calibration_npy/yolo26l-obb-part2/p3` |
| NX-3000-D008-M | `yolo26x-obb-part1-a1000` | [configs/a1000/yolo26x-obb-part1-a1000/obb.yaml](configs/a1000/yolo26x-obb-part1-a1000/obb.yaml) | `./assets/yolo26x-obb/yolo26x-obb-part1.onnx` | 是 | `./calibration_npy/yolo26x-obb` |
| NX-3000-D008-M | `yolo26x-obb-part2-a1000` | [configs/a1000/yolo26x-obb-part2-a1000/obb.yaml](configs/a1000/yolo26x-obb-part2-a1000/obb.yaml) | `./assets/yolo26x-obb/yolo26x-obb-part2.onnx` | 是 | `./calibration_npy/yolo26x-obb-part2/p3` |
| NX-5000-D016-M | `yolo26x-obb-part1-c1200` | [configs/c1200/yolo26x-obb-part1-c1200/obb.yaml](configs/c1200/yolo26x-obb-part1-c1200/obb.yaml) | `./assets/yolo26x-obb/yolo26x-obb-part1.onnx` | 是 | `./calibration_npy/yolo26x-obb` |
| NX-5000-D016-M | `yolo26x-obb-part2-c1200` | [configs/c1200/yolo26x-obb-part2-c1200/obb.yaml](configs/c1200/yolo26x-obb-part2-c1200/obb.yaml) | `./assets/yolo26x-obb/yolo26x-obb-part2.onnx` | 是 | `./calibration_npy/yolo26x-obb-part2/p3` |
| NX-3000-D008-M | `yolo26n-sem-a1000` | [configs/a1000/yolo26n-sem-a1000/semseg.yaml](configs/a1000/yolo26n-sem-a1000/semseg.yaml) | `./assets/yolo26n-sem/yolo26n-sem.onnx` | 是 | `./calib_npy` |
| NX-5000-D016-M | `yolo26n-sem-c1200` | [configs/c1200/yolo26n-sem-c1200/semseg.yaml](configs/c1200/yolo26n-sem-c1200/semseg.yaml) | `./assets/yolo26n-sem/yolo26n-sem.onnx` | 是 | `./calib_npy` |
| NX-3000-D008-M | `yolo26s-sem-a1000` | [configs/a1000/yolo26s-sem-a1000/semseg.yaml](configs/a1000/yolo26s-sem-a1000/semseg.yaml) | `./assets/yolo26s-sem/yolo26s-sem.onnx` | 是 | `./calib_npy` |
| NX-5000-D016-M | `yolo26s-sem-c1200` | [configs/c1200/yolo26s-sem-c1200/semseg.yaml](configs/c1200/yolo26s-sem-c1200/semseg.yaml) | `./assets/yolo26s-sem/yolo26s-sem.onnx` | 是 | `./calib_npy` |
| NX-3000-D008-M | `yolo26m-sem-a1000` | [configs/a1000/yolo26m-sem-a1000/semseg.yaml](configs/a1000/yolo26m-sem-a1000/semseg.yaml) | `./assets/yolo26m-sem/yolo26m-sem.onnx` | 是 | `./calib_npy` |
| NX-5000-D016-M | `yolo26m-sem-c1200` | [configs/c1200/yolo26m-sem-c1200/semseg.yaml](configs/c1200/yolo26m-sem-c1200/semseg.yaml) | `./assets/yolo26m-sem/yolo26m-sem.onnx` | 是 | `./calib_npy` |
| NX-3000-D008-M | `yolo26l-sem-a1000` | [configs/a1000/yolo26l-sem-a1000/semseg.yaml](configs/a1000/yolo26l-sem-a1000/semseg.yaml) | `./assets/yolo26l-sem/yolo26l-sem.onnx` | 是 | `./calib_npy` |
| NX-5000-D016-M | `yolo26l-sem-c1200` | [configs/c1200/yolo26l-sem-c1200/semseg.yaml](configs/c1200/yolo26l-sem-c1200/semseg.yaml) | `./assets/yolo26l-sem/yolo26l-sem.onnx` | 是 | `./calib_npy` |
| NX-3000-D008-M | `yolo26x-sem-a1000` | [configs/a1000/yolo26x-sem-a1000/semseg.yaml](configs/a1000/yolo26x-sem-a1000/semseg.yaml) | `./assets/yolo26x-sem/yolo26x-sem.onnx` | 是 | `./calib_npy` |
| NX-5000-D016-M | `yolo26x-sem-c1200` | [configs/c1200/yolo26x-sem-c1200/semseg.yaml](configs/c1200/yolo26x-sem-c1200/semseg.yaml) | `./assets/yolo26x-sem/yolo26x-sem.onnx` | 是 | `./calib_npy` |
| NX-3000-D008-M | `yolo26n-depth-a1000` | [configs/a1000/yolo26n-depth-a1000/depth.yaml](configs/a1000/yolo26n-depth-a1000/depth.yaml) | `./assets/yolo26n-depth/yolo26n-depth.onnx` | 是 | `./calib_npy` |
| NX-5000-D016-M | `yolo26n-depth-c1200` | [configs/c1200/yolo26n-depth-c1200/depth.yaml](configs/c1200/yolo26n-depth-c1200/depth.yaml) | `./assets/yolo26n-depth/yolo26n-depth.onnx` | 是 | `./calib_npy` |
| NX-3000-D008-M | `yolo26s-depth-a1000` | [configs/a1000/yolo26s-depth-a1000/depth.yaml](configs/a1000/yolo26s-depth-a1000/depth.yaml) | `./assets/yolo26s-depth/yolo26s-depth.onnx` | 是 | `./calib_npy` |
| NX-5000-D016-M | `yolo26s-depth-c1200` | [configs/c1200/yolo26s-depth-c1200/depth.yaml](configs/c1200/yolo26s-depth-c1200/depth.yaml) | `./assets/yolo26s-depth/yolo26s-depth.onnx` | 是 | `./calib_npy` |
| NX-3000-D008-M | `yolo26m-depth-a1000` | [configs/a1000/yolo26m-depth-a1000/depth.yaml](configs/a1000/yolo26m-depth-a1000/depth.yaml) | `./assets/yolo26m-depth/yolo26m-depth.onnx` | 是 | `./calib_npy` |
| NX-5000-D016-M | `yolo26m-depth-c1200` | [configs/c1200/yolo26m-depth-c1200/depth.yaml](configs/c1200/yolo26m-depth-c1200/depth.yaml) | `./assets/yolo26m-depth/yolo26m-depth.onnx` | 是 | `./calib_npy` |
| NX-3000-D008-M | `yolo26l-depth-part1-a1000` | [configs/a1000/yolo26l-depth-part1-a1000/depth.yaml](configs/a1000/yolo26l-depth-part1-a1000/depth.yaml) | `./assets/yolo26l-depth/yolo26l-depth-part1.onnx` | 是 | `./calib_npy` |
| NX-3000-D008-M | `yolo26l-depth-part2-a1000` | [configs/a1000/yolo26l-depth-part2-a1000/depth.yaml](configs/a1000/yolo26l-depth-part2-a1000/depth.yaml) | `./assets/yolo26l-depth/yolo26l-depth-part2.onnx` | 是 | `./calib_npy_l/f80` |
| NX-5000-D016-M | `yolo26l-depth-part1-c1200` | [configs/c1200/yolo26l-depth-part1-c1200/depth.yaml](configs/c1200/yolo26l-depth-part1-c1200/depth.yaml) | `./assets/yolo26l-depth/yolo26l-depth-part1.onnx` | 是 | `./calib_npy` |
| NX-5000-D016-M | `yolo26l-depth-part2-c1200` | [configs/c1200/yolo26l-depth-part2-c1200/depth.yaml](configs/c1200/yolo26l-depth-part2-c1200/depth.yaml) | `./assets/yolo26l-depth/yolo26l-depth-part2.onnx` | 是 | `./calib_npy_l/f80` |
| NX-3000-D008-M | `yolo26x-depth-part1-a1000` | [configs/a1000/yolo26x-depth-part1-a1000/depth.yaml](configs/a1000/yolo26x-depth-part1-a1000/depth.yaml) | `./assets/yolo26x-depth/yolo26x-depth-part1.onnx` | 是 | `./calib_npy` |
| NX-3000-D008-M | `yolo26x-depth-part2-a1000` | [configs/a1000/yolo26x-depth-part2-a1000/depth.yaml](configs/a1000/yolo26x-depth-part2-a1000/depth.yaml) | `./assets/yolo26x-depth/yolo26x-depth-part2.onnx` | 是 | `./calib_npy_x/f80` |
| NX-5000-D016-M | `yolo26x-depth-part1-c1200` | [configs/c1200/yolo26x-depth-part1-c1200/depth.yaml](configs/c1200/yolo26x-depth-part1-c1200/depth.yaml) | `./assets/yolo26x-depth/yolo26x-depth-part1.onnx` | 是 | `./calib_npy` |
| NX-5000-D016-M | `yolo26x-depth-part2-c1200` | [configs/c1200/yolo26x-depth-part2-c1200/depth.yaml](configs/c1200/yolo26x-depth-part2-c1200/depth.yaml) | `./assets/yolo26x-depth/yolo26x-depth-part2.onnx` | 是 | `./calib_npy_x/f80` |
