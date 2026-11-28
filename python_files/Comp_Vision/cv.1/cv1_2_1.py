import cv2
""" img1 = cv2.imread("thorn/mls/cvs/cv.1/640_400.jpg", 1)#flag 0 makes it gray, 1 for color
cv2.imshow("image", img1)
k = cv2.waitKey(0) & 0xFF#if 5000, holds for 5s, always waits for any random key press 
if k == 27:
    cv2.destroyAllWindows()#closes on esc
elif k == ord("s"):
    cv2.imwrite('img1_copy.png', img1)
    cv2.destroyAllWindows() """#saves and closes with s to root directory C:\-VEES
#fourcc code specifies videocodec for saving vids
#can draw arrowedLine too
cap = cv2.VideoCapture(0)
cap.set(3, 500)