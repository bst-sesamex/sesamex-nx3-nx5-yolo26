English | [简体中文](./README_cn.md)

# YOLO26 Model Conversion

The packages under `model/` are compiled from the configs under `configs/` with BSTNNX 8.3.1 (`bstnnx_run`, compiler `8.3.1-de1720ad`). Training code is not part of this repository.

## Steps

1. **Float ONNX**: Float ONNX models used by the published packages are placed under `assets/` and referenced by `model_path` in each config.
2. **Calibration data**: Calibration datasets are not bundled; prepare the folder referenced by `input_data_set_path` in the target YAML.
3. **Compile**　Run the following commands from the repository root on a host with BSTNNX 8.3.1.

```bash
cd conversion
bstnnx_run --config configs/c1200/yolo26l-cls-c1200/classify.yaml
```

4. **Verify the output**　Test the new package in a separate directory. Keep the distributed files and checksums intact. When publishing a new version, update the packages, configs, checksum records and test reports together.

## Compile configs

| Platform | Package | Config | Float model (`model_path`) | Included | Calibration input |
|-|-|-|-|-|-|
| NX-3000-D008-M | `yolo26n-det-a1000` | [configs/a1000/yolo26n-det-a1000/detect.yaml](configs/a1000/yolo26n-det-a1000/detect.yaml) | `./assets/yolo26n-det/yolo26n-det-bst.onnx` | Yes | `./calibration_npy/yolo26n-det-a1000` |
| NX-5000-D016-M | `yolo26n-det-c1200` | [configs/c1200/yolo26n-det-c1200/detect.yaml](configs/c1200/yolo26n-det-c1200/detect.yaml) | `./assets/yolo26n-det/yolo26n-det-bst.onnx` | Yes | `./calibration_npy/yolo26n-det-c1200` |
| NX-3000-D008-M | `yolo26s-det-a1000` | [configs/a1000/yolo26s-det-a1000/detect.yaml](configs/a1000/yolo26s-det-a1000/detect.yaml) | `./assets/yolo26s-det/yolo26s-det-bst.onnx` | Yes | `./calibration_npy/yolo26s-det-a1000` |
| NX-5000-D016-M | `yolo26s-det-c1200` | [configs/c1200/yolo26s-det-c1200/detect.yaml](configs/c1200/yolo26s-det-c1200/detect.yaml) | `./assets/yolo26s-det/yolo26s-det-bst.onnx` | Yes | `./calibration_npy/yolo26s-det-c1200` |
| NX-3000-D008-M | `yolo26m-det-a1000` | [configs/a1000/yolo26m-det-a1000/detect.yaml](configs/a1000/yolo26m-det-a1000/detect.yaml) | `./assets/yolo26m-det/yolo26m-det-bst.onnx` | Yes | `./calibration_npy/yolo26m-det-a1000` |
| NX-5000-D016-M | `yolo26m-det-c1200` | [configs/c1200/yolo26m-det-c1200/detect.yaml](configs/c1200/yolo26m-det-c1200/detect.yaml) | `./assets/yolo26m-det/yolo26m-det-bst.onnx` | Yes | `./calibration_npy/yolo26m-det-c1200` |
| NX-3000-D008-M | `yolo26l-det-part1-a1000` | [configs/a1000/yolo26l-det-part1-a1000/detect.yaml](configs/a1000/yolo26l-det-part1-a1000/detect.yaml) | `./assets/yolo26l-det/yolo26l-det-part1.onnx` | Yes | `./calibration_npy/yolo26l-det-part1-a1000` |
| NX-3000-D008-M | `yolo26l-det-part2-a1000` | [configs/a1000/yolo26l-det-part2-a1000/detect.yaml](configs/a1000/yolo26l-det-part2-a1000/detect.yaml) | `./assets/yolo26l-det/yolo26l-det-part2.onnx` | Yes | `./calibration_npy/yolo26l-det-part2-a1000` |
| NX-5000-D016-M | `yolo26l-det-part1-c1200` | [configs/c1200/yolo26l-det-part1-c1200/detect.yaml](configs/c1200/yolo26l-det-part1-c1200/detect.yaml) | `./assets/yolo26l-det/yolo26l-det-part1.onnx` | Yes | `./calibration_npy/yolo26l-det-part1-c1200` |
| NX-5000-D016-M | `yolo26l-det-part2-c1200` | [configs/c1200/yolo26l-det-part2-c1200/detect.yaml](configs/c1200/yolo26l-det-part2-c1200/detect.yaml) | `./assets/yolo26l-det/yolo26l-det-part2.onnx` | Yes | `./calibration_npy/yolo26l-det-part2-c1200` |
| NX-3000-D008-M | `yolo26x-det-part1-a1000` | [configs/a1000/yolo26x-det-part1-a1000/detect.yaml](configs/a1000/yolo26x-det-part1-a1000/detect.yaml) | `./assets/yolo26x-det/yolo26x-det-part1.onnx` | Yes | `./calibration_npy/yolo26x-det-part1-a1000` |
| NX-3000-D008-M | `yolo26x-det-part2-a1000` | [configs/a1000/yolo26x-det-part2-a1000/detect.yaml](configs/a1000/yolo26x-det-part2-a1000/detect.yaml) | `./assets/yolo26x-det/yolo26x-det-part2.onnx` | Yes | `./calibration_npy/yolo26x-det-part2-a1000` |
| NX-5000-D016-M | `yolo26x-det-part1-c1200` | [configs/c1200/yolo26x-det-part1-c1200/detect.yaml](configs/c1200/yolo26x-det-part1-c1200/detect.yaml) | `./assets/yolo26x-det/yolo26x-det-part1.onnx` | Yes | `./calibration_npy/yolo26x-det-part1-c1200` |
| NX-5000-D016-M | `yolo26x-det-part2-c1200` | [configs/c1200/yolo26x-det-part2-c1200/detect.yaml](configs/c1200/yolo26x-det-part2-c1200/detect.yaml) | `./assets/yolo26x-det/yolo26x-det-part2.onnx` | Yes | `./calibration_npy/yolo26x-det-part2-c1200` |
| NX-3000-D008-M | `yolo26n-seg-a1000` | [configs/a1000/yolo26n-seg-a1000/segment.yaml](configs/a1000/yolo26n-seg-a1000/segment.yaml) | `./assets/yolo26n-seg/yolo26n-seg.onnx` | Yes | `./calibration_npy/yolo26n-seg` |
| NX-5000-D016-M | `yolo26n-seg-c1200` | [configs/c1200/yolo26n-seg-c1200/segment.yaml](configs/c1200/yolo26n-seg-c1200/segment.yaml) | `./assets/yolo26n-seg/yolo26n-seg.onnx` | Yes | `./calibration_npy/yolo26n-seg` |
| NX-3000-D008-M | `yolo26s-seg-a1000` | [configs/a1000/yolo26s-seg-a1000/segment.yaml](configs/a1000/yolo26s-seg-a1000/segment.yaml) | `./assets/yolo26s-seg/yolo26s-seg.onnx` | Yes | `./calibration_npy/yolo26s-seg` |
| NX-5000-D016-M | `yolo26s-seg-c1200` | [configs/c1200/yolo26s-seg-c1200/segment.yaml](configs/c1200/yolo26s-seg-c1200/segment.yaml) | `./assets/yolo26s-seg/yolo26s-seg.onnx` | Yes | `./calibration_npy/yolo26s-seg` |
| NX-3000-D008-M | `yolo26m-seg-a1000` | [configs/a1000/yolo26m-seg-a1000/segment.yaml](configs/a1000/yolo26m-seg-a1000/segment.yaml) | `./assets/yolo26m-seg/yolo26m-seg.onnx` | Yes | `./calibration_npy/yolo26m-seg` |
| NX-5000-D016-M | `yolo26m-seg-c1200` | [configs/c1200/yolo26m-seg-c1200/segment.yaml](configs/c1200/yolo26m-seg-c1200/segment.yaml) | `./assets/yolo26m-seg/yolo26m-seg.onnx` | Yes | `./calibration_npy/yolo26m-seg` |
| NX-3000-D008-M | `yolo26l-seg-part1-a1000` | [configs/a1000/yolo26l-seg-part1-a1000/segment.yaml](configs/a1000/yolo26l-seg-part1-a1000/segment.yaml) | `./assets/yolo26l-seg/yolo26l-seg-part1.onnx` | Yes | `./calib_npy` |
| NX-3000-D008-M | `yolo26l-seg-part2-a1000` | [configs/a1000/yolo26l-seg-part2-a1000/segment.yaml](configs/a1000/yolo26l-seg-part2-a1000/segment.yaml) | `./assets/yolo26l-seg/yolo26l-seg-part2.onnx` | Yes | `./calib_npy_l/f80` |
| NX-5000-D016-M | `yolo26l-seg-part1-c1200` | [configs/c1200/yolo26l-seg-part1-c1200/segment.yaml](configs/c1200/yolo26l-seg-part1-c1200/segment.yaml) | `./assets/yolo26l-seg/yolo26l-seg-part1.onnx` | Yes | `./calib_npy` |
| NX-5000-D016-M | `yolo26l-seg-part2-c1200` | [configs/c1200/yolo26l-seg-part2-c1200/segment.yaml](configs/c1200/yolo26l-seg-part2-c1200/segment.yaml) | `./assets/yolo26l-seg/yolo26l-seg-part2.onnx` | Yes | `./calib_npy_l/f80` |
| NX-3000-D008-M | `yolo26x-seg-part1-a1000` | [configs/a1000/yolo26x-seg-part1-a1000/segment.yaml](configs/a1000/yolo26x-seg-part1-a1000/segment.yaml) | `./assets/yolo26x-seg/yolo26x-seg-part1.onnx` | Yes | `./calib_npy` |
| NX-3000-D008-M | `yolo26x-seg-part2-a1000` | [configs/a1000/yolo26x-seg-part2-a1000/segment.yaml](configs/a1000/yolo26x-seg-part2-a1000/segment.yaml) | `./assets/yolo26x-seg/yolo26x-seg-part2.onnx` | Yes | `./calib_npy_x/f80` |
| NX-5000-D016-M | `yolo26x-seg-part1-c1200` | [configs/c1200/yolo26x-seg-part1-c1200/segment.yaml](configs/c1200/yolo26x-seg-part1-c1200/segment.yaml) | `./assets/yolo26x-seg/yolo26x-seg-part1.onnx` | Yes | `./calib_npy` |
| NX-5000-D016-M | `yolo26x-seg-part2-c1200` | [configs/c1200/yolo26x-seg-part2-c1200/segment.yaml](configs/c1200/yolo26x-seg-part2-c1200/segment.yaml) | `./assets/yolo26x-seg/yolo26x-seg-part2.onnx` | Yes | `./calib_npy_x/f80` |
| NX-3000-D008-M | `yolo26n-pose-a1000` | [configs/a1000/yolo26n-pose-a1000/pose.yaml](configs/a1000/yolo26n-pose-a1000/pose.yaml) | `./assets/yolo26n-pose/yolo26n-pose.onnx` | Yes | `./calibration_npy/yolo26n-pose` |
| NX-5000-D016-M | `yolo26n-pose-c1200` | [configs/c1200/yolo26n-pose-c1200/pose.yaml](configs/c1200/yolo26n-pose-c1200/pose.yaml) | `./assets/yolo26n-pose/yolo26n-pose.onnx` | Yes | `./calibration_npy/yolo26n-pose` |
| NX-3000-D008-M | `yolo26s-pose-a1000` | [configs/a1000/yolo26s-pose-a1000/pose.yaml](configs/a1000/yolo26s-pose-a1000/pose.yaml) | `./assets/yolo26s-pose/yolo26s-pose.onnx` | Yes | `./calibration_npy/yolo26s-pose` |
| NX-5000-D016-M | `yolo26s-pose-c1200` | [configs/c1200/yolo26s-pose-c1200/pose.yaml](configs/c1200/yolo26s-pose-c1200/pose.yaml) | `./assets/yolo26s-pose/yolo26s-pose.onnx` | Yes | `./calibration_npy/yolo26s-pose` |
| NX-3000-D008-M | `yolo26m-pose-a1000` | [configs/a1000/yolo26m-pose-a1000/pose.yaml](configs/a1000/yolo26m-pose-a1000/pose.yaml) | `./assets/yolo26m-pose/yolo26m-pose.onnx` | Yes | `./calibration_npy/yolo26m-pose` |
| NX-5000-D016-M | `yolo26m-pose-c1200` | [configs/c1200/yolo26m-pose-c1200/pose.yaml](configs/c1200/yolo26m-pose-c1200/pose.yaml) | `./assets/yolo26m-pose/yolo26m-pose.onnx` | Yes | `./calibration_npy/yolo26m-pose` |
| NX-3000-D008-M | `yolo26l-pose-part1-a1000` | [configs/a1000/yolo26l-pose-part1-a1000/pose.yaml](configs/a1000/yolo26l-pose-part1-a1000/pose.yaml) | `./assets/yolo26l-pose/yolo26l-pose-part1.onnx` | Yes | `./calib_npy` |
| NX-3000-D008-M | `yolo26l-pose-part2-a1000` | [configs/a1000/yolo26l-pose-part2-a1000/pose.yaml](configs/a1000/yolo26l-pose-part2-a1000/pose.yaml) | `./assets/yolo26l-pose/yolo26l-pose-part2.onnx` | Yes | `./calib_npy_l/f80` |
| NX-5000-D016-M | `yolo26l-pose-part1-c1200` | [configs/c1200/yolo26l-pose-part1-c1200/pose.yaml](configs/c1200/yolo26l-pose-part1-c1200/pose.yaml) | `./assets/yolo26l-pose/yolo26l-pose-part1.onnx` | Yes | `./calib_npy` |
| NX-5000-D016-M | `yolo26l-pose-part2-c1200` | [configs/c1200/yolo26l-pose-part2-c1200/pose.yaml](configs/c1200/yolo26l-pose-part2-c1200/pose.yaml) | `./assets/yolo26l-pose/yolo26l-pose-part2.onnx` | Yes | `./calib_npy_l/f80` |
| NX-3000-D008-M | `yolo26x-pose-part1-a1000` | [configs/a1000/yolo26x-pose-part1-a1000/pose.yaml](configs/a1000/yolo26x-pose-part1-a1000/pose.yaml) | `./assets/yolo26x-pose/yolo26x-pose-part1.onnx` | Yes | `./calib_npy` |
| NX-3000-D008-M | `yolo26x-pose-part2-a1000` | [configs/a1000/yolo26x-pose-part2-a1000/pose.yaml](configs/a1000/yolo26x-pose-part2-a1000/pose.yaml) | `./assets/yolo26x-pose/yolo26x-pose-part2.onnx` | Yes | `./calib_npy_x/f80` |
| NX-5000-D016-M | `yolo26x-pose-part1-c1200` | [configs/c1200/yolo26x-pose-part1-c1200/pose.yaml](configs/c1200/yolo26x-pose-part1-c1200/pose.yaml) | `./assets/yolo26x-pose/yolo26x-pose-part1.onnx` | Yes | `./calib_npy` |
| NX-5000-D016-M | `yolo26x-pose-part2-c1200` | [configs/c1200/yolo26x-pose-part2-c1200/pose.yaml](configs/c1200/yolo26x-pose-part2-c1200/pose.yaml) | `./assets/yolo26x-pose/yolo26x-pose-part2.onnx` | Yes | `./calib_npy_x/f80` |
| NX-3000-D008-M | `yolo26n-cls-a1000` | [configs/a1000/yolo26n-cls-a1000/classify.yaml](configs/a1000/yolo26n-cls-a1000/classify.yaml) | `./assets/yolo26n-cls/yolo26n-cls.onnx` | Yes | `./calibration_npy/yolo26n-cls` |
| NX-5000-D016-M | `yolo26n-cls-c1200` | [configs/c1200/yolo26n-cls-c1200/classify.yaml](configs/c1200/yolo26n-cls-c1200/classify.yaml) | `./assets/yolo26n-cls/yolo26n-cls.onnx` | Yes | `./calibration_npy/yolo26n-cls` |
| NX-3000-D008-M | `yolo26s-cls-a1000` | [configs/a1000/yolo26s-cls-a1000/classify.yaml](configs/a1000/yolo26s-cls-a1000/classify.yaml) | `./assets/yolo26s-cls/yolo26s-cls.onnx` | Yes | `./calibration_npy/yolo26s-cls` |
| NX-5000-D016-M | `yolo26s-cls-c1200` | [configs/c1200/yolo26s-cls-c1200/classify.yaml](configs/c1200/yolo26s-cls-c1200/classify.yaml) | `./assets/yolo26s-cls/yolo26s-cls.onnx` | Yes | `./calibration_npy/yolo26s-cls` |
| NX-3000-D008-M | `yolo26m-cls-a1000` | [configs/a1000/yolo26m-cls-a1000/classify.yaml](configs/a1000/yolo26m-cls-a1000/classify.yaml) | `./assets/yolo26m-cls/yolo26m-cls.onnx` | Yes | `./calibration_npy/yolo26m-cls` |
| NX-5000-D016-M | `yolo26m-cls-c1200` | [configs/c1200/yolo26m-cls-c1200/classify.yaml](configs/c1200/yolo26m-cls-c1200/classify.yaml) | `./assets/yolo26m-cls/yolo26m-cls.onnx` | Yes | `./calibration_npy/yolo26m-cls` |
| NX-3000-D008-M | `yolo26l-cls-a1000` | [configs/a1000/yolo26l-cls-a1000/classify.yaml](configs/a1000/yolo26l-cls-a1000/classify.yaml) | `./assets/yolo26l-cls/yolo26l-cls.onnx` | Yes | `./calibration_npy/yolo26l-cls` |
| NX-5000-D016-M | `yolo26l-cls-c1200` | [configs/c1200/yolo26l-cls-c1200/classify.yaml](configs/c1200/yolo26l-cls-c1200/classify.yaml) | `./assets/yolo26l-cls/yolo26l-cls.onnx` | Yes | `./calibration_npy/yolo26l-cls` |
| NX-3000-D008-M | `yolo26x-cls-a1000` | [configs/a1000/yolo26x-cls-a1000/classify.yaml](configs/a1000/yolo26x-cls-a1000/classify.yaml) | `./assets/yolo26x-cls/yolo26x-cls.onnx` | Yes | `./calibration_npy/yolo26x-cls` |
| NX-5000-D016-M | `yolo26x-cls-c1200` | [configs/c1200/yolo26x-cls-c1200/classify.yaml](configs/c1200/yolo26x-cls-c1200/classify.yaml) | `./assets/yolo26x-cls/yolo26x-cls.onnx` | Yes | `./calibration_npy/yolo26x-cls` |
| NX-3000-D008-M | `yolo26n-obb-a1000` | [configs/a1000/yolo26n-obb-a1000/obb.yaml](configs/a1000/yolo26n-obb-a1000/obb.yaml) | `./assets/yolo26n-obb/yolo26n-obb.onnx` | Yes | `./calibration_npy/yolo26n-obb` |
| NX-5000-D016-M | `yolo26n-obb-c1200` | [configs/c1200/yolo26n-obb-c1200/obb.yaml](configs/c1200/yolo26n-obb-c1200/obb.yaml) | `./assets/yolo26n-obb/yolo26n-obb.onnx` | Yes | `./calibration_npy/yolo26n-obb` |
| NX-3000-D008-M | `yolo26s-obb-a1000` | [configs/a1000/yolo26s-obb-a1000/obb.yaml](configs/a1000/yolo26s-obb-a1000/obb.yaml) | `./assets/yolo26s-obb/yolo26s-obb.onnx` | Yes | `./calibration_npy/yolo26s-obb` |
| NX-5000-D016-M | `yolo26s-obb-c1200` | [configs/c1200/yolo26s-obb-c1200/obb.yaml](configs/c1200/yolo26s-obb-c1200/obb.yaml) | `./assets/yolo26s-obb/yolo26s-obb.onnx` | Yes | `./calibration_npy/yolo26s-obb` |
| NX-3000-D008-M | `yolo26m-obb-a1000` | [configs/a1000/yolo26m-obb-a1000/obb.yaml](configs/a1000/yolo26m-obb-a1000/obb.yaml) | `./assets/yolo26m-obb/yolo26m-obb.onnx` | Yes | `./calibration_npy/yolo26m-obb` |
| NX-5000-D016-M | `yolo26m-obb-c1200` | [configs/c1200/yolo26m-obb-c1200/obb.yaml](configs/c1200/yolo26m-obb-c1200/obb.yaml) | `./assets/yolo26m-obb/yolo26m-obb.onnx` | Yes | `./calibration_npy/yolo26m-obb` |
| NX-3000-D008-M | `yolo26l-obb-part1-a1000` | [configs/a1000/yolo26l-obb-part1-a1000/obb.yaml](configs/a1000/yolo26l-obb-part1-a1000/obb.yaml) | `./assets/yolo26l-obb/yolo26l-obb-part1.onnx` | Yes | `./calibration_npy/yolo26l-obb` |
| NX-3000-D008-M | `yolo26l-obb-part2-a1000` | [configs/a1000/yolo26l-obb-part2-a1000/obb.yaml](configs/a1000/yolo26l-obb-part2-a1000/obb.yaml) | `./assets/yolo26l-obb/yolo26l-obb-part2.onnx` | Yes | `./calibration_npy/yolo26l-obb-part2/p3` |
| NX-5000-D016-M | `yolo26l-obb-part1-c1200` | [configs/c1200/yolo26l-obb-part1-c1200/obb.yaml](configs/c1200/yolo26l-obb-part1-c1200/obb.yaml) | `./assets/yolo26l-obb/yolo26l-obb-part1.onnx` | Yes | `./calibration_npy/yolo26l-obb` |
| NX-5000-D016-M | `yolo26l-obb-part2-c1200` | [configs/c1200/yolo26l-obb-part2-c1200/obb.yaml](configs/c1200/yolo26l-obb-part2-c1200/obb.yaml) | `./assets/yolo26l-obb/yolo26l-obb-part2.onnx` | Yes | `./calibration_npy/yolo26l-obb-part2/p3` |
| NX-3000-D008-M | `yolo26x-obb-part1-a1000` | [configs/a1000/yolo26x-obb-part1-a1000/obb.yaml](configs/a1000/yolo26x-obb-part1-a1000/obb.yaml) | `./assets/yolo26x-obb/yolo26x-obb-part1.onnx` | Yes | `./calibration_npy/yolo26x-obb` |
| NX-3000-D008-M | `yolo26x-obb-part2-a1000` | [configs/a1000/yolo26x-obb-part2-a1000/obb.yaml](configs/a1000/yolo26x-obb-part2-a1000/obb.yaml) | `./assets/yolo26x-obb/yolo26x-obb-part2.onnx` | Yes | `./calibration_npy/yolo26x-obb-part2/p3` |
| NX-5000-D016-M | `yolo26x-obb-part1-c1200` | [configs/c1200/yolo26x-obb-part1-c1200/obb.yaml](configs/c1200/yolo26x-obb-part1-c1200/obb.yaml) | `./assets/yolo26x-obb/yolo26x-obb-part1.onnx` | Yes | `./calibration_npy/yolo26x-obb` |
| NX-5000-D016-M | `yolo26x-obb-part2-c1200` | [configs/c1200/yolo26x-obb-part2-c1200/obb.yaml](configs/c1200/yolo26x-obb-part2-c1200/obb.yaml) | `./assets/yolo26x-obb/yolo26x-obb-part2.onnx` | Yes | `./calibration_npy/yolo26x-obb-part2/p3` |
| NX-3000-D008-M | `yolo26n-sem-a1000` | [configs/a1000/yolo26n-sem-a1000/semseg.yaml](configs/a1000/yolo26n-sem-a1000/semseg.yaml) | `./assets/yolo26n-sem/yolo26n-sem.onnx` | Yes | `./calib_npy` |
| NX-5000-D016-M | `yolo26n-sem-c1200` | [configs/c1200/yolo26n-sem-c1200/semseg.yaml](configs/c1200/yolo26n-sem-c1200/semseg.yaml) | `./assets/yolo26n-sem/yolo26n-sem.onnx` | Yes | `./calib_npy` |
| NX-3000-D008-M | `yolo26s-sem-a1000` | [configs/a1000/yolo26s-sem-a1000/semseg.yaml](configs/a1000/yolo26s-sem-a1000/semseg.yaml) | `./assets/yolo26s-sem/yolo26s-sem.onnx` | Yes | `./calib_npy` |
| NX-5000-D016-M | `yolo26s-sem-c1200` | [configs/c1200/yolo26s-sem-c1200/semseg.yaml](configs/c1200/yolo26s-sem-c1200/semseg.yaml) | `./assets/yolo26s-sem/yolo26s-sem.onnx` | Yes | `./calib_npy` |
| NX-3000-D008-M | `yolo26m-sem-a1000` | [configs/a1000/yolo26m-sem-a1000/semseg.yaml](configs/a1000/yolo26m-sem-a1000/semseg.yaml) | `./assets/yolo26m-sem/yolo26m-sem.onnx` | Yes | `./calib_npy` |
| NX-5000-D016-M | `yolo26m-sem-c1200` | [configs/c1200/yolo26m-sem-c1200/semseg.yaml](configs/c1200/yolo26m-sem-c1200/semseg.yaml) | `./assets/yolo26m-sem/yolo26m-sem.onnx` | Yes | `./calib_npy` |
| NX-3000-D008-M | `yolo26l-sem-a1000` | [configs/a1000/yolo26l-sem-a1000/semseg.yaml](configs/a1000/yolo26l-sem-a1000/semseg.yaml) | `./assets/yolo26l-sem/yolo26l-sem.onnx` | Yes | `./calib_npy` |
| NX-5000-D016-M | `yolo26l-sem-c1200` | [configs/c1200/yolo26l-sem-c1200/semseg.yaml](configs/c1200/yolo26l-sem-c1200/semseg.yaml) | `./assets/yolo26l-sem/yolo26l-sem.onnx` | Yes | `./calib_npy` |
| NX-3000-D008-M | `yolo26x-sem-a1000` | [configs/a1000/yolo26x-sem-a1000/semseg.yaml](configs/a1000/yolo26x-sem-a1000/semseg.yaml) | `./assets/yolo26x-sem/yolo26x-sem.onnx` | Yes | `./calib_npy` |
| NX-5000-D016-M | `yolo26x-sem-c1200` | [configs/c1200/yolo26x-sem-c1200/semseg.yaml](configs/c1200/yolo26x-sem-c1200/semseg.yaml) | `./assets/yolo26x-sem/yolo26x-sem.onnx` | Yes | `./calib_npy` |
| NX-3000-D008-M | `yolo26n-depth-a1000` | [configs/a1000/yolo26n-depth-a1000/depth.yaml](configs/a1000/yolo26n-depth-a1000/depth.yaml) | `./assets/yolo26n-depth/yolo26n-depth.onnx` | Yes | `./calib_npy` |
| NX-5000-D016-M | `yolo26n-depth-c1200` | [configs/c1200/yolo26n-depth-c1200/depth.yaml](configs/c1200/yolo26n-depth-c1200/depth.yaml) | `./assets/yolo26n-depth/yolo26n-depth.onnx` | Yes | `./calib_npy` |
| NX-3000-D008-M | `yolo26s-depth-a1000` | [configs/a1000/yolo26s-depth-a1000/depth.yaml](configs/a1000/yolo26s-depth-a1000/depth.yaml) | `./assets/yolo26s-depth/yolo26s-depth.onnx` | Yes | `./calib_npy` |
| NX-5000-D016-M | `yolo26s-depth-c1200` | [configs/c1200/yolo26s-depth-c1200/depth.yaml](configs/c1200/yolo26s-depth-c1200/depth.yaml) | `./assets/yolo26s-depth/yolo26s-depth.onnx` | Yes | `./calib_npy` |
| NX-3000-D008-M | `yolo26m-depth-a1000` | [configs/a1000/yolo26m-depth-a1000/depth.yaml](configs/a1000/yolo26m-depth-a1000/depth.yaml) | `./assets/yolo26m-depth/yolo26m-depth.onnx` | Yes | `./calib_npy` |
| NX-5000-D016-M | `yolo26m-depth-c1200` | [configs/c1200/yolo26m-depth-c1200/depth.yaml](configs/c1200/yolo26m-depth-c1200/depth.yaml) | `./assets/yolo26m-depth/yolo26m-depth.onnx` | Yes | `./calib_npy` |
| NX-3000-D008-M | `yolo26l-depth-part1-a1000` | [configs/a1000/yolo26l-depth-part1-a1000/depth.yaml](configs/a1000/yolo26l-depth-part1-a1000/depth.yaml) | `./assets/yolo26l-depth/yolo26l-depth-part1.onnx` | Yes | `./calib_npy` |
| NX-3000-D008-M | `yolo26l-depth-part2-a1000` | [configs/a1000/yolo26l-depth-part2-a1000/depth.yaml](configs/a1000/yolo26l-depth-part2-a1000/depth.yaml) | `./assets/yolo26l-depth/yolo26l-depth-part2.onnx` | Yes | `./calib_npy_l/f80` |
| NX-5000-D016-M | `yolo26l-depth-part1-c1200` | [configs/c1200/yolo26l-depth-part1-c1200/depth.yaml](configs/c1200/yolo26l-depth-part1-c1200/depth.yaml) | `./assets/yolo26l-depth/yolo26l-depth-part1.onnx` | Yes | `./calib_npy` |
| NX-5000-D016-M | `yolo26l-depth-part2-c1200` | [configs/c1200/yolo26l-depth-part2-c1200/depth.yaml](configs/c1200/yolo26l-depth-part2-c1200/depth.yaml) | `./assets/yolo26l-depth/yolo26l-depth-part2.onnx` | Yes | `./calib_npy_l/f80` |
| NX-3000-D008-M | `yolo26x-depth-part1-a1000` | [configs/a1000/yolo26x-depth-part1-a1000/depth.yaml](configs/a1000/yolo26x-depth-part1-a1000/depth.yaml) | `./assets/yolo26x-depth/yolo26x-depth-part1.onnx` | Yes | `./calib_npy` |
| NX-3000-D008-M | `yolo26x-depth-part2-a1000` | [configs/a1000/yolo26x-depth-part2-a1000/depth.yaml](configs/a1000/yolo26x-depth-part2-a1000/depth.yaml) | `./assets/yolo26x-depth/yolo26x-depth-part2.onnx` | Yes | `./calib_npy_x/f80` |
| NX-5000-D016-M | `yolo26x-depth-part1-c1200` | [configs/c1200/yolo26x-depth-part1-c1200/depth.yaml](configs/c1200/yolo26x-depth-part1-c1200/depth.yaml) | `./assets/yolo26x-depth/yolo26x-depth-part1.onnx` | Yes | `./calib_npy` |
| NX-5000-D016-M | `yolo26x-depth-part2-c1200` | [configs/c1200/yolo26x-depth-part2-c1200/depth.yaml](configs/c1200/yolo26x-depth-part2-c1200/depth.yaml) | `./assets/yolo26x-depth/yolo26x-depth-part2.onnx` | Yes | `./calib_npy_x/f80` |
