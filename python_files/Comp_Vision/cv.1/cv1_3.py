import numpy as np
import cv2 as cv
""" haar_cascade = cv.CascadeClassifier("C:/-VEES/thorn/mls/cvs/demos/haar_face.xml")
mypeople = ["Liam", "Ariel", "Cavill"]
features = np.load("C:/-VEES/features.npy", allow_pickle=True)
labels = np.load("C:/-VEES/labels.npy")
face_recognizer = cv.face.LBPHFaceRecognizer_create()#not the best model tho
face_recognizer.read("C:/-VEES/trainer_face.yml")
img1 = cv.imread("C:/-VEES/thorn/mls/cvs/demos/peepol - eval/cavill_png/20251031403_1.jpg")
gray1 = cv.cvtColor(img1, cv.COLOR_BGR2GRAY)
cv.imshow("Person", gray1)
face_rect = haar_cascade.detectMultiScale(gray1, 1.1, 4)
for(x,y,w,h) in face_rect: 
    face_roi = gray1[y:y+h, x:x+h]
    label, confidence = face_recognizer.predict(face_roi)
    print(f'Label={mypeople[label]} with confidence of {confidence}')#confidence like accuracy val
    cv.putText(img1, str(mypeople[label]), (20,20), cv.FONT_HERSHEY_COMPLEX, 1, (0,255,0), thickness=2)
    cv.rectangle(img1, (x,y), (x+w, y+h), (0,255,0), thickness=2)
cv.imshow("Found face", img1)
cv.waitKey(0) """


#pip install canaro...how do i check for gpu- accelerator
#simpsons characters dataset
""" import os
import caer
import canaro
import numpy as np
import cv2 as cv
import gc
import matplotlib.pyplot as plt
import tensorflow as tf
#from tensorflow.keras.callbacks import LearningRateScheduler
#all images have to be resized to the same pixel.no. size; 80,80 woorks well
img_size = (80,80)
channels=1#color channels not needed; greyscale
char_path=r"dataset"
char_dict={}
for i in os.listdir(char_path):
    char_dict[i] = len(os.listdir(os.path.join(char_path,i)))#goes through every folder in the dataset, finds how many images in that folder, and then stored in char_dict
char_dict = caer.sort_dict(char_dict, descending=True)#sorts in descending order
characters = []
count = 0
for i in char_dict:
    characters.append(i[0])
    count+=1
    if count>=10:
        break;
print(characters)
train = caer.preprocess_from_dir(char_path, characters, channels = channels, IMG_SIZE=img_size, isShuffle = True, verbose=0)#preprocessing data
len(train)
#showing one image
plt.figure(figsize=(30,30))
plt.imshow(train[0][0], cmap="gray")#plt over cv coz cv doesn't show too well for notebooks
plt.show()
featureSet, labels = caer.sep_train(train, img_size)#returns 4d tensor of featureset
#normalizing featureSet(0,1)--faster
featureSet = caer.normalize(featureSet)
labels = tf.keras.utils.to_categorical(labels, len(characters))
#splitting data
x_train, x_val, y_train, y_val = caer.train_val_split(featureSet, labels, val_ratio = 2)#20% for validation data
#deleting extra data
del train
del featureSet
del labels
gc.collect()
#image data generator generates new images from already existing images to make it perform better
batch_size = 32
epochs=10
datagen = canaro.generators.imageDataGenerator()
train_gen = datagen.flow(x_train, y_train, batch_size=batch_size)
#creating the model
model = canaro.models.createSimpsonsModel(img_size, channels, output_dims = len(characters), loss="binary_crossentropy", decay="1e-6", learning_rate=0.001, momentum=0.9, nesterov = True)
model.summary()#ig it shows me my layers
#callbacks list-schedule learning rate at intervals
callbacks_list = [LearningRateScheduler(canaro.lr_schedule)]
training = model.fit(train_gen, steps_per_epoch=len(x_train)/batch_size, epochs=epochs, validation_data = (x_val, y_val),validation_steps=len(y_val)/batch_size, callbacks = callbacks_list)

test_path = r"random.img"
img = cv.imread(test_path)
plt.imshow(img, cmap="gray")
plt.show()
def prepare(img):
    img = cv.cvtColor(img, cv.COLOR_BGR2GRAY)
    img = cv.resize(img, img_size)
    img = caer.reshape(img, img_size, 1)
    return img
predictions = model.predict(prepare(img))
print(characters[np.argmax(predictions[0])])#gives label
plt.imshow(img)
plt.show() """