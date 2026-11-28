#opencv-contrib-python; caer
import cv2 as cv
import numpy as np
import matplotlib.pyplot as plt
import os
from PIL import Image

##reading images and video
""" img1 = cv.imread("thorn/mls/cvs/demos/ramen.jpg")#returns image as matrix..of pixels
cv.imshow("Naruto", img1)#name of window and image to be displayed
cv.waitKey(0)#keyboard binding fxn that waits in ms for key to be pressed, 0 is infinite time
img2 = cv.imread("thorn/mls/cvs/demos/larger_img.png")
cv.imshow("Larger_image", img2)#barely fits on screen
cv.waitKey(0)
vid1 = cv.VideoCapture("thorn/mls/cvs/demos/ryan_mack_remix_overwhelmed_lyrics_h264_37721.mp4")#takes int args; when using webcam 0 or camera connected to comp, 1, 2 for the second camera or path to already existing video
while True:
    isTrue, frame1 = vid1.read()#returns a frame and bool that says whether the frme was succcessfully read
    cv.imshow("ONe frame", frame1)
    if cv.waitKey(20) & 0xFF==ord('d'):#prevents video from playing indefinitely; when video ends there's no more frames to be shown, hence an error is thrown; same error as specifying wrong filepath
        break
vid1.release()
cv.destroyAllWindows() """


#rescaling and resizing images-to prevent computational strain that...would use up a lot of resources
""" img3 = cv.imread("thorn/mls/cvs/demos/larger_img.png")
cv.imshow("Original image",img3)
def myscaler(frame, scale = 0.75):#works for images, videos, live video
    fwidth = int(frame.shape[1]*scale)#frame.shape[1] is width, frame.shape[0] is height of frame; are ints
    fheight = int(frame.shape[0]*scale)
    new_dimensions = (fwidth, fheight)#dimensions gotta be width, then height
    return cv.resize(frame, new_dimensions, interpolation=cv.INTER_AREA)
img3 = myscaler(img3, 0.2)#to 20% its original size
cv.imshow("Resized image", img3)
cv.waitKey(0)
vid1 = cv.VideoCapture("thorn/mls/cvs/demos/ryan_mack_remix_overwhelmed_lyrics_h264_37721.mp4")#takes int args; when using webcam 0 or camera connected to comp, 1, 2 for the second camera or path to already existing video
while True:
    isTrue, frame1 = vid1.read()#returns a frame and bool that says whether the frme was succcessfully read
    frame_resize = myscaler(frame1)
    cv.imshow("ONe frame", frame1)
    cv.imshow("Resized", frame_resize)#even upon enlargement of the window the video stays the same dimensions
    if cv.waitKey(20) & 0xFF==ord('d'):#prevents video from playing indefinitely; when video ends there's no more frames to be shown, hence an error is thrown; same error as specifying wrong filepath
        break
vid1.release()
cv.destroyAllWindows() 
vid2 = cv.VideoCapture("thorn/mls/cvs/demos/break_my_face_lyrics_ajr_h264_54806.mp4")
def changeResolution(width, height):
    vid2.set(3, width)
    vid2.set(4, height)#set method for videos only; only for live video; not for stand alone vids...now i don't think i used this right
while True:
    ret, frame2 = vid2.read()
    cv.imshow("Resizer", frame2)
    if cv.waitKey(20) & 0xFF==ord('d'):
        break
vid2.release()
cv.destroyAllWindows() """


