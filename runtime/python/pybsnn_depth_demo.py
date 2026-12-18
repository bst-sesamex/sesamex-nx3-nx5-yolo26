import cv2
import glob
import json
import numpy as np
import os
import sys
import time
from pybsnn import BSNNLite


def load_meta(model_dir):
    """读取模型目录下的 .meta 输入输出张量信息。"""
    paths = glob.glob(os.path.join(model_dir, "*.meta"))
    if not paths:
        raise FileNotFoundError(f"no .meta in {model_dir}")
    with open(paths[0], "r", encoding="utf-8") as f:
        meta = json.load(f)

    def tensors(key):
        t = meta[key]
        return [t[f"tensor_{i}"] for i in range(t["num"])]

    return tensors("in_tensors"), tensors("out_tensors")


class SplitChain:
    """串联运行两段拆分模型（part1 -> part2），按 tensor_name 对齐重定量化。"""

    def __init__(self, part1_dir, part2_dir):
        self.part1 = BSNNLite(part1_dir)
        self.part2 = BSNNLite(part2_dir)
        _, outs1 = load_meta(part1_dir)
        ins2, _ = load_meta(part2_dir)
        names1 = [t["tensor_name"] for t in outs1]
        self.links = []
        for t in ins2:
            dtype = {"INT8": np.int8, "INT16": np.int16}[t["dtype"]]
            self.links.append((names1.index(t["tensor_name"]), float(t["dequant_scale"][0]), dtype))

    def inference(self, inputs):
        feats = self.part1.inference(inputs)
        part2_inputs = []
        for idx, scale, dtype in self.links:
            info = np.iinfo(dtype)
            q = np.floor(np.asarray(feats[idx], dtype=np.float32) / scale + 0.5)
            q = np.clip(q, info.min, info.max).astype(dtype)
            part2_inputs.append(np.ascontiguousarray(q).reshape(-1).view(np.uint8))
        return self.part2.inference(part2_inputs)


class YOLO26DepthDemo:
    def __init__(self, model_dir, part2_dir=None):
        self.model = SplitChain(model_dir, part2_dir) if part2_dir else BSNNLite(model_dir)
        self.width = 640
        self.height = 640

    def preprocess(self, img):
        resized = cv2.resize(img, (self.width, self.height), interpolation=cv2.INTER_LINEAR)
        rgb = resized[:, :, ::-1]
        lut = np.array([int(round(v * 128 / 255.0)) for v in range(256)], dtype=np.uint8)
        quant = lut[rgb]
        return np.ascontiguousarray(quant.transpose(2, 0, 1)).reshape(-1)

    def postprocess(self, outputs):
        arr = np.asarray(outputs[0], dtype=np.float32)
        return arr.reshape(self.height, self.width)

    def draw(self, img, depth):
        d_min = float(depth.min())
        d_max = float(depth.max())
        if d_max > d_min:
            norm = ((depth - d_min) / (d_max - d_min) * 255.0).clip(0, 255).astype(np.uint8)
        else:
            norm = np.zeros_like(depth, dtype=np.uint8)
        color = cv2.applyColorMap(norm, cv2.COLORMAP_INFERNO)
        return cv2.resize(color, (img.shape[1], img.shape[0]), interpolation=cv2.INTER_LINEAR)

    def run(self, img_path, output_path):
        img = cv2.imread(img_path)
        if img is None:
            raise FileNotFoundError(f"Failed to read {img_path}")
        tensor = self.preprocess(img)
        _ = self.model.inference([tensor])  # warm-up
        t0 = time.perf_counter()
        outputs = self.model.inference([tensor])
        infer_ms = (time.perf_counter() - t0) * 1000.0
        depth = self.postprocess(outputs)
        vis = self.draw(img, depth)
        cv2.imwrite(output_path, vis)
        print(
            f"Depth min={depth.min():.3f}, max={depth.max():.3f}, "
            f"inference: {infer_ms:.2f} ms -> {output_path}"
        )


def detect_chip():
    """自动检测板端芯片型号（a1000 或 c1200）。"""
    for path in ("/proc/device-tree/model", "/proc/device-tree/compatible", "/etc/os-release"):
        try:
            with open(path, "rb") as f:
                text = f.read().decode("utf-8", errors="ignore").lower()
            if "a1000" in text:
                return "a1000"
            if "c1200" in text:
                return "c1200"
        except OSError:
            pass
    return "c1200"


if __name__ == "__main__":
    script_dir = os.path.dirname(os.path.abspath(__file__))
    chip = detect_chip()
    default_model = os.path.join(script_dir, f"../../model/{chip}/yolo26n-depth-{chip}")
    default_img = os.path.join(script_dir, "../../test_data/bus.jpg")
    model_dir = sys.argv[1] if len(sys.argv) > 1 else default_model
    part2_dir = None
    if os.path.isdir(model_dir) and "-part1-" in os.path.basename(os.path.normpath(model_dir)):
        cand2 = model_dir.replace("-part1-", "-part2-")
        if os.path.isdir(cand2):
            part2_dir = cand2
    img_path = sys.argv[2] if len(sys.argv) > 2 else default_img
    out_path = sys.argv[3] if len(sys.argv) > 3 else os.path.join(script_dir, "pybsnn_result.jpg")
    YOLO26DepthDemo(model_dir, part2_dir=part2_dir).run(img_path, out_path)
