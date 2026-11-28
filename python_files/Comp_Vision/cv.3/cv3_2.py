import cv2
import numpy as np
from sklearn.cluster import KMeans
from scipy.spatial import KDTree

""" cap = cv2.VideoCapture(0)
while True:
    ret, frame = cap.read()
    hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)
    lower_blue = np.array([100, 150, 0])
    upper_blue = np.array([140,255,255])
    mask = cv2.inRange(hsv, lower_blue, upper_blue)
    result = cv2.bitwise_and(frame, frame, mask = mask)
    contours, _ = cv2.findContours(mask, cv2.RETR_TREE, cv2.CHAIN_APPROX_NONE)
    for c in contours:
        if cv2.contourArea(c)>500:
            x,y,w,h = cv2.boundingRect(c)
            cv2.rectangle(frame,(x,y),(x+w,y+h), (0,255,0),2)
    cv2.imshow("Original", frame)
    cv2.imshow("Mask", mask)
    cv2.imshow("Result", result)
    if cv2.waitKey(1) & 0xFF ==27:
        break
cap.release()
cv2.destroyAllWindows() """

""" from PIL import Image
def get_limits(color):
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

""" def nothing(x):
    pass
cap = cv2.VideoCapture(0)
cv2.namedWindow("Trackbars")

cv2.createTrackbar("LH", "Trackbars", 0,179,nothing)
cv2.createTrackbar("LS", "Trackbars", 0,255,nothing)
cv2.createTrackbar("LV", "Trackbars", 0,255,nothing)
cv2.createTrackbar("UH", "Trackbars", 179,179,nothing)
cv2.createTrackbar("US", "Trackbars", 255,255,nothing)
cv2.createTrackbar("UV", "Trackbars", 255,255,nothing)

while True:
    ret, frame = cap.read()
    hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)

    lh = cv2.getTrackbarPos("LH", "Trackbars")
    ls = cv2.getTrackbarPos("LS", "Trackbars")
    lv = cv2.getTrackbarPos("LV", "Trackbars")

    uh = cv2.getTrackbarPos("UH", "Trackbars")
    us = cv2.getTrackbarPos("US", "Trackbars")
    uv = cv2.getTrackbarPos("UV", "Trackbars")

    lower = np.array([lh,ls,lv])
    upper = np.array([uh,us,uv])

    mask = cv2.inRange(hsv, lower, upper)
    result = cv2.bitwise_and(frame, frame, mask=mask)

    cv2.imshow("Original", frame)
    cv2.imshow("Result", result)

    if cv2.waitKey(1) == 27:
        break
cap.realease()
cv2.destroyAllWindows() """

img_path = "peeps/rover-software/four_balloons_project/pics/robin.jpg"

color_dict = {(0,0,0):"black", (255,255,255):"white", (255,0,0):"red", (0,255,0):"green", (0,0,255):"blue", (255,255,0):"yellow", (255,0,255):"magenta", (0,255,255):"cyan"}
color_names = list(color_dict.values())
color_rgb = list(color_dict.keys())
tree = KDTree(color_rgb)

ix, iy = -1,-1
drawing = False
rect_1 = (0,0,0,0)# x,y,w,h
pred_color = ""


def process_color(x1,y1,x2,y2,img_source):
    global color_found
    

def pr(instance, x, y, flag, param):
    global ix, iy, drawing, rect_1, pred_color, frame
    if instance == cv2.EVENT_LBUTTONDOWN:
        drawing = True
        ix, iy = x,y
    elif instance == cv2.EVENT_MOUSEMOVE:
        if drawing:
            rect_1 = (ix, iy, x, y)
    elif instance == cv2.EVENT_LBUTTONUP:
        drawing = False
        rect_1 = (ix, iy, x, y)
        x1, y1 = min(ix, x), min(iy, y)
        x2,y2 = max(ix, x), max(iy, y)
        if x2 - x1 >1 and y2-y1 > 1:
            roi = frame[y1:y2, x1:x2]
            roi_rgb = cv2.cvtColor(roi, cv2.COLOR_BGR2RGB)
            roi_pxs = roi_rgb.reshape(-1,3)
            clstr = KMeans(n_clusters=2, n_init=10)
            clstr.fit(roi_pxs)
            dom_rgb = clstr.cluster_centers_[0]
            _, i = tree.query(dom_rgb)
            pred_color = color_names[i]
""" cap = cv2.VideoCapture(0)
cv2.namedWindow("Active color frame")
cv2.setMouseCallback("Active color frame", draw_rect)
while True:
    ret, frame = cap.read()
    if not ret:
        break
    if rect_1 != (0,0,0,0):
        cv2.rectangle(frame, (rect_1[0], rect_1[1]), (rect_1[2], rect_1[3]), (0,255,0), 2)
        if pred_color:
            cv2.putText(frame, f"{pred_color}",(rect_1[0], rect_1[1]-10), cv2.FONT_HERSHEY_SIMPLEX, 0.8, (0,255,0),2)
            cv2.imshow("Active color frame", frame)
    if cv2.waitKey(1) & 0xFF==27:
        break
cap.release()
cv2.destroyAllWindows() """
