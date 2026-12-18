import cv2
import glob
import json
import numpy as np
import os
import sys
import time
from pybsnn import BSNNLite
DOTA_CLASSES = [
    "plane", "ship", "storage tank", "baseball diamond", "tennis court",
    "basketball court", "ground track field", "harbor", "bridge", "large vehicle",
    "small vehicle", "helicopter", "roundabout", "soccer ball field", "swimming pool",
]
COLORS = [
    (255, 56, 56), (255, 157, 151), (255, 112, 31), (255, 178, 29),
    (207, 210, 49), (72, 249, 10), (146, 204, 23), (61, 219, 134),
    (26, 147, 52), (0, 212, 187), (44, 153, 168), (0, 194, 255),
    (52, 69, 147), (100, 115, 255), (0, 24, 236),
]
def sigmoid(x):
    return 1.0 / (1.0 + np.exp(-np.clip(x, -88.0, 88.0)))
def load_meta(model_dir):
    paths = glob.glob(os.path.join(model_dir, "*.meta"))
    if not paths:
        raise FileNotFoundError(f"no .meta in {model_dir}")
    with open(paths[0]) as f:
        meta = json.load(f)
    def tensors(key):
        t = meta[key]
        return [t[f"tensor_{i}"] for i in range(t["num"])]
    return tensors("in_tensors"), tensors("out_tensors"), meta
class SplitChain:
    """Runs a 2-part split model (part1 -> part2) with PyBSNN.

    part1 outputs come back dequantized (float32, HWC = DWH order). Each one is re-quantized
    with the scale and dtype of the matching part2 input (matched by ONNX tensor name) and
    passed to part2 as raw bytes. Rounding is floor(x / scale + 0.5), the same as the C++
    runtime's shift-with-rounding. When combined weight+activation memory exceeds 700 MB
    (e.g. yolo26x-obb on Kalos A1000 928 MiB CMA), parts are loaded/released sequentially.
    """
    def __init__(self, part1_dir, part2_dir):
        self.part1_dir = part1_dir
        self.part2_dir = part2_dir
        _, outs1, m1 = load_meta(part1_dir)
        ins2, _, m2 = load_meta(part2_dir)
        est_bytes = (
            m1.get("activation", {}).get("size", 0) + m1.get("weight", {}).get("size", 0) +
            m2.get("activation", {}).get("size", 0) + m2.get("weight", {}).get("size", 0)
        )
        self.sequential = est_bytes > 700 * 1024 * 1024
        if not self.sequential:
            self.part1 = BSNNLite(part1_dir)
            self.part2 = BSNNLite(part2_dir)
        else:
            self.part1 = None
            self.part2 = None
        names1 = [t["tensor_name"] for t in outs1]
        self.links = []  # (part1 output index, scale, numpy dtype) per part2 input
        for t in ins2:
            dtype = {"INT8": np.int8, "INT16": np.int16}[t["dtype"]]
            self.links.append((names1.index(t["tensor_name"]), float(t["dequant_scale"][0]), dtype))
    def inference(self, inputs):
        if self.sequential:
            p1 = BSNNLite(self.part1_dir)
            feats = p1.inference(inputs)
            p1.destroy()
        else:
            feats = self.part1.inference(inputs)
        part2_inputs = []
        for idx, scale, dtype in self.links:
            info = np.iinfo(dtype)
            q = np.floor(np.asarray(feats[idx], dtype=np.float32) / scale + 0.5)
            q = np.clip(q, info.min, info.max).astype(dtype)
            part2_inputs.append(np.ascontiguousarray(q).reshape(-1).view(np.uint8))
        if self.sequential:
            p2 = BSNNLite(self.part2_dir)
            outs = p2.inference(part2_inputs)
            p2.destroy()
            return outs
        return self.part2.inference(part2_inputs)
