import cv2
import glob
import json
import numpy as np
import os
import sys
import time
from pybsnn import BSNNLite

# Same algorithm as runtime/cpp/src/yolo26m_processor.h:
#   - letterbox 640 with value 114, RGB, quantized to uint8 with scale 128 (WHD / planar input)
#   - the model returns dequantized float32 outputs: box_dist [8400, 4, 1] and class_logits [8400, 80, 1]
#   - top 300 anchors by max logit, score = sigmoid(max logit), best class per anchor
#   - no NMS (the model is end-to-end)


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
    return tensors("in_tensors"), tensors("out_tensors")


class SplitChain:
    """Runs a 2-part split model (part1 -> part2) with PyBSNN.

    part1 outputs come back dequantized (float32, HWC = DWH order). Each one is re-quantized
    with the scale and dtype of the matching part2 input (matched by ONNX tensor name) and
    passed to part2 as raw bytes. Rounding is floor(x / scale + 0.5), the same as the C++
    runtime's shift-with-rounding.
    """

    def __init__(self, part1_dir, part2_dir):
        self.part1 = BSNNLite(part1_dir)
        self.part2 = BSNNLite(part2_dir)
        _, outs1 = load_meta(part1_dir)
        ins2, _ = load_meta(part2_dir)
        names1 = [t["tensor_name"] for t in outs1]
        self.links = []  # (part1 output index, scale, numpy dtype) per part2 input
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


class YOLO26Demo:
    def __init__(self, model_dir, conf_threshold=0.5, part2_dir=None):
        # model_dir alone: single package. With part2_dir: model_dir is part1 of a 2-part split.
        self.model = SplitChain(model_dir, part2_dir) if part2_dir else BSNNLite(model_dir)
        self.conf_threshold = conf_threshold
        self.input_size = 640
        self.num_classes = 80
        self.max_det = 300
        self.strides = (8, 16, 32)
        self.anchors, self.stride_values = self._make_anchors()

    def _make_anchors(self):
        centers, strides = [], []
        for stride in self.strides:
            g = self.input_size // stride
            gy, gx = np.meshgrid(np.arange(g, dtype=np.float32) + 0.5,
                                 np.arange(g, dtype=np.float32) + 0.5, indexing="ij")
            centers.append(np.stack((gx, gy), axis=-1).reshape(-1, 2))
            strides.append(np.full((g * g, 1), stride, dtype=np.float32))
        return np.concatenate(centers), np.concatenate(strides)

    def preprocess(self, img):
        """Letterbox + RGB + uint8 quantization (scale 128), CHW flat, as the C++ runtime does."""
        size = self.input_size
        ratio = min(size / img.shape[0], size / img.shape[1])
        width = int(round(img.shape[1] * ratio))
        height = int(round(img.shape[0] * ratio))
        dw, dh = size - width, size - height
        pad_x = round(dw / 2.0 - 0.1)
        pad_y = round(dh / 2.0 - 0.1)
        resized = cv2.resize(img, (width, height), interpolation=cv2.INTER_LINEAR)
        padded = cv2.copyMakeBorder(resized, int(pad_y), round(dh / 2.0 + 0.1), int(pad_x),
                                    round(dw / 2.0 + 0.1), cv2.BORDER_CONSTANT, value=(114, 114, 114))
        rgb = padded[:, :, ::-1]
        lut = np.array([int(round(v * 128 / 255.0)) for v in range(256)], dtype=np.uint8)
        quant = lut[rgb]  # H x W x 3, uint8
        tensor = np.ascontiguousarray(quant.transpose(2, 0, 1)).reshape(-1)
        return tensor, ratio, (pad_x, pad_y)

    def postprocess(self, outputs, original_shape, ratio, pad):
        box = np.asarray(outputs[0], dtype=np.float32).reshape(-1, 4)        # [8400, 4]
        logits = np.asarray(outputs[1], dtype=np.float32).reshape(-1, self.num_classes)  # [8400, 80]
        max_logit = logits.max(axis=1)
        top = np.argsort(-max_logit, kind="stable")[: self.max_det]
        d = box[top]
        a = self.anchors[top]
        s = self.stride_values[top]
        xy1 = (a - d[:, :2]) * s
        xy2 = (a + d[:, 2:]) * s
        scores = sigmoid(max_logit[top])
        classes = logits[top].argmax(axis=1)
        h, w = original_shape
        xy1 = (xy1 - np.array(pad)) / ratio
        xy2 = (xy2 - np.array(pad)) / ratio
        xy1 = np.clip(xy1, 0, [w, h])
        xy2 = np.clip(xy2, 0, [w, h])
        keep = (scores >= self.conf_threshold) & np.all(xy2 > xy1, axis=1)
        results = []
        for i in np.nonzero(keep)[0]:
            results.append({
                "box": xy1[i].tolist() + xy2[i].tolist(),
                "score": float(scores[i]),
                "class_id": int(classes[i]),
            })
        return results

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
        results = self.postprocess(outputs, img.shape[:2], ratio, pad)
        return results, img


if __name__ == "__main__":
    base_dir = os.path.dirname(os.path.abspath(__file__))
    sys.path.insert(0, os.path.normpath(os.path.join(base_dir, "../common")))
    from pybsnn_paths import resolve_model_dir, resolve_prebuild_asset

    variant = sys.argv[1] if len(sys.argv) > 1 else "yolo26n-det"
    # yolo26l-det / yolo26x-det are published as 2-part splits (<variant>-part1/-part2)
    split = variant in ("yolo26l-det", "yolo26x-det")
    model_dir = resolve_model_dir(base_dir, f"{variant}-part1" if split else variant)
    part2_dir = resolve_model_dir(base_dir, f"{variant}-part2") if split else None
    image_path = resolve_prebuild_asset(base_dir, "bus.jpg")

    print("Running YOLO26 Demo...")
    print(f"Model: {model_dir}" + (f" + {part2_dir}" if part2_dir else ""))
    print(f"Image: {image_path}")

    yolo = YOLO26Demo(model_dir, part2_dir=part2_dir)
    results, img = yolo.run(image_path)
    if results is None:
        sys.exit(1)
    print(f"Detected {len(results)} objects.")
    for res in results:
        x1, y1, x2, y2 = (int(v) for v in res["box"])
        cv2.rectangle(img, (x1, y1), (x2, y2), (37, 97, 151), 2)
        label = f"{res['class_id']}:{res['score']:.2f}"
        cv2.putText(img, label, (x1, max(15, y1 - 3)), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (37, 97, 151), 1)
        print(f" - {label} at [{x1}, {y1}, {x2}, {y2}]")

    output_path = "pybsnn_result.jpg"
    cv2.imwrite(output_path, img)
    print(f"Saved result to {output_path}")
    sys.exit(0)
