import numpy as np
import random
import pandas as pd
import tensorflow as tf
import matplotlib.pyplot as plt
import tensorflow_datasets as tfds
from keras import models, layers
data_set, data_info=tfds.load("food101", shuffle_files=True, as_supervised=True, with_info=True)
train_set, valid_set = data_set["train"], data_set["validation"]
fig = tfds.show_examples(train_set, data_info)
MAX_LEN = 128
HOTDOGS = 55
train_set = train_set.map(lambda image, label:(tf.cast(tf.image.resize(image, [MAX_LEN, MAX_LEN]), dtype=tf.int32), tf.cast(label == HOTDOGS, tf.int32)))
valid_set = valid_set.map(lambda img, label:(tf.cast(tf.image.resize(img, [MAX_LEN, MAX_LEN]), dtype=tf.int32), tf.cast(label == HOTDOGS, tf.int32)))
for image, label in train_set.take(1):
    print(label)
    print(label.shape)
    print(label.dtype) #tf.Tensor(0, shape=(), dtype=int32)()<dtype: 'int32'>
train_size, val_size = 750, 250
batch_size=16
train_dogs = train_set.filter(lambda img, label: label == 1).repeat(3)#filters out if label is 1, multiplies by 3 and creates new dataset
train_not_dogs = train_set.filter(lambda img, label: label == 0)
val_dogs = valid_set.filter(lambda img, label: label == 1).repeat(3)
val_not_dogs = valid_set.filter(lambda img, label: label == 0)
train_set = tf.data.Dataset.sample_from_datasets([train_dogs, train_not_dogs], [0.5, 0.5], stop_on_empty_dataset=True)#weights from the 2 datasets
train_set = train_set.cache().batch(batch_size).prefetch(tf.data.AUTOTUNE)
valid_set = tf.data.Dataset.sample_from_datasets([val_dogs, val_not_dogs], [0.5, 0.5], stop_on_empty_dataset=True)
valid_set = valid_set.cache().batch(batch_size).prefetch(tf.data.AUTOTUNE)#cache saves data at some point for quick retrival, batching a number of samples instead of 1 at a go; prefetch overlaps processing and reading data
for image_batch, label_batch in train_set.take(1):
    print(image_batch)
    print(label_batch)
augmentor = tf.keras.Sequential([tf.keras.layers.RandomFlip('horizontal'), tf.keras.layers.RandomRotation(0.2)])
for i, _ in data_set["train"].take(1):
    image = i
#plt.imshow(image)
image = tf.cast(tf.expand_dims(image, 0), tf.float32)
image/=255.0
plt.figure(figsize=(10,10))
for i in range(9):
    rotated_img = augmentor(image)
    ax = plt.subplot(3,3,i+1)
    plt.imshow(rotated_img[0])
    plt.axis("off")
random.seed(0)
nn_model = models.Sequential()
nn_model.add(layers.Rescaling(1./255))#0-1..instead of 0-255
nn_model.add(augmentor)
nn_model.add(layers.Conv2D(64, (3,3), activation='relu', input_shape=[MAX_LEN, MAX_LEN, 3]))
nn_model.add(layers.MaxPooling2D(2,2))
nn_model.add(layers.Dropout(0.25))
nn_model.add(layers.Conv2D(64, (3,3), activation='relu', kernel_regularizer=tf.keras.regularizers.l2(1e-4)))
nn_model.add(layers.MaxPooling2D(2,2))
nn_model.add(layers.Dropout(0.25))
nn_model.add(layers.Conv2D(32, (3,3), activation='relu', kernel_regularizer=tf.keras.regularizers.l2(1e-4)))
nn_model.add(layers.Flatten())
nn_model.add(layers.Dense(128, activation='relu'))
nn_model.add(layers.Dropout(0.25))
nn_model.add(layers.Dense(1))
lr = 0.0001
nn_model.compile(optimizer=tf.keras.optimizers.Adam(lr),loss= tf.keras.losses.BinaryCrossentropy(from_logits=True), metrics=['accuracy'])
epochs=5
history=nn_model.fit(train_set, validation_data=valid_set, epochs=epochs, verbose=1)