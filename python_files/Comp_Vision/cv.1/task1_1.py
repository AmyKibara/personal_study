#Task1.1
import cv2
import numpy as np
import urllib.request
#loading image from local disk
img1 = cv2.imread("ramen.jpg")
cv2.imshow("Original Image", img1)
print(img1.shape)#(373, 373, 3)
print(img1[0,:5])#first five BGR pixel triplets: [[223 244 252], [223 244 252], [223 244 252], [223 244 252], [222 243 251]]
gray_img = cv2.cvtColor(img1, cv2.COLOR_BGR2GRAY)
cv2.imshow("Grayscale Image", gray_img)
cv2.imwrite("Saved_gray_img.jpg", gray_img)#saves gray_img to project folder
cv2.waitKey(0)
cv2.destroyAllWindows()


#loading image from a URL;
url = "https://upload.wikimedia.org/wikipedia/commons/0/0c/Cow_female_black_white.jpg"
req = urllib.request.Request(url, headers={'User-Agent': 'Mozilla/5.0'})
resp = urllib.request.urlopen(req)
img_data = np.asarray(bytearray(resp.read()), dtype = np.uint8)
img_online= cv2.imdecode(img_data, cv2.IMREAD_COLOR)
img_online = cv2.resize(img_online, (500, 300))#resizing the image
cv2.imshow("Web image", img_online)
cv2.waitKey(0) 
cv2.destroyAllWindows()
