""" import cv2
import numpy as np
import requests
myimg = cv2.imread("C:/-VEES/thorn/mls/cvs/demos/gg.png")#reads image in bgr color format
cv2.imshow("image", myimg)
print(myimg.shape)#206,244,3
print(myimg[0,:5])#prints first 5 pixels of first row; each pixel has 3 values for bgr
cv2.waitKey(0)#what is waitkey and what does setting it to 0 do
gray_img = cv2.cvtColor(myimg, cv2.COLOR_BGR2GRAY)#with default threshholds
cv2.imshow("image", gray_img)
print(gray_img.shape)#206,244
print(gray_img[0,:5])#prints first 5 pixels of first row; each pixel has 1 value for gray
cv2.waitKey(0)
(thresh, imgbw)= cv2.threshold(myimg, 128, 255, cv2.THRESH_BINARY)#quite literlly called imgbw; has to be thresh and imgbw for conversion, but the source file not necessarily a black and white pic; not sure what the threshholds and binary are for however
cv2.imshow("image", imgbw)
print(imgbw.shape)#206,244,3
print(imgbw[0,:5])#prints first 5 pixels of first row; each pixel has 3 values for bgr
cv2.waitKey(0)
myvid = cv2.VideoCapture("C:/-VEES/thorn/mls/cvs/demos/break_my_face_lyrics_ajr_h264_54806.mp4")#video dont got shape
while True:
    ret, frame = myvid.read()#returns ret boolean and image in time
    cv2.imshow("video", frame)
    if not ret:
        break
    if cv2.waitKey(25) & 0xFF == ord("q"):#waits 25 ms after the frame to see if q is pressed and then transmission stops and window closed; i know not what ord is
        break
myvid.release()
cv2.destroyAllWindows()

myurl = "https://upload.wikimedia.org/wikipedia/commons/0/0c/Cow_female_black_white.jpg"
headers = {'User-Agent': 'Mozilla/5.0} #(Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/58.0.3029.110 Safari/537.3'}
response = requests.get(myurl, headers=headers)
onliner = np.frombuffer(response.content, np.uint8)
img_url = cv2.imdecode(onliner, cv2.IMREAD_COLOR)
cv2.imshow("Online image", onliner)
cv2.waitKey(0) """


import cv2
import matplotlib.pyplot as plt
import numpy as np

vid = cv2.VideoCapture("C:/-VEES/thorn/mls/cvs/demos/break_my_face_lyrics_ajr_h264_54806.mp4")
fps = vid.get(5)
frame_count=vid.get(7)
myfps = vid.get(cv2.CAP_PROP_FPS)
mycount = vid.get(cv2.CAP_PROP_FRAME_COUNT)
print(fps, myfps, frame_count, mycount)#same