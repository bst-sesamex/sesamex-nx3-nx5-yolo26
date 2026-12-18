import cv2
import numpy as np
import os
import sys
import time
from pybsnn import BSNNLite


def softmax(x):
    e = np.exp(x - np.max(x))
    return e / np.sum(e)


class YOLO26ClsDemo:
    def __init__(self, model_dir, labels_path=None):
        self.model = BSNNLite(model_dir)
        self.input_size = 224
        self.labels = []
        if labels_path and os.path.exists(labels_path):
            with open(labels_path, "r", encoding="utf-8") as f:
                self.labels = [line.strip() for line in f]

    def preprocess(self, img):
        size = self.input_size
        h, w = img.shape[:2]
        scale = size / float(min(h, w))
        nw, nh = max(size, int(round(w * scale))), max(size, int(round(h * scale)))
        resized = cv2.resize(img, (nw, nh), interpolation=cv2.INTER_LINEAR)
        x0, y0 = (nw - size) // 2, (nh - size) // 2
        crop = resized[y0 : y0 + size, x0 : x0 + size]
        rgb = crop[:, :, ::-1]
        lut = np.array([int(round(v * 128 / 255.0)) for v in range(256)], dtype=np.uint8)
        quant = lut[rgb]
        return np.ascontiguousarray(quant.transpose(2, 0, 1)).reshape(-1)

    def postprocess(self, outputs, topk=5):
        logits = np.asarray(outputs[0], dtype=np.float32).reshape(-1)[:1000]
        probs = softmax(logits)
        top_idx = np.argsort(-probs, kind="stable")[:topk]
        results = []
        for idx in top_idx:
            name = self.labels[idx] if idx < len(self.labels) else f"class_{idx}"
            results.append((int(idx), name, float(probs[idx])))
        return results

    def draw(self, img, results):
        vis = img.copy()
        for i, (_, name, prob) in enumerate(results[:3]):
            cv2.putText(vis, f"#{i+1} {name} ({prob*100:.1f}%)", (10, 26 + i * 24),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.65, (0, 255, 0), 2)
        return vis

    def run(self, img_path, output_path):
        img = cv2.imread(img_path)
        if img is None:
            raise FileNotFoundError(f"Failed to read {img_path}")
        tensor = self.preprocess(img)
        _ = self.model.inference([tensor])  # warm-up
        t0 = time.perf_counter()
        outputs = self.model.inference([tensor])
        infer_ms = (time.perf_counter() - t0) * 1000.0
        results = self.postprocess(outputs)
        vis = self.draw(img, results)
        cv2.imwrite(output_path, vis)
        print(f"Top-1: {results[0][1]} ({results[0][2]*100:.2f}%), inference: {infer_ms:.2f} ms -> {output_path}")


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
    default_model = os.path.join(script_dir, f"../../model/{chip}/yolo26n-cls-{chip}")
    default_img = os.path.join(script_dir, "../../test_data/sample.jpg")
    default_labels = os.path.join(script_dir, "../../test_data/imagenet_classes.txt")
    model_dir = sys.argv[1] if len(sys.argv) > 1 else default_model
    img_path = sys.argv[2] if len(sys.argv) > 2 else default_img
    out_path = sys.argv[3] if len(sys.argv) > 3 else os.path.join(script_dir, "pybsnn_result.jpg")
    YOLO26ClsDemo(model_dir, default_labels).run(img_path, out_path)