#Drawing shapes and putting text-can draw on stand_alone images, or can make a blank image to work with
""" img4 = cv.imread("thorn/mls/cvs/demos/ramen.jpg")
cv.imshow("Ramen", img4)
#cv.waitKey(0)
blank_page = np.zeros((500,500, 3), dtype="uint8")#uint8 is the image datatype, (500,500) is the shape/size of the image..creates a lot of zeroes; both zeroes n ones are black; requires shape of 3...height, width and nuo. of color channels(rgb)
cv.imshow("New page", blank_page)
blank_page[:] = 0,255,0#refences entire image and paints it green/ the brg color set
cv.imshow("Green", blank_page)
blank_page[:] = 255,0,0
cv.imshow("Blue", blank_page)
blank_page[250:] = 0,0,255#from 250 to 500..vertically
cv.imshow("Red", blank_page)
blank_page[100:300, 200:300] = 255,255,255#height of 200, width of 100
cv.imshow("With a box", blank_page)
cv.rectangle(blank_page,(0,0),(blank_page.shape[1]//2, blank_page.shape[0]//2),(128,55,67), thickness=-1)#takes image to draw on, origin(0,0); (width 250,height50), thickness=2 makes just a border; if dimesions r larger then the rect...doesnt end but image size doesn't change, cv.Filled fills the image and not just a /just -1; img.shape just divides by 2
cv.imshow("Modified1", blank_page)
cv.circle(blank_page,(blank_page.shape[1]//2, blank_page.shape[0]//2), 100, (0,255,0), thickness=-1)#takes centre instead of org, radius, color, thickness
cv.imshow("Modified2", blank_page)
cv.line(blank_page,(100,0), (blank_page.shape[1]//2, blank_page.shape[0]//2), (45,89,90), thickness=9)#draws line from orgin up to the specified place,color  n thickness
cv.imshow("Modified3", blank_page)
cv.putText(blank_page, "I.m writing something!!!",(252,255), cv.FONT_HERSHEY_TRIPLEX, 0.1,(0,88,128) )#origin, fontface, fontscale(1 for no scale), color
cv.imshow("Modified4", blank_page)
cv.waitKey(0)#stays open until random key pressed
 """


#Basic cv fxns-grayscale, blur, edge cascade, dilations, resize n crop
""" #grayscale makes only see intensity distribution instead of the color itself
img5 = cv.imread("thorn/mls/cvs/demos/ramen.jpg")#is currently bgr image
gray_1 = cv.cvtColor(img5, cv.COLOR_BGR2GRAY)#akes image, and color code
cv.imshow("Basic gray", gray_1)
#blurring-removes some of the noise that exists in image
blurred_img = cv.GaussianBlur(img5, (7,7), cv.BORDER_DEFAULT)#image source, kernel size gotta be odd no.; blur increased by kernel size
cv.imshow("Original", img5)
cv.imshow("Blurred", blurred_img)
#edge cascade-finds the edges of an image
edged_img = cv.Canny(img5, 50, 500)#Canny edge detector..does its blurring n some random computations, takes imgsrc, 2 thresh_hold values; no. of edges shown can be reduced by passing in the blured image instead; higher thresholds for less edges
cv.imshow("Canny edged", edged_img)#shows the main edges only..no color
blur_edge = cv.Canny(blurred_img, 100,50
)#Canny edge detector..does its blurring n some random computations, takes imgsrc, 2 thresh_hold values; no. of edges shown can be reduced by passing in the blured image instead; higher thresholds for less edges
cv.imshow("blurred_edged", blur_edge)#shows the main edges only..no color
#dilating an image-takes a structuring element...basically canny edges
dilated_img = cv.dilate(blur_edge, (7,7), iterations =1)#src, kernels, iterations can be several at a time..it emphasizes the image edges, more iterations for more emphasis...seen well in canny_edges..thickens the edgees
cv.imshow("Dilations", dilated_img)
#eroding edges-from dilations to back to normal
eroded_img = cv.erode(dilated_img, (7,7), iterations = 1)#reduces edges
cv.imshow("Eroded", eroded_img)
#resize fxn
larger_img_1 = cv.resize(img5,(500,500), interpolation=cv.INTER_CUBIC)#takes in new dimensions(500,100), ignores aspect ratio tho; Inter_area useful for shrinking the image. inter_linear/cubic-(slow but good image quality)- useful for enlarging images
larger_img_2 = cv.resize(img5, (500,500))
larger_img_cubic = cv.resize(img5, (500,500), interpolation=cv.INTER_LINEAR)
cv.imshow("Larger1", larger_img_1)
cv.imshow("Larger2_no interpol", larger_img_2)
cv.imshow("Larger2_linear", larger_img_2)
smaller_img = cv.resize(img5, (100,100), interpolation=cv.INTER_AREA)
cv.imshow("Smaller", smaller_img)
#cropping-selects portion of image based on pixel vals
cropped_img = img5[50:200, 200:400]
cv.imshow("Cropped",cropped_img)
cv.waitKey(0)
"""


