#!/usr/bin/env python3
"""Retrain the waste detector on the Roboflow RDJ2026 YOLOv8 export and make an ONNX the robot can load.

  pip install -U ultralytics onnx onnxruntime opencv-python
  python train_waste.py prep   --data C:/data/RDJ2026_v2i_yolov8
  python train_waste.py train  --data C:/data/RDJ2026_v2i_yolov8
  python train_waste.py export --weights runs/waste/train/weights/best.pt
  python train_waste.py eval   --data C:/data/RDJ2026_v2i_yolov8 --model best.onnx --pkg Random-code-main/src/auracle_vision

prep   : fixes the few polygon label lines (Ultralytics would mis-read the normal box lines in the same
         file) and writes an absolute-path data.yaml. Run once.
train  : fine-tunes yolo26n at 320 px (the size the robot runs at).
export : static ONNX, 320 px, end2end=False -> output (1, 7, 2100), the raw format waste_model.py decodes.
eval   : top detection vs the label's main class on the test split, using the robot's own WasteModel code.
"""
import argparse
import glob
import os
import sys

NAMES = ['metal', 'organic', 'plastic']


def prep(a):
    fixed = 0
    for f in glob.glob(f'{a.data}/*/labels/*.txt'):
        out, dirty = [], False
        for line in open(f).read().splitlines():
            p = line.split()
            if len(p) > 5:                       # polygon: cls x1 y1 x2 y2 ... -> bounding box
                xs, ys = [float(v) for v in p[1::2]], [float(v) for v in p[2::2]]
                x0, x1, y0, y1 = min(xs), max(xs), min(ys), max(ys)
                line = f'{p[0]} {(x0 + x1) / 2:.6f} {(y0 + y1) / 2:.6f} {x1 - x0:.6f} {y1 - y0:.6f}'
                dirty = True
            if line.strip():
                out.append(line)
        if dirty:
            open(f, 'w').write('\n'.join(out) + '\n')
            fixed += 1
    root = os.path.abspath(a.data).replace('\\', '/')
    open(f'{root}/data.yaml', 'w').write(
        f"path: {root}\ntrain: train/images\nval: valid/images\ntest: test/images\n"
        f"nc: 3\nnames: {NAMES}\n")
    print(f'fixed {fixed} label files; wrote {root}/data.yaml')


def train(a):
    from ultralytics import YOLO
    m = YOLO(a.base)   # downloads yolo26n.pt the first time; needs a recent ultralytics
    m.train(data=os.path.join(os.path.abspath(a.data), 'data.yaml'), imgsz=320, epochs=a.epochs,
            batch=a.batch, patience=20, project='runs', name='waste', exist_ok=False,
            # screen photos are washed out, tinted, blurred and a bit rotated: push the augmentation that way
            hsv_h=0.02, hsv_s=0.6, hsv_v=0.5, degrees=10, perspective=0.0005, scale=0.5, fliplr=0.5)
    print('best weights:', m.trainer.best)


def export(a):
    from ultralytics import YOLO
    path = YOLO(a.weights).export(format='onnx', imgsz=320, end2end=False, simplify=True, dynamic=False)
    import onnxruntime as ort
    s = ort.InferenceSession(path, providers=['CPUExecutionProvider'])
    print(path, 'input', s.get_inputs()[0].shape, 'output', s.get_outputs()[0].shape,
          '(want [1, 7, 2100])')
    print('names metadata:', s.get_modelmeta().custom_metadata_map.get('names'))


def evaluate(a):
    import cv2
    sys.path.insert(0, a.pkg)
    from auracle_vision.waste_model import WasteModel
    m = WasteModel(a.model)
    ok = n = miss = 0
    conf = [[0] * 3 for _ in range(3)]
    for lf in sorted(glob.glob(f'{a.data}/test/labels/*.txt')):
        rows = [l.split() for l in open(lf).read().splitlines() if l.strip()]
        if not rows:
            continue
        truth = int(max(rows, key=lambda r: float(r[3]) * float(r[4]))[0])
        img = cv2.imread(lf.replace('labels', 'images').replace('.txt', '.jpg'))
        det = m.detect(img)
        n += 1
        if not det:
            miss += 1
            continue
        pred = NAMES.index(det[0][0])
        conf[truth][pred] += 1
        ok += pred == truth
    print(f'{ok}/{n} correct ({100 * ok / n:.1f}%), {miss} with no detection')
    print('rows=truth, cols=pred (metal, organic, plastic):')
    for r in conf:
        print(r)


if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('step', choices=['prep', 'train', 'export', 'eval'])
    ap.add_argument('--data', default='RDJ2026_v2i_yolov8')
    ap.add_argument('--base', default='yolo26n.pt')
    ap.add_argument('--epochs', type=int, default=100)
    ap.add_argument('--batch', type=int, default=16)
    ap.add_argument('--weights', default='runs/waste/weights/best.pt')
    ap.add_argument('--model', default='best.onnx')
    ap.add_argument('--pkg', default='Random-code-main/src/auracle_vision')
    a = ap.parse_args()
    {'prep': prep, 'train': train, 'export': export, 'eval': evaluate}[a.step](a)