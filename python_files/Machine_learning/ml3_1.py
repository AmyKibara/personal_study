#print(tf.config.list_physical_devices("GPU"))
#sequential model is a list of layers; fit fxn takes in x(input-np array, tensors,dict somethingd, generator), y(labels also same format as x); normalization is making data simpler to process

#2100 participants, 1050 under 65, 1050 over 65; 5percent = 50 over 65 had no side effects, 50 under 65 had side effects
import numpy as np
from random import randint
from sklearn.utils import shuffle
from sklearn.preprocessing import MinMaxScaler
train_labels = []
train_inputs = []
for i in range(50):
    young_age = randint(13,64)#from 13 to 64
    old_age = randint(65,100)
    train_inputs.append(young_age)
    train_labels.append(1)
    train_inputs.append(old_age)
    train_labels.append(0)#0 being unaffected and 1 being affected
for i in range(1000):
    young_age = randint(13,64)#from 13 to 64
    old_age = randint(65,100)
    train_inputs.append(young_age)
    train_labels.append(0)
    train_inputs.append(old_age)
    train_labels.append(1)
#for i in train_labels[:50]:
    #print(i)
#transform to numpy arrays for fit fxn, then shuffle
train_inputs = np.array(train_inputs)
train_labels = np.array(train_labels)
train_labels, train_inputs = shuffle(train_labels, train_inputs)
#standardizing for efficient training
scaler = MinMaxScaler(feature_range=(0,1))
train_inputs = scaler.fit_transform(train_inputs.reshape(-1,1))#fit_transform doesnt accept 1D data, gotta reshape it
#for i in train_inputs[:50]:
    #print(i)#instead of from 13 to 100, we get a range from 0 and 1
import tensorflow as tf
from tensorflow import keras
from keras.models import Sequential
from keras.layers import Activation, Dense
from keras.optimizers import Adam
from keras.metrics import categorical_crossentropy
print(train_inputs[0].shape)#(1,)
model = Sequential([
    Dense(units=16, input_shape=(1,), activation='relu'), 
    Dense(units=32, activation='relu'), 
    Dense(units=2, activation='softmax')
])#input layer actually the first layer; input shape is shape of one data sample...2 final nodes for 0 or 1,,,ig; softmax gives probabilities for each class
model.summary()#gives general architecture
model.compile(optimizer=Adam(learning_rate=0.0001), loss="sparse_categorical_crossentropy", metrics=['accuracy'])#prepares model for training
print("Training...")
model.fit(x=train_inputs, y=train_labels, batch_size=10, epochs=30, shuffle=True, verbose=0, validation_split=0.1)#shuffle default is true ; val sets can be either completely separate, then passed in to fit as the validation_data; or validation split done by the fit method by a percent; validation_split=0.1; should kinda be shuffled idk ig; always shuffle; verbose was initially 2
print("Training complete")
test_inputs = []
test_labels = []
for i in range(30):
    young_age = randint(13,64)#from 13 to 64
    old_age = randint(65,100)
    test_inputs.append(young_age)
    test_labels.append(1)
    test_inputs.append(old_age)
    test_labels.append(0)#0 being unaffected and 1 being affected
for i in range(400):
    young_age = randint(13,64)#from 13 to 64
    old_age = randint(65,100)
    test_inputs.append(young_age)
    test_labels.append(0)
    test_inputs.append(old_age)
    test_labels.append(1)
test_inputs = np.array(test_inputs)
test_labels = np.array(test_labels)
test_labels, test_inputs = shuffle(test_labels, test_inputs)
test_inputs = scaler.fit_transform(test_inputs.reshape(-1,1))
predictions = model.predict(x=test_inputs, batch_size=10, verbose=0)#for each sample, returns two robalilities...probability of being 0 as 0.99 and 1 being 0.01
most_probable = np.argmax(predictions, axis=-1)#index of prediction with highest probability; can be visualized with confusion matrix against test_labels
#for i in most_probable[:10]:
    #print(i)
from sklearn.metrics import confusion_matrix
import itertools
import matplotlib.pyplot as plt
con_mat = confusion_matrix(y_true=test_labels, y_pred=most_probable)
def plot_con_mat(cm, classes, normalize=False, title="Conmat", cmap = plt.cm.Blues):
    plt.imshow(cm, interpolation='nearest', cmap=cmap)
    plt.title = title
    plt.colorbar()
    tick_marks = np.arange(len(classes))
    plt.xticks(tick_marks, classes, rotation=45)
    plt.yticks(tick_marks, classes)
    if normalize:
        cm = cm.astype("float")/cm.sum(axis=1)[:, np.newaxis]
        print("Normalized confucsion matrix")
    else:
        print("Con mat without normalization")
    print(cm)
    thresh = cm.max()/2
    for i, j in itertools.product(range(cm.shape[0]), range(cm.shape[1])):
        plt.text(j,i,cm[i,j], horizontalalignment='center', color='white' if cm[i,j]>thresh else 'black')
    plt.tight_layout()
    plt.ylabel("True label")
    plt.xlabel("Predicted label")
plot_labels=["0--unaffected", "1--affected"]
plot_con_mat(cm=con_mat, classes=plot_labels, title="Conmat")#think it works best on notebook, white for actually wrong, blue for correct
#saving a model, as an h5 file or keras coz terminal told me so, saves architecture, weights, loss n optimizers, state of optimizer; saving as json file saves architecture of model, only layers
import os.path
if os.path.isfile('C:/-VEES/thorn/mls/mlls/ml3/ml3_1_model.keras') is False:
    model.save("C:/-VEES/thorn/mls/mlls/ml3/ml3_1_model.keras")
from keras.models import load_model
new_model = load_model("C:/-VEES/thorn/mls/mlls/ml3/ml3_1_model.keras")
new_model.summary()
#print('Comparisons')
#print(model.get_weights())
#print(new_model.get_weights())
#print(model.optimizer)
#print(new_model.optimizer)
json_model = model.to_json()
print(type(json_model))#str, only architecture
#yaml_model = model.to_yaml()
#print(type(yaml_model))
from keras.models import model_from_json
new_json_model = model_from_json(json_model) 
new_json_model.summary()
if os.path.isfile("C:/-VEES/thorn/mls/mlls/ml3/ml3_1_weights.weights.h5") is False:
    model.save_weights("C:/-VEES/thorn/mls/mlls/ml3/ml3_1_weights.weights.h5")
model2 = Sequential([
    Dense(units=16, input_shape=(1,), activation='relu'), 
    Dense(units=32, activation='relu'),
    Dense(units=2, activation='softmax')
])
model2.load_weights("C:/-VEES/thorn/mls/mlls/ml3/ml3_1_weights.weights.h5")
w1 = model.get_weights()
w2 = model2.get_weights()