#Image tranformations-translate, rotate, resize, crop
""" img6 = cv.imread("C:/-VEES/thorn/mls/cvs/demos/gg.png")
cv.imshow('Blue', img6)
#translate, -x translates to left, -y shifts up. +x right, +y down
def translate(img, x, y):#img, no of pixels to shift in the x and y axis; in its window...the entire image just moves,,leaving black.nothing behind
    translation_matrix = np.float32([[1,0,x], [0,1,y]])
    image_dimensions = (img.shape[1], img.shape[0])
    return cv.warpAffine(img, translation_matrix, image_dimensions)
img_trans1 = translate(img6, 50, -50)
cv.imshow("Translation 1", img_trans1)
#rotate by some angle about a point; -angle for clockwise
def rotate(img, angle, point=None):
    height, width = img.shape[:2]
    if point is None:
        point = (height//2, width//2)#rotates by centre if rotation point is 0
    rotation_mat = cv.getRotationMatrix2D(point, angle, 0.9)#rotation point, ngle of rotation, scale value..enlargens or minimizes, 1 for constant val
    dimensions = (width, height)
    return(cv.warpAffine(img, rotation_mat, dimensions))
img_rot1 = rotate(img6, -45)
cv.imshow("Rotation 1", img_rot1)
img_rot2 = rotate(img_rot1, -45)
cv.imshow("Rotation 2", img_rot2)#also rotates the new black parts in first rotation
#resizing
img_resize1 = cv.resize(img6, (500,500), interpolation=cv.INTER_CUBIC)
cv.imshow("LArger", img_resize1)
#flipping image
flipped_img1 = cv.flip(img6, -1)#0 flips vertically, 1 horizontally, -1 for both x n y
cv.imshow("Totally flipper", flipped_img1)
flipped_img2 = cv.flip(img6, 1)#0 flips vertically, 1 horizontally, -1 for both x n y
cv.imshow("Horizontal flipper", flipped_img2)
#cropping
cropped_img = img_resize1[0:100,1:200]#height n width
cv.imshow("Cropeer", cropped_img)
cv.waitKey(0)
 """

#Identifying contours-basically boundaries of object-not quite edges th0
""" img7 = cv.imread("C:/-VEES/thorn/mls/cvs/demos/ramen.jpg")
cv.imshow("Original", img7)
gray_img =cv.cvtColor(img7, cv.COLOR_BGR2GRAY)
cv.imshow("Gray", gray_img)
canny_img = cv.Canny(gray_img, 125,175)
cv.imshow("Cannyfied", canny_img)
countour1, hierachies = cv.findContours(canny_img, cv.RETR_LIST, cv.CHAIN_APPROX_SIMPLE)#returns two items; takes cannyfied image, retr-tree for all hierachical contours, external for only external contours, list for all the contours; then the contour approximation method...none does nothing, simple compresses all contours into simple ones that make sense-like none for a straight line returns all the dimensions of a line, and simple returns the end points; contour is like list...hierachies like rank or some.n
print(len(countour1))#499 for none, 499 for simple too because there's few edges or points to compress
blur_img = cv.GaussianBlur(img7, (7,7), cv.BORDER_DEFAULT)
canny_blur = cv.Canny(blur_img, 125, 175)
contour2, hairakies = cv.findContours(canny_blur, cv.RETR_LIST, cv.CHAIN_APPROX_SIMPLE)#must be a cannified image
print(len(contour2))#217
ret, thresh = cv.threshold(gray_img,125,255, type=cv.THRESH_BINARY)#takes img, thresh val, maximum value; thresholding takes image and tries to binarize it; if intensity of image is below 125 its 0 black, above 125 is 255
contour3, hairakies = cv.findContours(thresh, cv.RETR_LIST, cv.CHAIN_APPROX_SIMPLE)#must be a cannified image or a threshold val
contour4, hireakies = cv.findContours(thresh, cv.RETR_LIST, cv.CHAIN_APPROX_SIMPLE)
print(len(contour3))#133
cv.imshow("Threshed img", thresh)
blank = np.zeros(img7.shape, dtype='uint8')#create blank image of same size as original img, then draw contours found onto blank image
blank1 = cv.drawContours(blank, contour3, -1, (0,0,255), 2)#image to draw over, list of contours, index -1 for all, color, thickness; canny then contours preferred, threshold is simple..not too ideal tho
cv.imshow("Contours of threshed", blank1)#seems like it just finds edges 
cv.waitKey(0) """


