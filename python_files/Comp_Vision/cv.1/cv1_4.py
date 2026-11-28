import cv2
import numpy as np
import matplotlib.pyplot as plt
import os
from PIL import Image
import argparse
from skimage.io import imread
from skimage.transform import resize
#color detection-in rgb every color is defined by three colors red, green blue, in hsv the hue channel gives the color; a circle of color with regions of color, so for like one color a region is defined, 
""" def get_limits(c~olor):
    c = np.uint8([[color]])
    hsv_c = cv2.cvtColor(c, cv2.COLOR_BGR2HSV)
    lower_lim = hsv_c[0][0][0] -10, 100, 100
    upper_lim = hsv_c[0][0][0] -10, 255, 255
    lower_lim = np.array(lower_lim, dtype=np.uint8)
    upper_lim = np.array(upper_lim, dtype=np.uint8)
    return lower_lim, upper_lim
cap = cv2.VideoCapture(0)
while True:
    ret, frame = cap.read()
    hsv_frame = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)
    yellow = [0,255,255]#in bgr color space
    lower_lim, upper_lim = get_limits(yellow)
    mask = cv2.inRange(hsv_frame, lower_lim, upper_lim)#region of color- makes only yellow white, and all the rest black
    mask_ = Image.fromarray(mask)#converts from nparray
    bbox = mask_.getbbox()#gets bounding box of pillow image
    if bbox is not None:
        x1,y1,x2,y2 = bbox
        frame = cv2.rectangle(frame, (x1,y1), (x2,y2), (0,255,0), 5)
    cv2.imshow("Frame", frame)
    if cv2.waitKey(1) & 0xFF == ord("q"):
        break
cap.release()
cv2.destroyAllWindows() """


#face anonymyzer-read image, detect face, blurs face, saves image
""" img = cv2.imread("C:/Users/user/OneDrive/Pictures/Camera Roll/WIN_20260116_12_49_11_Pro.jpg")
img = cv2.resize(img, (500,500), interpolation=cv2.INTER_AREA)
H, W, _ = img.shape
mp_face_detection = mp.solutions.face_detection
with mp_face_detection.FaceDetection(min_detection_confidence=0.5, model_selection = 0) as face_detection:
    #model selection either 0 for close faces and 1, less than 2m for far more than 5m, detects img in rgb
    img_rgb = cv2.cvtColor(img, cv2.COLOR_BGR2RGB)
    out = face_detection.process(img_rgb)#for no face the process crashes
    if out.detections is not None:
        for detection in out.detections:
            location_data = detection.location_data
            bbox = location_data.relative_bounding_box 
            x1, y1, w, h = bbox.xmin, bbox.ymin, bbox.width, bbox.height
            x1 = int(x1*W)
            y1 = int(y1*H)
            w = int(w*W)
            h = int(h*H)#data from bbox is relative hence has to be..actualized with actual img dimensions
            img = cv2.rectangle(img, (x1,y1), (x1+w, y1+h), (0,255,0), 10)
            img[y1:y1+h, x1:x1+w, :] = cv2.blur(img[y1:y1+h, x1:x1+w, :], (50,50))#higher kernel values for more intense blurring
cv2.imshow("img", img)
cv2.waitKey(0) """
""" 
def processor(img):
    img = cv2.resize(img, (500,500), interpolation=cv2.INTER_AREA)
    prototxt = "C:/-VEES/thorn/mls/cvs/cv.1/deploy.prototxt"
    model = "C:/-VEES/thorn/mls/cvs/cv.1/res10_300x300_ssd_iter_140000.caffemodel"
    net = cv2.dnn.readNetFromCaffe(prototxt, model)
    H, W, _ = img.shape
    blob = cv2.dnn.blobFromImage(img, 1.0, (300,300), (104.0, 177.0, 123.0))
    net.setInput(blob)
    detections = net.forward()
    for i in range(detections.shape[2]):
        confidence = detections[0,0,i,2]
        if confidence > 0.5:
            bbox = detections[0,0,i,3:7]*np.array([W,H,W,H])
            x1,y1,x2,y2=bbox.astype(int)
            cv2.rectangle(img, (x1,y1), (x2, y2), (0,255,0), 3)
            face = img[y1:y2, x1:x2]
            if face.size>0:
                face = cv2.GaussianBlur(face,(101,101), 0)
                img[y1:y2, x1:x2] = face
    return img
args = argparse.ArgumentParser() 
args.add_argument("--mode", default="image")
args.add_argument("--filePath", default="C:/Users/user/OneDrive/Pictures/Camera Roll/WIN_20260116_12_49_11_Pro.jpg")
args.add_argument("--mode", default='webcam')
args = args.parse_args()
if args.mode in ['image']:
    img = cv2.imread(args.filePath)
    processor(img)
    cv2.imshow("img", img)
    cv2.waitKey(0)
    cv2.destroyAllWindows()
elif args.mode in ["video"]:
    cap = cv2.VideoCapture(args.filePath)
    ret, frame = cap.read()
    while ret:
        img = processor(frame)
        ret, frame = cap.read()
    cap.release()
elif args.mode in ["webcam"]:
    cap = cv2.VideoCapture(0)
    ret, frame = cap.read()
    while ret:
        img = processor(frame)
        ret, frame = cap.read()
        cv2.imshow("open",img)
        if cv2.waitKey(1) & 0xFF == ord("q"):
            break
    cap.release()"""


#image classification
train_path = "C:/-VEES/thorn/mls/mlls/ml3/cheesyribs/train"
categories_2 = ["cake", "ribs"]
data = []
labels = []
for idx, i in enumerate(categories_2):
    for j in os.listdir(os.path.join(train_path, i)):
        img_path = os.path.join(train_path, i, j)
        img = imread(img_path)
        img = resize(img, (15, 15))
        data.append(img.flatten())#makes it unidimensional
        labels.append(idx)
data = np.asarray(data)
labels = np.asarray(labels)