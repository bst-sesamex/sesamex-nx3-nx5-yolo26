import cv2
import glob
import json
import math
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

COCO_COLORS = [
    (255, 56, 56), (255, 157, 151), (255, 112, 31), (255, 178, 29),
    (207, 210, 49), (72, 249, 10), (146, 204, 23), (61, 219, 134),
    (26, 147, 52), (0, 212, 187), (44, 153, 168), (0, 194, 255),
    (52, 69, 147), (100, 115, 255), (0, 24, 236), (132, 56, 255),
    (82, 0, 133), (203, 56, 255), (255, 149, 200), (255, 55, 199),
]


def sigmoid(x):
    return 1.0 / (1.0 + np.exp(-np.clip(x, -88.0, 88.0)))


class YOLO26SegDemo:
    def __init__(self, model_dir, conf_threshold=0.25, iou_threshold=0.45, part2_dir=None):
        self.model = SplitChain(model_dir, part2_dir) if part2_dir else BSNNLite(model_dir)
        self.conf_threshold = conf_threshold
        self.iou_threshold = iou_threshold
        self.input_size = 640
        self.proto_size = 160
        self.num_classes = 80
        self.num_masks = 32
        self.max_det = 300
        self.strides = (8, 16, 32)
        self.anchors, self.stride_values = self._make_anchors()
        self._quant_lut = np.array([int(round(v * 128 / 255.0)) for v in range(256)], dtype=np.uint8)
        self.out_info = self.model.get_output_info() if isinstance(self.model, BSNNLite) and hasattr(self.model, "get_output_info") else None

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
        tensor = np.empty((3, size, size), dtype=np.uint8)
        tensor[0] = self._quant_lut[padded[:, :, 2]]
        tensor[1] = self._quant_lut[padded[:, :, 1]]
        tensor[2] = self._quant_lut[padded[:, :, 0]]
        return tensor.reshape(-1), ratio, (pad_x, pad_y)

    def _decode_and_masks(self, box_sel, scores, classes, sel_coeffs, top_idx, proto_hwc, proto_is_chw, proto_scale, original_shape, ratio, pad):
        d = box_sel
        a = self.anchors[top_idx]
        s = self.stride_values[top_idx]
        xy1_640 = (a - d[:, :2]) * s
        xy2_640 = (a + d[:, 2:]) * s

        bboxes_nms = np.stack([
            xy1_640[:, 0] + classes * 7680.0,
            xy1_640[:, 1] + classes * 7680.0,
            xy2_640[:, 0] - xy1_640[:, 0],
            xy2_640[:, 1] - xy1_640[:, 1],
        ], axis=1).tolist()
        indices = cv2.dnn.NMSBoxes(bboxes_nms, scores.tolist(), self.conf_threshold, self.iou_threshold)
        if len(indices) == 0:
            return []
        indices = np.asarray(indices).reshape(-1)

        h, w = original_shape
        pad_x, pad_y = pad
        scale_proto = self.proto_size / float(self.input_size)
        uh = max(1, int(round(h * ratio)))
        uw = max(1, int(round(w * ratio)))
        # Exact affine chain matching resize(160->640) -> unpad(pad_x,pad_y,uw,uh) -> resize(uw,uh -> w,h):
        # x_640 = (x_orig + 0.5) * (uw / w) - 0.5 + pad_x
        # x_proto = (x_640 + 0.5) * scale_proto - 0.5
        ax = (uw / float(w)) * scale_proto
        ay = (uh / float(h)) * scale_proto
        bx_base = (0.5 * (uw / float(w)) - 0.5 + pad_x + 0.5) * scale_proto - 0.5
        by_base = (0.5 * (uh / float(h)) - 0.5 + pad_y + 0.5) * scale_proto - 0.5

        results = []
        for idx in indices:
            bx1 = float(np.clip((xy1_640[idx, 0] - pad_x) / ratio, 0, w))
            by1 = float(np.clip((xy1_640[idx, 1] - pad_y) / ratio, 0, h))
            bx2 = float(np.clip((xy2_640[idx, 0] - pad_x) / ratio, 0, w))
            by2 = float(np.clip((xy2_640[idx, 1] - pad_y) / ratio, 0, h))
            if bx2 <= bx1 or by2 <= by1:
                continue

            ix1, iy1, ix2, iy2 = int(round(bx1)), int(round(by1)), int(round(bx2)), int(round(by2))
            mask_full = np.zeros((h, w), dtype=np.uint8)
            if ix2 > ix1 and iy2 > iy1:
                px1 = max(0, int(np.floor(ix1 * ax + bx_base)) - 1)
                py1 = max(0, int(np.floor(iy1 * ay + by_base)) - 1)
                px2 = min(self.proto_size, int(np.ceil((ix2 - 1) * ax + bx_base)) + 2)
                py2 = min(self.proto_size, int(np.ceil((iy2 - 1) * ay + by_base)) + 2)
                if px2 > px1 and py2 > py1:
                    coeff = sel_coeffs[idx] * proto_scale
                    if proto_is_chw:
                        crop_f = np.tensordot(coeff, proto_hwc[:, py1:py2, px1:px2].astype(np.float32, copy=False), axes=(0, 0))
                    else:
                        crop_f = proto_hwc[py1:py2, px1:px2].astype(np.float32, copy=False) @ coeff
                    M_inv = np.array(
                        [[ax, 0.0, ix1 * ax + bx_base - px1],
                         [0.0, ay, iy1 * ay + by_base - py1]],
                        dtype=np.float32,
                    )
                    mask_roi = cv2.warpAffine(
                        crop_f, M_inv, (ix2 - ix1, iy2 - iy1),
                        flags=cv2.INTER_LINEAR | cv2.WARP_INVERSE_MAP,
                        borderMode=cv2.BORDER_REPLICATE,
                    )
                    mask_full[iy1:iy2, ix1:ix2] = (mask_roi > 0.0).astype(np.uint8)

            results.append({
                "box": [bx1, by1, bx2, by2],
                "score": float(scores[idx]),
                "class_id": int(classes[idx]),
                "mask": mask_full,
            })
        return results

    def postprocess(self, outputs, original_shape, ratio, pad):
        box = np.asarray(outputs[0], dtype=np.float32).reshape(-1, 4)
        logits = np.asarray(outputs[1], dtype=np.float32).reshape(-1, self.num_classes)
        coeffs = np.asarray(outputs[2], dtype=np.float32).reshape(-1, self.num_masks)
        proto_raw = np.asarray(outputs[3], dtype=np.float32)
        if proto_raw.shape == (1, self.num_masks, self.proto_size, self.proto_size) or proto_raw.shape == (self.num_masks, self.proto_size, self.proto_size):
            proto_arr = proto_raw.reshape(self.num_masks, self.proto_size, self.proto_size)
            proto_is_chw = True
        else:
            proto_arr = proto_raw.reshape(self.proto_size, self.proto_size, self.num_masks)
            proto_is_chw = False

        max_logit = logits.max(axis=1)
        if 0.0 < self.conf_threshold < 1.0:
            logit_thr = math.log(self.conf_threshold / (1.0 - self.conf_threshold))
            cand = np.flatnonzero(max_logit >= logit_thr)
            if cand.size == 0:
                return []
            if cand.size > self.max_det:
                sub = max_logit[cand]
                part = np.argpartition(sub, cand.size - self.max_det)[cand.size - self.max_det :]
                cand = cand[part]
            top = cand[np.argsort(-max_logit[cand], kind="stable")]
        else:
            top = np.argsort(-max_logit, kind="stable")[: self.max_det]

        scores = sigmoid(max_logit[top])
        keep = scores >= self.conf_threshold
        if not np.any(keep):
            return []

        top = top[keep]
        scores = scores[keep]
        classes = logits[top].argmax(axis=1)
        return self._decode_and_masks(
            box[top], scores, classes, coeffs[top], top,
            proto_arr, proto_is_chw, 1.0, original_shape, ratio, pad,
        )

    def postprocess_raw(self, outputs, original_shape, ratio, pad, out_info=None):
        if out_info is None:
            out_info = self.out_info
        if out_info is None:
            return self.postprocess(outputs, original_shape, ratio, pad)
        i_box, i_log, i_cof, i_pro = out_info[0], out_info[1], out_info[2], out_info[3]
        raw_log = np.asarray(outputs[1]).reshape(-1, self.num_classes)
        can_raw_log = (
            not i_log["per_channel"]
            and i_log["dtype"] in ("INT8", "UINT8", "INT16", "INT32")
            and float(i_log["scale"]) > 0.0
        )
        if can_raw_log and 0.0 < self.conf_threshold < 1.0:
            scale_log = float(i_log["scale"])
            logit_thr = math.log(self.conf_threshold / (1.0 - self.conf_threshold))
            raw_thr = math.floor(logit_thr / scale_log) - 1
            max_raw = raw_log.max(axis=1)
            cand = np.flatnonzero(max_raw >= raw_thr)
            if cand.size == 0:
                return []
            if cand.size > self.max_det:
                sub = max_raw[cand]
                part = np.argpartition(sub, cand.size - self.max_det)[cand.size - self.max_det :]
                cand = cand[part]
            scores_cand = max_raw[cand].astype(np.float32) * scale_log
            top = cand[np.argsort(-scores_cand, kind="stable")]
            sel_logits = raw_log[top].astype(np.float32) * scale_log
        else:
            logits = raw_log.astype(np.float32)
            if np.issubdtype(raw_log.dtype, np.integer):
                if i_log["per_channel"]:
                    sc = np.asarray(i_log["scales"], dtype=np.float32)
                    logits *= sc[: self.num_classes]
                else:
                    logits *= float(i_log["scale"])
            max_logit = logits.max(axis=1)
            top = np.argsort(-max_logit, kind="stable")[: self.max_det]
            sel_logits = logits[top]

        scores = sigmoid(sel_logits.max(axis=1))
        keep = scores >= self.conf_threshold
        if not np.any(keep):
            return []

        top = top[keep]
        scores = scores[keep]
        classes = sel_logits[keep].argmax(axis=1)

        raw_box = np.asarray(outputs[0]).reshape(-1, 4)[top]
        box_sel = raw_box.astype(np.float32)
        if np.issubdtype(raw_box.dtype, np.integer):
            if i_box["per_channel"]:
                box_sel *= np.asarray(i_box["scales"], dtype=np.float32)[:4]
            else:
                box_sel *= float(i_box["scale"])

        raw_cof = np.asarray(outputs[2]).reshape(-1, self.num_masks)[top]
        cof_sel = raw_cof.astype(np.float32)
        if np.issubdtype(raw_cof.dtype, np.integer):
            if i_cof["per_channel"]:
                cof_sel *= np.asarray(i_cof["scales"], dtype=np.float32)[: self.num_masks]
            else:
                cof_sel *= float(i_cof["scale"])

        proto_raw = np.asarray(outputs[3])
        if proto_raw.shape == (1, self.num_masks, self.proto_size, self.proto_size) or proto_raw.shape == (self.num_masks, self.proto_size, self.proto_size):
            proto_arr = proto_raw.reshape(self.num_masks, self.proto_size, self.proto_size)
            proto_is_chw = True
        else:
            proto_arr = proto_raw.reshape(self.proto_size, self.proto_size, self.num_masks)
            proto_is_chw = False

        if np.issubdtype(proto_arr.dtype, np.integer):
            if i_pro["per_channel"]:
                sc = np.asarray(i_pro["scales"], dtype=np.float32)[: self.num_masks]
                proto_arr = proto_arr.astype(np.float32) * (sc[:, None, None] if proto_is_chw else sc[None, None, :])
                proto_scale = 1.0
            else:
                proto_scale = float(i_pro["scale"])
        else:
            proto_scale = 1.0

        return self._decode_and_masks(
            box_sel, scores, classes, cof_sel, top,
            proto_arr, proto_is_chw, proto_scale, original_shape, ratio, pad,
        )

    def run(self, image_path):
        img = cv2.imread(image_path)
        if img is None:
            print(f"Error: Could not read image {image_path}")
            return None, None
        tensor, ratio, pad = self.preprocess(img)
        if self.out_info is not None:
            _ = self.model.inference([tensor], dequant=False)  # warm-up
            t0 = time.perf_counter()
            outputs = self.model.inference([tensor], dequant=False)
            infer_ms = (time.perf_counter() - t0) * 1000
            print(f"-> bsnn model inference time : {infer_ms:.3f} ms")
            results = self.postprocess_raw(outputs, img.shape[:2], ratio, pad)
        else:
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

    variant = sys.argv[1] if len(sys.argv) > 1 else "yolo26n-seg"
    split = variant in ("yolo26l-seg", "yolo26x-seg")
    model_dir = resolve_model_dir(base_dir, f"{variant}-part1" if split else variant)
    part2_dir = resolve_model_dir(base_dir, f"{variant}-part2") if split else None
    image_path = resolve_prebuild_asset(base_dir, "bus.jpg")

    print("Running YOLO26-Seg Demo...")
    print(f"Model: {model_dir}" + (f" + {part2_dir}" if part2_dir else ""))
    print(f"Image: {image_path}")

    yolo = YOLO26SegDemo(model_dir, part2_dir=part2_dir)
    results, img = yolo.run(image_path)
    if results is None:
        sys.exit(1)
    print(f"Detected {len(results)} instances.")
    overlay = img.copy()
    for res in results:
        color = COCO_COLORS[res["class_id"] % len(COCO_COLORS)]
        mask = res["mask"] > 0
        overlay[mask] = (overlay[mask] * 0.5 + np.array(color) * 0.5).astype(np.uint8)
        x1, y1, x2, y2 = (int(v) for v in res["box"])
        cv2.rectangle(overlay, (x1, y1), (x2, y2), color, 2)
        label = f"{res['class_id']}:{res['score']:.2f}"
        cv2.putText(overlay, label, (x1, max(15, y1 - 3)), cv2.FONT_HERSHEY_SIMPLEX, 0.5, color, 1)
        print(f" - {label} at [{x1}, {y1}, {x2}, {y2}], mask_pixels={int(mask.sum())}")

    output_path = os.path.join(base_dir, "pybsnn_result.jpg")
    cv2.imwrite(output_path, overlay)
    print(f"Saved result to {output_path}")
    sys.exit(0)