#Color spaces-a space of colors, like rgb, greyscale; bgr like inversion of rgb; when shown in like plt its gonna be inverted; can do inverse, hsv to bgr, gray to bgr, but gray to hsv has to pass through bgr first
""" img8 = cv.imread("thorn/mls/cvs/demos/gg.png")#reads in bgr
cv.imshow("Original", img8)
img_gray = cv.cvtColor(img8, cv.COLOR_BGR2GRAY)
cv.imshow("Gray default",img_gray)
img_hsv = cv.cvtColor(img8, cv.COLOR_BGR2HSV)#how humans see n percieve color..lots of reds n green
cv.imshow("HSV default",img_hsv)
img_lab = cv.cvtColor(img8, cv.COLOR_BGR2LAB)#lAB sometimes represented as l*a*b
cv.imshow("LAB default", img_lab)#looks washed down
#plt.imshow(img8)#gonna be inverted
#plt.show()
img_rgb = cv.cvtColor(img8, cv.COLOR_BGR2RGB)
cv.imshow("RGB", img_rgb)#inverted now in opencv
#plt.imshow(img_rgb)
#plt.show()
hsv_bgr = cv.cvtColor(img_hsv,cv.COLOR_HSV2BGR)
cv.imshow("HSV to BGR", hsv_bgr)#hen convert to whatevs
cv.waitKey(0) """


#Splitting and merging color channels
""" img9 = cv.imread("thorn/mls/cvs/demos/ramen.jpg")#color channels are b,g,r, merged to form an image
cv.imshow("Original", img9)
b,g,r = cv.split(img9)
cv.imshow("Blue", b)
cv.imshow("Green", g)#well they all appear as gray images; lighter place show there's higher concentration of them pixel values, like how the red heart in Red is lighter
cv.imshow("Red", r)
print(img9.shape)#(373, 373, 3) 3 represents 3 color channels
print(b.shape)#(373, 373); no third component coz it has 1 color pixel only
print(g.shape)#(373, 373)
print(r.shape)#(373, 373)
merged1 = cv.merge([b,g,r,])#takes list of blue,red,green pixel; has to be 3 color channels
cv.imshow("Merged", merged1)
blank_img = np.zeros(img9.shape[:2], dtype='uint8')#shape of (x,y), like b, g and r
blue_img = cv.merge([b, blank_img, blank_img])#actually makes it blue
green_img = cv.merge([blank_img, g, blank_img])#actually makes it blue
red_img = cv.merge([blank_img, blank_img, r])#actually makes it blue
cv.imshow("Blue_img", blue_img)
cv.imshow("Green_img", green_img)#dark areas r where less  of green is; lighter portions for greater distribution
cv.imshow("Red_img", red_img)
##?TRY TO MERGE THE NEW COLORED IMAGES N NP.SHAPE EM TO..IDK JUST TRY TO MERGE
cv.waitKey(0) """


