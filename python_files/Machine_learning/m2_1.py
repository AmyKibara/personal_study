##Ai-automates intellectul tasks-previously just predefined set of rules-like the game.AI; doesnt need layers..just rules 
##Neural_nets - uses layered representation of data; just input-rules-output,,two layers(IO) connected by rules; nn's got input layer, random layers of transformations that act on data..using predefined set of rules/weights, then combined and outputed
##ml-part of AI; figures out the rules , takes input,output, guesses rules n can later generate unknown outputs; standard may have like two layers
#Data-input info is features, label is output; what;s gonna be predicted
#unsupervised learning-creates model that can group data..just features, figures out which ones are similar nd clusters them,and new data is passed in and is grouped. , supervised learning-both features n labels passed in; takes input, tries to guess output, retweaks its algorithm until it starts getting it right; reinforcement learning-no data; has agent(model), environment n reward(given when agent gets closer to expected output, when output reached the model has the highest possible reward)
#tensorflow-allows image classification, data clustering, regression, reinforcement learning and natural language processing; has library of tools with a lot of math fxns; has graphs n sessions; creates a graph of variables/variable expressions...its values really arent computed yet; just defines the operations present in the code; can relate different computations/equations to each other; Session exectues part or the entire graph; starts at bottom with random constants n works its way up to partial computations
#for notebooks-%tensorflow_version 2.x then restart
#tensor-vector(datapoint..can have x dimension n y dimension..vectors can have lots of dimensions) generalized to higher dimensions; tensors be nD rrays of base datatypes; tensor represents a partially defined computation that will eventually produce a value; graph built of tensor objects; each tensor got a shape(dimesion of the data) and a data type(int, float,str, etc.) 
""" import tensorflow as tf
print(tf.version)
mystr = tf.Variable("Sttring_value", tf.string)#this is a tensor, wth content and datatype; have a shape of 1 for scalar values; the rank of a tensor is the no. of dimensions of a rensor, mystr is of rank 0, it is a scalar; its just one thing; shape()
mystrlist = tf.Variable(["yolo", "jokil", "kiop"], tf.string)
print(mystrlist)#shape=(2,) wit two list items, 3, with 3; rank 1
myotherlist = tf.Variable([["yoyo", "kili", "cow"], ["kitten", "popo", "dog"]],tf.string)
print(myotherlist)#shape=(2, 1); 2 list items, each with one item; no. of items in each list must be the same; rank 2;rank like deepest level of nested lists, rank 2 is matrix
print(tf.rank(myotherlist))#rank 2
print(tf.rank(mystr))#rank 0
print(mystr.shape)#()
print(mystrlist.shape)#(3,)
print(myotherlist.shape)#(2,3);shape is amount of elements that exists in each dimension; the shape of a tensor is sometimes unknown; can reshape elements....like if we have [1,2,3,4,5,6,7,8,9] with shape of (1,) can be [[1,2,3], [4,5,6], [7,8,9]] with shape of (3,3)
var1 = tf.ones([1,2,3])#tensor with 1 in list of shape(1,2,3)
print(var1)# [[[1,1,1],[1,1,1]]] shape= (1, 2, 3); six total elements
var2 = tf.reshape(var1, [2,3,1]) # [[[1],[1],[1]], [[1], [1], [1]]]
print(var2)
var3 = tf.reshape(var2, [3,-1])#requires 3 lists, and the -1,,tries to fit in the data into the three required lists, so final shape for the six elements will be (3,2) [[1,1], [1,1], [1,1]]; [-1, 3] is like i need n of lists each with 3 elements, so that gives me 2 lists with 3 elements; [-1, 1] gives me six lists, each with 1 element
print(var3)
var4 = tf.reshape(var3, [-1,1])
print(var4)#shape(6,1) [[1], [1], [1], [1], [1], [1]]
#types of tensors-tf.variable--the only one that can be changed during execution, immutable ones r constant, placeholder and sparsetensor; evaluating tensor makes a session and finds the value of a tensor
var5 = tf.ones([5,4,3,2])#ones or zeroes; 120 vals
print(var5)
var6 = tf.reshape(var5, [120])
print(var6)"""


#learning algorithms- linear regression: linear correspondence between data points-so we can get line of best fit; and now future data points can be predicted with line of best fit; input values not most of the time are more than 1; like 9 values, 8 inputs 1 output, 9 dimensional graph; in 2D y = mx + b; with this equation the values of y are obtained and vice versa, in higher dimensions..works the same tho, with all the data points except 1 
# classification, clustering, hidden markov models

