#Task 2.1
import cv2
my_img = cv2.imread("ramen.jpg")

#resizing
def resizer(img, w, h):
    new_dimesions = (w,h)
    return cv2.resize(img, new_dimesions)
large_img = resizer(my_img, 600, 600)
cv2.imshow("Original Image (373x373)", my_img)#original image dimensions = (373, 373)
cv2.imshow("Enlarged image (600x600)", large_img)
cv2.waitKey(0)
cv2.destroyAllWindows()

#cropping
def cropper(img, x1, y1, x2, y2):
    new_img = img[x1:x2, y1:y2]
    return new_img
cropped_img = cropper(my_img, 0, 0, 100, 300)#height of 100, width of 300
cv2.imshow("Original Image", my_img)
cv2.imshow("Cropped image", cropped_img)
cv2.waitKey(0)
cv2.destroyAllWindows()

#rotating
def rotate(img, angle):
    height, width = img.shape[:2]
    rotation_point = (height//2, width//2)
    rotation_matrix = cv2.getRotationMatrix2D(rotation_point, angle, 1)
    dimensions = (height, width)
    return cv2.warpAffine(img, rotation_matrix, dimensions)
rotated_img = rotate(my_img, 45)
cv2.imshow("Original Image", my_img)
cv2.imshow("Rotated image", rotated_img)
cv2.waitKey(0)
cv2.destroyAllWindows()