#Smoothing and blurring 
""" img10 = cv.imread("C:/-VEES/thorn/mls/cvs/demos/zombee.jpg")
img10 = cv.resize(img10, (420,420), interpolation=cv.INTER_AREA)
cv.imshow("Original", img10)
#kernel is like a grid.window, like 3x3 kernel size is 3 by 3 window in which the middle pixel is blurred with respect to the surrounding pixels, gotta be odd so that there's center
#averaging - new pixel intensity of the centre will be average of intensities of the other pixels; kernel window slides to the right, then down, till it covers the entire image; higher kernel sizes for moree blur
average = cv.blur(img10, (3,3))#just basic blur; how big is this grid?
cv.imshow("Averaged", average)
#Gaussian blur-weights the intensities of the surrounding pixels, then averges em for the centre; less blurring than average but more natural
gaussian = cv.GaussianBlur(img10, (3,3), 0)#+standard deviation in the x direction
cv.imshow("Gaussian", gaussian)
#Median blur-finds median of surrounding blurring, more effective in reducing noise
median = cv.medianBlur(img10, 3)#kernel size is just an int not a grid; but still makes a 3 by 3 grid; not meant for high kernel sizes, loks like smudged image; kinda less blurrings
cv.imshow("Median", median)
#Bilateral blurring-most effective; considers and retains edges in an image; takes diameter of pixel neighbourhood instead of kernel size, larger values of sigmaColor considers more colors in the neighbourhood, larger sigmaspace make pixels farther out influence the blurring calculations
bilateral = cv.bilateralFilter(img10, 10, 35, 25)#slightly like median tho; washed up n smudged
cv.imshow("Bilateral", bilateral)
cv.waitKey(0) """


#Bitwise operations- and, or, x or, not
""" blank = np.zeros((400,400), dtype='uint8')
print(blank.shape)
Rect = cv.rectangle(blank.copy(), (30,30), (370, 370), 255, -1)#white 
Circ = cv.circle(blank.copy(), (200, 200), 200, 255, -1)
cv.imshow("Rectangle", Rect)
cv.imshow("Circle", Circ)
#Bitwise AND-returns intersection only of two images(common regions)
bit_and = cv.bitwise_and(Rect, Circ)
cv.imshow("AND", bit_and)#takes lowest intensity
#Bitwise OR -returns intersections and non-intersections too
bit_or = cv.bitwise_or(Circ, Rect)#the one with the grater color intensity on top
cv.imshow("OR", bit_or)
#Bitwise XOR-returns non-intersecting regions
bit_xor = cv.bitwise_xor(Circ, Rect)
cv.imshow("XOR", bit_xor)#seen well with equal intensities, the intersects r black xor-or=and; or-and=xor
#Bitwise not-inveerts binary color; takes in one source img
bit_not_rect = cv.bitwise_not(Rect)#white to black, black to white
cv.imshow("Rect NOT", bit_not_rect)
cv.waitKey(0) """


#Masking-allows focusing of a specific region
""" img11 = cv.imread("thorn/mls/cvs/demos/640_400.jpg")
cv.imshow("Original", img11)
blank = np.zeros(img11.shape[:2], dtype="uint8")#mask has to be of the same size as the image
mask = cv.circle(blank, (img11.shape[1]//2 + 20, img11.shape[0]//2), (75), 255, -1)#x,y
cv.imshow("Mask", mask)
masked_img1 = cv.bitwise_and(img11, img11, mask = mask)#has to b like this
cv.imshow("Masked image 1", masked_img1)
#mask2 = cv.rectangle(blank, (img11.shape[1]//2, img11.shape[0]//2), (img11.shape[1]//2 + 100, img11.shape[0]//2 +100), 255, -1)
#masked_img2 = cv.bitwise_and(img11,img11,mask=mask2)
#cv.imshow("Mask 2", mask2)
#cv.imshow("Masked image 2", masked_img2)..can make weirdshapes with multiple masks
mask3 = cv.rectangle(blank, (img11.shape[1]//2, img11.shape[0]//2), (img11.shape[1]//2 - 100, img11.shape[0]//2 -100), 255, -1)
mask4 = cv.circle(blank, (img11.shape[1]//2 + 20, img11.shape[0]//2), (75), 255, -1)
mask5 = cv.bitwise_and(mask3, mask4)#can use as my mask
cv.imshow("Mask 5", mask5)
cv.waitKey(0) """


