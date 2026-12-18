import cv2
import numpy as np
import os
import sys
import time
from pybsnn import BSNNLite

CITYSCAPES_PALETTE = np.array([
    [128, 64, 128], [232, 35, 244], [70, 70, 70], [156, 102, 102],
    [153, 153, 190], [153, 153, 153], [30, 170, 250], [0, 220, 220],
    [35, 142, 107], [152, 251, 152], [180, 130, 70], [60, 20, 220],
    [0, 0, 255], [142, 0, 0], [70, 0, 0], [100, 60, 0],
    [100, 80, 0], [230, 0, 0], [32, 11, 119],
], dtype=np.uint8)


class YOLO26SemDemo:
    def __init__(self, model_dir):
        self.model = BSNNLite(model_dir)
        self.width = 1024
        self.height = 512
        self.num_classes = 19
        self.out_w = 128
        self.out_h = 64

    def preprocess(self, img):
        resized = cv2.resize(img, (self.width, self.height), interpolation=cv2.INTER_LINEAR)
        rgb = resized[:, :, ::-1]
        lut = np.array([int(round(v * 128 / 255.0)) for v in range(256)], dtype=np.uint8)
        quant = lut[rgb]
        return np.ascontiguousarray(quant.transpose(2, 0, 1)).reshape(-1)

    def postprocess(self, outputs):
        arr = np.asarray(outputs[0], dtype=np.float32)
        if arr.shape == (1, self.num_classes, self.out_h, self.out_w) or arr.shape == (self.num_classes, self.out_h, self.out_w):
            logits = arr.reshape(self.num_classes, self.out_h, self.out_w)
            mask = logits.argmax(axis=0).astype(np.uint8)
        elif arr.shape == (1, self.out_h, self.out_w, self.num_classes) or arr.shape == (self.out_h, self.out_w, self.num_classes):
            logits = arr.reshape(self.out_h, self.out_w, self.num_classes)
            mask = logits.argmax(axis=2).astype(np.uint8)
        else:
            logits = arr.reshape(self.num_classes, self.out_h, self.out_w)
            mask = logits.argmax(axis=0).astype(np.uint8)
        return mask

    def draw(self, img, mask_lowres):
        mask_full = cv2.resize(mask_lowres, (img.shape[1], img.shape[0]), interpolation=cv2.INTER_NEAREST)
        color = CITYSCAPES_PALETTE[np.clip(mask_full, 0, self.num_classes - 1)]
        return ((img.astype(np.uint16) + color.astype(np.uint16)) >> 1).astype(np.uint8)

    def run(self, img_path, output_path):
        img = cv2.imread(img_path)
        if img is None:
            raise FileNotFoundError(f"Failed to read {img_path}")
        tensor = self.preprocess(img)
        _ = self.model.inference([tensor])  # warm-up
        t0 = time.perf_counter()
        outputs = self.model.inference([tensor])
        infer_ms = (time.perf_counter() - t0) * 1000.0
        mask = self.postprocess(outputs)
        vis = self.draw(img, mask)
        cv2.imwrite(output_path, vis)
        print(f"Classes: {len(np.unique(mask))}, inference: {infer_ms:.2f} ms -> {output_path}")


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
    default_model = os.path.join(script_dir, f"../../model/{chip}/yolo26n-sem-{chip}")
    default_img = os.path.join(script_dir, "../../test_data/inference_512x1024.jpg")
    model_dir = sys.argv[1] if len(sys.argv) > 1 else default_model
    img_path = sys.argv[2] if len(sys.argv) > 2 else default_img
    out_path = sys.argv[3] if len(sys.argv) > 3 else os.path.join(script_dir, "pybsnn_result.jpg")
    YOLO26SemDemo(model_dir).run(img_path, out_path)
