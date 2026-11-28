import cv2
import matplotlib.pyplot as plt
""" img = cv2.imread('C:/-VEES/thorn/mls/cvs/demos/gg.png')#reads image
#cv2.imshow('image', img)
#cv2.waitKey(0)#allows it to stay open
#cv2.destroyAllWindows()#this closes all windows opened by cv2, because they can be multiple when using cv2.imshow in loops
def cv2_imshow(img):
    plt.figure(figsize=(4,4))#declares size of image 
    plt.imshow(cv2.cvtColor(img, cv2.COLOR_BGR2RGB))#converts bgr to rgb because cv2 reads in bgr format
    plt.axis('off')#removes axis
    plt.show()
img = cv2.imread('C:/-VEES/thorn/mls/cvs/demos/gg.png')
cv2_imshow(img) 
grayscale_img = cv2.cvtColor(img, cv2.COLOR_BGR2GRAY)#converts to grayscale
(thresh, imgbw) = cv2.threshold(grayscale_img, 128, 255, cv2.THRESH_BINARY)#128 is threshold value, 255 is max value to use with binary thresholding; adjusts to make it brighter or darker; imgbw is black n white image, thresh is the threshold value used, grayscale img is source image
print(thresh)
cv2_imshow(img=imgbw)#imgbw is new image under thresholding """
""" 
vid = cv2.VideoCapture('C:/-VEES/thorn/mls/cvs/demos/break_my_face_lyrics_ajr_h264_54806.mp4')#reads video
while True:
    ret, frame = vid.read()#reads frame by frame; ret is boolean if frame is read correctly
    print(ret)
    if not ret:
        break
    cv2.imshow('video', frame)
    if cv2.waitKey(25) & 0xFF == ord('q'):#waits 25ms between frames; if q is pressed, breaks
        break """

""" vid = cv2.VideoCapture('C:/-VEES/thorn/mls/cvs/demos/break_my_face_lyrics_ajr_h264_54806.mp4')#reads video
while vid.isOpened():
    ret, frame = vid.read()#reads frame by frame; ret is boolean if frame is read correctly
    print(ret)
    if ret:
        cv2.imshow('video',frame)#needs a window name, like image or video   
    else:
        break
    if cv2.waitKey(25) & 0xFF == ord('q'):#waits 25ms between frames; if q is pressed, breaks
        break#sets key to exit video; closing window button wont work because of while loop; itll just reopen..this is a terrible way to do it but ok for now; could instead not use while true and use while vid.isOpened() instead...but that still has the same problem; so better to just use the q key to exit; or... use a try except block to catch error when window is closed; or check if window is open using cv2.getWindowProperty
vid.release()#video releases after breaking loop from memory
cv2.destroyAllWindows() """

img2 = cv2.imread('C:/-VEES/thorn/mls/cvs/demos/gg.png')
(b,g,r) = img2[70,50]
print(b,g,r)#prints blue green red values of pixel at 0,0; black n white only got 1 channel; color images got 3 channels
#more pixels, clearer pic. get more details of image; less pixels, more blocky it looks(0,0 bottom left corner; not top left..this is different from usual graphing coords)
""" import urllib.request
import numpy as np
url = "https://www.google.com/imgres?q=road&imgurl=https%3A%2F%2Fimages.pexels.com%2Fphotos%2F1955134%2Fpexels-photo-1955134.jpeg%3Fcs%3Dsrgb%26dl%3Dpexels-sebastian-palomino-933481-1955134.jpg%26fm%3Djpg&imgrefurl=https%3A%2F%2Fwww.pexels.com%2Fsearch%2Froad%2F&docid=-VwYstXwppOTjM&tbnid=vnrN9n2AWM9XwM&vet=12ahUKEwjSwcfwoNmQAxU70wIHHZvoEq8QM3oECBgQAA..i&w=4000&h=6000&hcb=2&ved=2ahUKEwjSwcfwoNmQAxU70wIHHZvoEq8QM3oECBgQAA"
req = urllib.request.urlopen(url)
arr = np.asarray(bytearray(req.read()), dtype=np.uint8)
img_url = cv2.imdecode(arr, -1)#-1 to read in color
cv2.imshow("Image", img_url)
cv2.waitKey(0) """
print(22/7)