#histograms-for visualizing distribution of pixel intensities-can compute for rgb pics n greyscale ones
""" img12 = cv.imread("C:/Users/user/OneDrive/Pictures/Screenshots/7-27-25/book+tea.jpg")
img12 = cv.resize(img12, (336,420), interpolation=cv.INTER_AREA)
cv.imshow("Sinking", img12)
img13 = cv.cvtColor(img12, cv.COLOR_BGR2GRAY)
cv.imshow("Gray sinking", img13)
#gray histogram
##
blank = np.zeros(img12.shape[:2], dtype='uint8')
circ_mask = cv.circle(blank, (img12.shape[1]//2, img12.shape[0]//2), 100, 255, -1)
mymask = cv.bitwise_and(img13, circ_mask)
cv.imshow("My mask", mymask)
gray_hist = cv.calcHist([img13], [0], mymask, [256], [0,256])#img source, no. of channels in the image, mask for calculating specific portion(none for entire image), hist.size - no. of bins, range of all posibble values
plt.figure()#instantiates
plt.title("Gray HIst")
plt.xlabel("Bins")#interval of pixel intensities..a whitr image has a peaking values at around 200 250
plt.ylabel("No. of pixels")
plt.plot(gray_hist)#takes data vals
plt.xlim([0,256])
plt.show()##
#color histogram
blank = np.zeros(img12.shape[:2], dtype='uint8')
mask = cv.circle(blank, (img12.shape[1]//2, img12.shape[0]//2), 100, 255, -1)
masked_img = cv.bitwise_and(img12,img12, mask=mask)
cv.imshow("My mask", masked_img)
plt.figure()
plt.title("Colorrrs")
plt.xlabel("BINs")
plt.ylabel("# of pixels")
my_colors = ('b','g','r')
for i,col in enumerate(my_colors):#i is index, col is item in my_colorss; for loop prints on the same hist
    color_hist = cv.calcHist([img12], [i], mask, [256], [0,256])
    plt.plot(color_hist, color=col)
    plt.xlim([0,256])
    print(i, col)
plt.show()
cv.waitKey(0) """


#Thresholding-binarization of an image; pixels either 0 black or 255 white
""" img14 = cv.imread("C:/-VEES/thorn/mls/cvs/demos/gg.png")
cv.imshow("First", img14)
img15 = cv.cvtColor(img14, cv.COLOR_BGR2GRAY)
cv.imshow("Second", img15)
#simple thresholding
threshold, img16 = cv.threshold(img15, 100 , 255, cv.THRESH_BINARY)#returns thresh which is my binarized image, and threshhold value, 150; higher makesmore of them 0/black
cv.imshow("Third", img16)
threshold, img17 = cv.threshold(img15, 100 , 255, cv.THRESH_BINARY_INV)#inverse thresholded makes greater than 100 black instead of white
cv.imshow("Fourth", img17)
#adaptive thresholding-comp finds optimal thresholding value instead of hardcoding it
img18 = cv.adaptiveThreshold(img15, 255, cv.ADAPTIVE_THRESH_MEAN_C, cv.THRESH_BINARY, 11, 3)#set to mean of surrounding px; block size is like kernel size, value subtracted from mean to fine tune the thresholding val
cv.imshow("Fifth", img18)#technically most of my important areas are shows..outlines n shadow.lines n all
img19 = cv.adaptiveThreshold(img15, 255, cv.ADAPTIVE_THRESH_MEAN_C, cv.THRESH_BINARY_INV, 11, 3)
cv.imshow("Sixth", img19)
img20 = cv.adaptiveThreshold(img15, 255, cv.ADAPTIVE_THRESH_GAUSSIAN_C, cv.THRESH_BINARY, 7, 5)#lower hyperparmerters, less..intensities..less black areas..gaussian adds weight to each pixel value
cv.imshow("Seventh", img20)
cv.waitKey(0)
"""