""" from __future__ import absolute_import, division, print_function, unicode_literals
import numpy as np #optimized arrays for multidimensional calculations
import pandas as pd #data analytics tool that allows manipulations of datasets
import matplotlib.pyplot as plt #visualization of graphs
from IPython.display import clear_output #specififc for this one
import six #from six.moves import urllib; import tensorflow.compat.v2.feature_column as fc
import tensorflow as tf

dftrain = pd.read_csv("C:/-VEES/thorn/mls/ml2/train.csv")
dfeval = pd.read_csv("C:/-VEES/thorn/mls/ml2/eval.csv")#has less entries, shape of 264,9
print(dftrain.head())
print(dftrain.describe())#gives basic info like mean, minimun, max..for cols that that's applicable to
y_train = dftrain.pop("survived")#removes n returns survived col
y_eval = dfeval.pop("survived")
print(dftrain.head())#dftrain.head is simplified
print(dftrain.shape)#627,9..9 cols
print(y_train.shape)#(627,)..just a list with 627 items
print(y_train)
print(dftrain.loc[0], y_train.loc[0])#locates the first sample
#feature columns; categorical cols have non-numeric data..like cities..must be transofrmed to numerical data, numerical cols got no.s like age, fare; male n female can be just 0 and 1; class(first class, second class, third class) could be ..just numeric...same for all of em
non_numeric_cols = ["sex", "age", "n_siblings_spouses", "parch", "class", "deck", "embark_town", "alone"]
numeric_cols = ["age", "fare"]
refined_feature_cols = []#feature columns- all my x's
for i in non_numeric_cols:
    vocabulary = dftrain[i].dropna().unique()#gets my unique values per columns
    vocabulary = [str(v) for v in vocabulary]
    refined_feature_cols.append(tf.feature_column.categorical_column_with_vocabulary_list(i, vocabulary))#makes feature cols in form of numpy array with i for col name and vals in numbers for all different entries that couldve been there; instead of hard_coding it
for i in numeric_cols:
    refined_feature_cols.append(tf.feature_column.numeric_column(i, dtype=tf.float32))#just requires feature name and datatype(of the no.s i thinl)
print(refined_feature_cols)
#loading data done in batches..coz large data like 25TB wont all fit into RAM, this one done with 32 samples per batch; 1 at a time is slower; epoch's like how many times the model sees the same dataset; overfeeding tho can make it used to same data and just fails at testing stage. so start with lower epochs then work up; Input fxn defines how the dataset will be converted into batches at each epoch..it makes a tf.data.Dataset object from the dataframe
def make_input_fxn(x_data, y_data, epochs = 10, shuffle=True, batch_size=32):
    def input_fxn():#shuffles and groups into batches
        data_set = tf.data.Dataset.from_tensor_slices(dict(x_data), y_data)#creates the tf.data.dataset obj
        if shuffle:
            data_set = data_set.shuffle(1000)#randomizes data
        data_set = data_set.batch(batch_size).repeat(epochs)#splits into batches..over the no. of epochs
        return data_set
    return input_fxn #returns fxn object for use
train_fxn = make_input_fxn(dftrain, y_train)
eval_fxn = make_input_fxn(dfeval, y_train, epochs=1, shuffle=False)
linear_estimator = tf.estimator.LinearClassifier(feature_columns=refined_feature_cols)
linear_estimator.train(train_fxn)#trains my model
result = linear_estimator.evaluate(eval_fxn)#evaluates my model; stored in var for our analysis
clear_output()#clears console output
print(result['accuracy']) 
result = list(linear_estimator.predict(eval_fxn))
print(result) """


""" dftrain = pd.get_dummies(dftrain)#converts categorical cols into numeric
dfeval = pd.get_dummies(dfeval)
dfeval = dfeval.reindex(columns=dftrain.columns, fill_value=0)
model = tf.keras.Sequential([tf.keras.layers.Input(shape=(dftrain.shape[1],)), tf.keras.layers.Dense(1, activation='sigmoid')])
model.compile(optimizer='Adam', loss='binary_crossentropy', metrics=['accuracy'])
model.fit(dftrain, y_train, epochs=100, batch_size=32, verbose=0)
loss, accuracy = model.evaluate(dfeval, y_eval)
print(accuracy)#varies //0.78 """