class YOLO26ObbDemo:
    def __init__(self, model_dir, conf_threshold=0.25, iou_threshold=0.45, part2_dir=None):
        # model_dir alone: single package. With part2_dir: model_dir is part1 of a 2-part split.
        self.model = SplitChain(model_dir, part2_dir) if part2_dir else BSNNLite(model_dir)
        self.conf_threshold = conf_threshold
        self.iou_threshold = iou_threshold
        self.input_size = 1024
        self.num_classes = len(DOTA_CLASSES)
        self.pre_nms_topk = 1000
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
            strides.append(np.full((g * g,), stride, dtype=np.float32))
        return np.concatenate(centers), np.concatenate(strides)
    def preprocess(self, img):
        """Letterbox + RGB + uint8 quantization (scale 128), CHW flat, matching C++ runtime."""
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
    def _per_anchor(self, out, channels):
        arr = np.asarray(out, dtype=np.float32).reshape(-1)
        n = self.anchors.shape[0]
        pitch = arr.size // n  # handles padded (pitch 16) and compact buffers
        return arr.reshape(n, pitch)[:, :channels]
    def postprocess(self, outputs, ratio, pad, conf_threshold=None):
        """Returns an (K, 7) array [cx, cy, w, h, angle_rad, score, class_id] in original pixels."""
        conf = self.conf_threshold if conf_threshold is None else conf_threshold
        box = self._per_anchor(outputs[0], 4)
        logits = self._per_anchor(outputs[1], self.num_classes)
        angle = self._per_anchor(outputs[2], 1)[:, 0]
        max_logit = logits.max(axis=1)
        top = np.argsort(-max_logit, kind="stable")[: self.pre_nms_topk]
        scores = sigmoid(max_logit[top])
        keep = scores >= conf
        if not np.any(keep):
            return np.zeros((0, 7), dtype=np.float32)
        top = top[keep]
        scores = scores[keep]
        classes = logits[top].argmax(axis=1)
        l, t, r, b = box[top].T
        theta = angle[top]
        a = self.anchors[top]
        s = self.stride_values[top]
        # dist2rbox (ultralytics): rotate the ltrb center offset by theta around the anchor
        xf, yf = (r - l) * 0.5, (b - t) * 0.5
        cos, sin = np.cos(theta), np.sin(theta)
        cx = (xf * cos - yf * sin + a[:, 0]) * s
        cy = (xf * sin + yf * cos + a[:, 1]) * s
        w = (l + r) * s
        h = (t + b) * s
        # Class-aware rotated NMS (shift centers by class_id so classes never overlap)
        offset = classes * 10.0 * self.input_size
        rects = [((float(x + o), float(y + o)), (float(ww), float(hh)), float(np.degrees(th)))
                 for x, y, ww, hh, th, o in zip(cx, cy, w, h, theta, offset)]
        # NMS over all candidates (OpenCV top_k would cap the *input* list), keep max_det outputs
        indices = cv2.dnn.NMSBoxesRotated(rects, scores.tolist(), conf, self.iou_threshold)
        if len(indices) == 0:
            return np.zeros((0, 7), dtype=np.float32)
        idx = np.asarray(indices).reshape(-1)[: self.max_det]
        pad_x, pad_y = pad
        return np.stack([
            (cx[idx] - pad_x) / ratio,
            (cy[idx] - pad_y) / ratio,
            w[idx] / ratio,
            h[idx] / ratio,
            theta[idx],
            scores[idx],
            classes[idx].astype(np.float32),
        ], axis=1).astype(np.float32)
    def run(self, image_path):
        img = cv2.imread(image_path)
        if img is None:
            print(f"Error: Could not read image {image_path}")
            return None, None
        tensor, ratio, pad = self.preprocess(img)
        _ = self.model.inference([tensor])  # warm-up
        t0 = time.perf_counter()
        outputs = self.model.inference([tensor])
        infer_ms = (time.perf_counter() - t0) * 1000
        print(f"-> bsnn model inference time : {infer_ms:.3f} ms")
        results = self.postprocess(outputs, ratio, pad)
        return results, img
if __name__ == "__main__":
    base_dir = os.path.dirname(os.path.abspath(__file__))
    sys.path.insert(0, os.path.normpath(os.path.join(base_dir, "../common")))
    from pybsnn_paths import resolve_model_dir, resolve_prebuild_asset
    variant = sys.argv[1] if len(sys.argv) > 1 else "yolo26n-obb"
    # yolo26l-obb / yolo26x-obb are published as 2-part splits (<variant>-part1/-part2)
    split = variant in ("yolo26l-obb", "yolo26x-obb")
    model_dir = resolve_model_dir(base_dir, f"{variant}-part1" if split else variant)
    part2_dir = resolve_model_dir(base_dir, f"{variant}-part2") if split else None
    image_path = resolve_prebuild_asset(base_dir, "boats.jpg")
    print("Running YOLO26-OBB Demo...")
    print(f"Model: {model_dir}" + (f" + {part2_dir}" if part2_dir else ""))
    print(f"Image: {image_path}")
    yolo = YOLO26ObbDemo(model_dir, part2_dir=part2_dir)
    results, img = yolo.run(image_path)
    if results is None:
        sys.exit(1)
    print(f"Detected {len(results)} objects.")
    vis = img.copy()
    for cx, cy, w, h, theta, score, cls in results:
        cls = int(cls)
        color = COLORS[cls % len(COLORS)]
        poly = cv2.boxPoints(((cx, cy), (w, h), np.degrees(theta))).astype(np.int32)
        cv2.polylines(vis, [poly.reshape(-1, 1, 2)], True, color, 2)
        label = f"{DOTA_CLASSES[cls]} {score:.2f}"
        top = poly[np.argmin(poly[:, 1])]
        cv2.putText(vis, label, (int(top[0]), max(15, int(top[1]) - 4)),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.5, color, 1)
        print(f" - {label} center=({cx:.1f}, {cy:.1f}) size=({w:.1f}, {h:.1f}) angle={np.degrees(theta):.1f}deg")
    output_path = os.path.join(base_dir, "pybsnn_result.jpg")
    cv2.imwrite(output_path, vis)
    print(f"Saved result to {output_path}")
    sys.exit(0)