#Gradients: kinda like edge-like regions and edge-detection..
""" img21 = cv.imread("C:/-VEES/thorn/mls/cvs/demos/640_400.jpg")
img21 = cv.resize(img21, (320,200), interpolation=cv.INTER_AREA)
cv.imshow("Original", img21)
img22 = cv.cvtColor(img21, cv.COLOR_BGR2GRAY)
cv.imshow("Gray", img22)
#laplacian
img23 = cv.Laplacian(img22, cv.CV_64F) #src, datadeck. laplacian finds gradient; some of em -ve, and absolute makes the -ve  +ve
img23 = np.uint8(np.absolute(img23))
cv.imshow("Laplacian", img23)#looks like on chalkboard or pencil drawing
#Sobel-computes x and y grads
img24 = cv.Sobel(img22, cv.CV_64F, 1, 0)#x,y, computes in x direction
img25 = cv.Sobel(img22, cv.CV_64F, 0,1)#x,y
img26 = cv.Sobel(img22, cv.CV_64F, 1,1)
img27 = cv.bitwise_and(img25, img26)
cv.imshow("Sobelx", img24)
cv.imshow("Sobely", img25)#lots of horizontal liness
cv.imshow("Sobel_combined", img26)
cv.imshow("His_combined", img27)#kind better
#Canny
img28 = cv.Canny(img22, 150, 175)#uses sobel at some point...gives cleaner edges...or sobel, laplacian not too common
cv.imshow("Canny", img28)
cv.waitKey(0) """


#face detection-using haarcascade; detection just finds a face using classifiers like haarcascades-doesnt need color, just edges n local binary patterns, recognition identifies face
""" img29 = cv.imread("C:/-VEES/thorn/mls/cvs/demos/one_face_1.jpg")
#img29 = cv.resize(img29, (640, 360), interpolation=cv.INTER_AREA)
cv.imshow("Actual face", img29)
img30 = cv.cvtColor(img29, cv.COLOR_BGR2GRAY)#coz skin tone doesnt really matter
cv.imshow("Grey face", img30)
haar_cascade = cv.CascadeClassifier("C:/-VEES/thorn/mls/cvs/demos/haar_face.xml")
face_rect = haar_cascade.detectMultiScale(img30, scaleFactor=1.1, minNeighbors=3)#min neighbours is no. of neighbours a rctangle should have to be called a face; returns rectangular coordinates as a list; lenght of face can be found using len of list
print(len(face_rect))#found 2 lol..maybe found the cat?...yea was the cat
for (x,y,w,h) in face_rect:
    cv.rectangle(img29, (x,y), (x+w, y+h), (0,255,0), thickness=2)
cv.imshow("Detected faces", img29)
img31 = cv.imread("C:/Users/user/OneDrive/Pictures/Screenshots/7-27-25/WIN_20250123_11_25_43_Pro.jpg")
img31 = cv.resize(img31, (640, 360), interpolation=cv.INTER_AREA)
img32 = cv.cvtColor(img31, cv.COLOR_BGR2GRAY)
rects = haar_cascade.detectMultiScale(img32,scaleFactor=1.9, minNeighbors=2)#higher min_neighours, higher sensitivity, scale factor actually made my face to be found
print(len(rects))
for(x,y,w,h) in rects:
    cv.rectangle(img31, (x,y), (x+w, y+h), (0,0,255), thickness=2)
cv.imshow("Detected", img31)#didnt find wallpaper; found Jace's face tho; haar_cascade really sensitive to noise
img33 = cv.imread("C:/-VEES/thorn/mls/cvs/demos/group.jpg")
#img33 = cv.resize(img31, (640, 360), interpolation=cv.INTER_AREA)
img34 = cv.cvtColor(img31, cv.COLOR_BGR2GRAY)
rects = haar_cascade.detectMultiScale(img34,scaleFactor=1.01, minNeighbors=3,)#higher min_neighours, higher sensitivity; more faces with lower sensitivity, scale factor actually made my face to be found..can start with 1.1 n 5; minimal values make it more prone to noise
print(len(rects))
for(x,y,w,h) in rects:
    cv.rectangle(img33, (x,y), (x+w, y+h), (0,0,255), thickness=2)
cv.imshow("Detected", img33)#didnt find wallpaper; found Jace's face tho; haar_cascade really sensitive to noise#faces kinda have to be perpendicular n kinda without accessories; for vids haar_cascades is made to check over every frame
cv.waitKey(0) """


