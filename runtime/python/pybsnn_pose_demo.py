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

SKELETON = [
    (15, 13), (13, 11), (16, 14), (14, 12), (11, 12), (5, 11), (6, 12),
    (5, 6), (5, 7), (6, 8), (7, 9), (8, 10), (1, 2), (0, 1), (0, 2),
    (1, 3), (2, 4), (3, 5), (4, 6),
]


def sigmoid(x):
    return 1.0 / (1.0 + np.exp(-np.clip(x, -88.0, 88.0)))


class YOLO26PoseDemo:
    def __init__(self, model_dir, conf_threshold=0.25, iou_threshold=0.45, kpt_threshold=0.25, part2_dir=None):
        self.model = SplitChain(model_dir, part2_dir) if part2_dir else BSNNLite(model_dir)
        self.conf_threshold = conf_threshold
        self.iou_threshold = iou_threshold
        self.kpt_threshold = kpt_threshold
        self.input_size = 640
        self.num_kpts = 17
        self.max_det = 300
        self.strides = (8, 16, 32)
        self.anchors, self.stride_values = self._make_anchors()

    def _make_anchors(self):
        centers, strides = [], []
        for stride in self.strides:
            g = self.input_size // stride
            gy, gx = np.meshgrid(
                np.arange(g, dtype=np.float32) + 0.5,
                np.arange(g, dtype=np.float32) + 0.5,
                indexing="ij",
            )
            centers.append(np.stack((gx, gy), axis=-1).reshape(-1, 2))
            strides.append(np.full((g * g, 1), stride, dtype=np.float32))
        return np.concatenate(centers), np.concatenate(strides)

    def preprocess(self, img):
        size = self.input_size
        ratio = min(size / img.shape[0], size / img.shape[1])
        width = int(round(img.shape[1] * ratio))
        height = int(round(img.shape[0] * ratio))
        dw, dh = size - width, size - height
        pad_x = round(dw / 2.0 - 0.1)
        pad_y = round(dh / 2.0 - 0.1)
        resized = cv2.resize(img, (width, height), interpolation=cv2.INTER_LINEAR)
        padded = cv2.copyMakeBorder(
            resized,
            int(pad_y),
            round(dh / 2.0 + 0.1),
            int(pad_x),
            round(dw / 2.0 + 0.1),
            cv2.BORDER_CONSTANT,
            value=(114, 114, 114),
        )
        rgb = padded[:, :, ::-1]
        lut = np.array([int(round(v * 128 / 255.0)) for v in range(256)], dtype=np.uint8)
        quant = lut[rgb]
        tensor = np.ascontiguousarray(quant.transpose(2, 0, 1)).reshape(-1)
        return tensor, ratio, (pad_x, pad_y)

    def postprocess(self, outputs, original_shape, ratio, pad):
        box = np.asarray(outputs[0], dtype=np.float32).reshape(-1, 4)
        logits = np.asarray(outputs[1], dtype=np.float32).reshape(-1)
        kpts = np.asarray(outputs[2], dtype=np.float32).reshape(-1, self.num_kpts * 3)

        top = np.argsort(-logits, kind="stable")[: self.max_det]
        scores = sigmoid(logits[top])
        keep = scores >= self.conf_threshold
        if not np.any(keep):
            return []

        top = top[keep]
        scores = scores[keep]
        d = box[top]
        a = self.anchors[top]
        s = self.stride_values[top]
        xy1_640 = (a - d[:, :2]) * s
        xy2_640 = (a + d[:, 2:]) * s
        sel_kpts = kpts[top]

        bboxes_nms = np.stack([
            xy1_640[:, 0],
            xy1_640[:, 1],
            xy2_640[:, 0] - xy1_640[:, 0],
            xy2_640[:, 1] - xy1_640[:, 1],
        ], axis=1).tolist()
        indices = cv2.dnn.NMSBoxes(bboxes_nms, scores.tolist(), self.conf_threshold, self.iou_threshold)
        if len(indices) == 0:
            return []
        indices = np.asarray(indices).reshape(-1)

        h, w = original_shape
        pad_x, pad_y = pad
        results = []
        for idx in indices:
            bx1 = float(np.clip((xy1_640[idx, 0] - pad_x) / ratio, 0, w))
            by1 = float(np.clip((xy1_640[idx, 1] - pad_y) / ratio, 0, h))
            bx2 = float(np.clip((xy2_640[idx, 0] - pad_x) / ratio, 0, w))
            by2 = float(np.clip((xy2_640[idx, 1] - pad_y) / ratio, 0, h))
            if bx2 <= bx1 or by2 <= by1:
                continue
            kp_raw = sel_kpts[idx].reshape(self.num_kpts, 3)
            ax, ay = a[idx, 0], a[idx, 1]
            st = float(s[idx, 0])
            kx = np.clip(((kp_raw[:, 0] + ax) * st - pad_x) / ratio, 0, w)
            ky = np.clip(((kp_raw[:, 1] + ay) * st - pad_y) / ratio, 0, h)
            kv = sigmoid(kp_raw[:, 2])
            results.append({
                "box": [bx1, by1, bx2, by2],
                "score": float(scores[idx]),
                "kpts": np.stack([kx, ky, kv], axis=1),
            })
        return results

    def draw(self, img, results):
        vis = img.copy()
        for r in results:
            x1, y1, x2, y2 = [int(round(v)) for v in r["box"]]
            cv2.rectangle(vis, (x1, y1), (x2, y2), (0, 200, 255), 2)
            cv2.putText(vis, f"person {r['score']:.2f}", (x1, max(15, y1 - 4)),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.55, (0, 200, 255), 2)
            kpts = r["kpts"]
            for i1, i2 in SKELETON:
                if kpts[i1, 2] >= self.kpt_threshold and kpts[i2, 2] >= self.kpt_threshold:
                    cv2.line(vis, (int(kpts[i1, 0]), int(kpts[i1, 1])),
                             (int(kpts[i2, 0]), int(kpts[i2, 1])), (255, 128, 0), 2)
            for k in range(self.num_kpts):
                if kpts[k, 2] >= self.kpt_threshold:
                    cv2.circle(vis, (int(kpts[k, 0]), int(kpts[k, 1])), 3, (0, 255, 128), -1)
        return vis

    def run(self, img_path, output_path):
        img = cv2.imread(img_path)
        if img is None:
            raise FileNotFoundError(f"Failed to read {img_path}")
        tensor, ratio, pad = self.preprocess(img)
        _ = self.model.inference([tensor])  # warm-up
        t0 = time.perf_counter()
        outputs = self.model.inference([tensor])
        infer_ms = (time.perf_counter() - t0) * 1000.0
        results = self.postprocess(outputs, img.shape[:2], ratio, pad)
        vis = self.draw(img, results)
        cv2.imwrite(output_path, vis)
        print(f"Detections: {len(results)}, inference: {infer_ms:.2f} ms -> {output_path}")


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
    default_model = os.path.join(script_dir, f"../../model/{chip}/yolo26n-pose-{chip}")
    default_img = os.path.join(script_dir, "../../test_data/bus.jpg")
    model_dir = sys.argv[1] if len(sys.argv) > 1 else default_model
    part2_dir = None
    if os.path.isdir(model_dir) and "-part1-" in os.path.basename(os.path.normpath(model_dir)):
        cand2 = model_dir.replace("-part1-", "-part2-")
        if os.path.isdir(cand2):
            part2_dir = cand2
    img_path = sys.argv[2] if len(sys.argv) > 2 else default_img
    out_path = sys.argv[3] if len(sys.argv) > 3 else os.path.join(script_dir, "pybsnn_result.jpg")
    YOLO26PoseDemo(model_dir, part2_dir=part2_dir).run(img_path, out_path)