#Face recognition using inbuilt recognition model
#mypeople = ["Liam", "Ariel", "Cavill"]..can do
""" peeps =[]
for i in os.listdir("C:/-VEES/thorn/mls/cvs/demos/peepol_train"):
    peeps.append(i)#good for long peeps i guess
print(peeps)
haar_cascade = cv.CascadeClassifier("C:/-VEES/thorn/mls/cvs/demos/haar_face.xml")
base_folder = r"C:/-VEES/thorn/mls/cvs/demos/peepol_train"
features=[]
labels=[]
def create_train():#loops over image, grabs face in image, adds to training set, containing features and labels
    for i in peeps:
        path = os.path.join(base_folder, i)#idk gets path to each folder..like liam only
        label = peeps.index(i)#name..basically..numerically
        for j in os.listdir(path):
            img_path = os.path.join(path, j)#path to image
            img_array = cv.imread(img_path)
            gray = cv.cvtColor(img_array, cv.COLOR_BGR2GRAY)
            faces_rect = haar_cascade.detectMultiScale(gray, scaleFactor=1.1, minNeighbors=4)
            for (x,y,w,h) in faces_rect:
                faces_roi = gray[y:y+h, x:x+w]#crops out region of interest
                features.append(faces_roi)
                labels.append(label)
create_train()
print(len(features))#44...i only have 26 images tho 
print(len(labels))#44
features = np.array(features, dtype='object')
labels = np.array(labels)#converts it to numpy array
face_recognizer = cv.face.LBPHFaceRecognizer_create()
face_recognizer.train(features, labels)
face_recognizer.save("trainer_face.yml")#makes a file that can be used..to detect faces like this one..anywhere else ig
np.save("features.npy", features)
np.save("labels.npy", labels)
print("Training done --------")
 """


#Contours-for isolated white areas in img, needs a gray binary img either black or white and objects detected with white 
""" img1 = cv.imread("C:/Users/user/OneDrive/Pictures/Screenshots/7-27-25/736x736.jpg")
img1 = cv.resize(img1, (300,300), interpolation=cv.INTER_AREA)
img = cv.cvtColor(img1, cv.COLOR_BGR2GRAY)
ret, img = cv.threshold(img, 127, 255, cv.THRESH_BINARY_INV)#higher than 127 to 0
contours, hierarchy = cv.findContours(img, cv.RETR_TREE, cv.CHAIN_APPROX_SIMPLE)#has two return values, needs only one color channel
for i in contours:
    if cv.contourArea(i) > 200:
        print(cv.contourArea(i))#ouputs area of contour; varying scale coz of noise, dismiss small vals
        #img, contour, contouridx, color, thickness
        cv.drawContours(img1, i, -1, (0,255,0), 1)
        x1, y1, w,h = cv.boundingRect(i)
        cv.rectangle(img1, (x1,y1), (x1+w,y1+h), (0,0,255), 2)
cv.imshow("img", img1)
cv.waitKey(0) """


