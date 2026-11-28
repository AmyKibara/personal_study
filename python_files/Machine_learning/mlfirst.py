import numpy as np
import pandas as pd#reads my data ig
import matplotlib.pyplot as plt#plots my data
from imblearn.over_sampling import RandomOverSampler #for even sampling 
from sklearn.preprocessing import StandardScaler#for even scale
from sklearn.neighbors import KNeighborsClassifier#packages instead of hardcoding stuff, this for knn model
from sklearn.metrics import classification_report
from sklearn.naive_bayes import GaussianNB
from sklearn.linear_model import LogisticRegression
from sklearn.svm import SVC
import tensorflow as tf


#makes predictions; in supervised learning it can predict discrete classes(classification), multiclass classification for different classes, like hotdog, pizza, bun; orange/apple/pear, and binary classification for two discrete ones, like pizza notpizza, cat/dog;; regression predicts continuous values, like temp of tomowwow; feature vectors fed into model, model trys to predict value then its compared to actual value and then improved{trained} for further iterations; of a complete data set, it's split into datasets for training, features fed into model and values predicted n true r compared and loss is how different they r, then adjustments made, validation to check if model can handle unseen data, loss not fed back into the model, model with lowest loss adapted and testing to..test, could be like 80/10/10 or 60/20/20 ;; L1 loss takes sum of all the diff btwn real and predicted value and makes it absolute, L2 loss takes diff and squares that, then sums, and Binary Cross Entropy loss, where loss decreases as performance gets better; accuracy is how many times/percentage of how many times its correct 

#Gamma particles; Each row is different sample, each col represents diff. feature.; feature vector is values of features in one sample and target is output of feature vector that is trynna be predicted.Feature matrix features plus their vectors and labels/target vector title plus targets In this one camera records light patterns, properties to distinguish btwn gamma particle rays n hadron rays; supervised learning coz our final value known....rn, the label is known, unsupervized works without labels, just inputs; might find patterns in the data, reinforcement with 'rewards' and penalties
col_names = ["flength", "fwidth", "fsize", "fconc", "fconc1", "fAsym", "fM3long", "fM3trans", "falpha", "fdist", "myclass"]#10 features...that help predict value of chosen label, in this case myclass is label; features may be qualitative-with finite categories; no order, nominal; one-hot encoding2, where if input matches category its made a 1, and the other digits made 0 for that feature..i think; ordinal data, like age or...scales of likeness have some inherent order, can be marked from 1 to 5..ordered quantitative-discrete for ints or continous
data = pd.read_csv("c:/-VEES/thorn/mls/ml/magic04.data", names=col_names)#adding r prevents them escape-sequences; or could use forward slashes; this loads it into memory, displays no.n in terminal; csv for comma separated values
data["myclass"] = (data["myclass"]=="g").astype(int)#returns true if value g evaluates to true, it gets converted to an int 1, else is 0 for h, coz computer works best with numbers instead of letters, makes it 1's n 0's instead of g and h
print(data.head())#first 5 rows
letter = data["myclass"].unique()#maybe gives me..values idk, returns g n h, the only two in ..gives me the unique vals, i don't think there's a unique for continous data...idk
print(letter)

""" for i in col_names[:-1]:#or data.columns, all except last element, so makes a graph of every column there
    plt.hist(data[data["myclass"]==1][i], color = "blue", label = "gamma", alpha = 0.7, density = True)#for all where myclass is 1, then takes only the one col, coz we wanna print data[i] the data cols, where myclass is 1; then added; alpha is transparency, label is key values, density ormalises distributions
    plt.hist(data[data["myclass"]==0][i], color = "red", label = "hadron", alpha = 0.7, density = True)#mmm maybe plots data[i] only if data myclass is 0
    plt.title(i)
    plt.ylabel("probabilitee for success")#for y axis
    plt.xlabel(i)
    plt.legend()
    plt.show() """

mytrain, myvalid, mytest = np.split(data.sample(frac=1), [int(0.6*len(data)), int(0.8*len(data)) ])#sample shuffles data, mytrain takes 60% of the total length of the data, makes it an int, then btwn 60 n 80% for validation, remaining for test
def scale_dataset(mydata, oversample = False):#fxn to ...give a common scale to the data values tha r like 100, and 0.00009, finds an inbetween ig
    x = mydata[mydata.columns[:-1]].values#these r cols maybe, assuming label will always be the last thing; up to last - 1 col, take vals; maybe takes///// data.cols[i] gives series_name for one col, data[data.cols[i]] gives column with its vals within value, data[data.cols[i]].vals gives all the valuers in the data
    y = mydata[mydata.columns[-1]].values#final columns, assumes label is last col
    myscaler = StandardScaler()#inbuilt scaler for uniformity of numbers
    x = myscaler.fit_transform(x)
    if oversample:
        sampler = RandomOverSampler()#for oversampling for even.ness
        x,y = sampler.fit_resample(x,y)#makes it even
    data = np.hstack((x,np.reshape(y, (-1,1))))#stacks two arrays..makes a table ig idk; -1 same as len(y); makes it 2d array like x; infers what dimension lenght would be; shape just takes..whatever reshape makes a 2d array with the 1 column that was already preset, and -1 for however many rows as needed
    return data,x,y
mytrain, x_train, y_train = scale_dataset(mytrain, oversample=True)#creating oversampled and scaled trained dataset; and since fxn returns three values...x_train n y_train are the same lenght now too
#print(len(mytrain[mytrain["myclass"]==1]))
#print(len(mytrain[mytrain["myclass"]==0]))#waay smaller, so we gotta oversample from this, just so that model can learn how the 0's behave
sum(y_train==1)
sum(y_train==0)
myvalid, x_valid, y_valid = scale_dataset(myvalid, oversample=True)#creates the datasets.
mytest, x_test, y_test = scale_dataset(mytest, oversample=False)#doesnt need to be refined for oversampling

#knn/ k-nearest neighbours; takes majority of smaple, k for how many guuys to pick where prediction based on closest data points. like if 3 guys are hungry then most probs the 4th is too; distance fxn like eucledian(straight line distance, delta x squared plus y diff squared then rooted, pythagorean, two dimensions for two..feaures, ten dimensions squared n all for ten features etc),
knn_model = KNeighborsClassifier(n_neighbors=3)#thats the k;
knn_model.fit(x_train, y_train)#trains it
y_preds = knn_model.predict(x_test)#maybe takes the features as a constructor thingsy..parameter..arguments 
print(y_preds)#predicted vals
print(y_test)#actual values
print("KNN", classification_report(y_test, y_preds))

#Naive Bayes model: Bayes rule consideres what is probability of some event happening given a condition; probability's always sum up to 1- not too high like knn model
nb_model = GaussianNB()
nb_model.fit(x_train, y_train)
mypreds = nb_model.predict(x_test)
print(mypreds)
print(y_test)
print("NB", classification_report(y_test, mypreds))

#logistic regression-graph.like, of one feature...againsnt how many 1's and 0's are there...uses regression to guess values
lg_model = LogisticRegression()#takes many parameters that can be varied to give best results 
lg_model.fit(x_train, y_train)
preds3 = lg_model.predict(x_test)
print(preds3)
print(y_test)
print("LG", classification_report(y_test, preds3))#actual data, then prdicted data

#support vector machines-two features...yeak...with transforms to find hyperplane that splits the labels into groups....with margins too
svm_model = SVC()#also got refinable args n parameters
svm_model.fit(x_train, y_train)
preds4 = svm_model.predict(x_test)
print(preds4)
print(y_test)
print("SVM:", classification_report(y_test, preds4))

#neural networks-refines data through layers-making from scratch is like...can be slow andhas like bugs n stuff, tensorflow makes it easy to define models, allowing enough control; sequential for each layer after the next, dense for each neuron connected to the next
#relu like anything leow 0, is 0..and anything past that is linear
def plot_history(history):#copy_pasted; plots loss over all the cycles; same for accuracy
    fig , (ax1, ax2) = plt.subplots(1,2, figsize=(10,4))#1 roww, 2 cols; plots accuracies on the second axis
    ax1.plot(history.history['loss'], label='loss')
    ax1.plot(history.history['val_loss'], label='val_loss')
    ax1.set_xlabel('Epoch')#trial
    ax1.set_ylabel('Binary crossentropy')
    ax1.grid(True)

    ax2.plot(history.history['accuracy'], label='accuracy')
    ax2.plot(history.history['val_accuracy'], label='val_accuracy') #validation accuracy
    ax2.set_xlabel('Epoch')#trial
    ax2.set_ylabel('Binary crossentropy')
    ax2.grid(True)
    plt.show()
""" def plot_accuracy(history):#copy_pasted
    plt.plot(history.history['accuracy'], label='accuracy')
    plt.plot(history.history['val_accuracy'], label='val_accuracy')#validation accuracy
    plt.xlabel('Epoch')#trial
    plt.ylabel('Binary crossentropy')
    plt.legend()
    plt.grid(True)
    plt.show() """
def trainer_fxn(x_train, y_train, num_nodes, dropout_prob, learning_rate, batch_size, epochs):
    nn_model = tf.keras.Sequential([
        tf.keras.layers.Dense(num_nodes, activation='relu',input_shape=(10,)),#each sample has 10 features, 10,1 got 10 time steps, and each time step got 1 feature
        tf.keras.layers.Dropout(dropout_prob),#prevents overfitting by dropping certain nodes
        tf.keras.layers.Dense(num_nodes, activation='relu'),
        tf.keras.layers.Dense(1, activation='sigmoid')#projects predictions to wither be 0 or 1, coz thats all we got
    ])
    nn_model.compile(optimizer =tf.keras.optimizers.Adam(learning_rate), loss="binary_crossentropy", metrics = ["accuracy"])#uuuuuuuuhhh...considers loss and accuracy..as..metrics..for growth in learnings
    histry = nn_model.fit(x_train, y_train, epochs = epochs, batch_size = batch_size, validation_split = 0.2, verbose = 0)#creates its own validation set too, verbose prevents printing of trains; can passs in own valid_set
    return nn_model, histry
least_val_loss = float('inf')#infinity
least_loss_model = None
epochs = 1#maybe it tries the same data with the same parameters and gets..the best..or avg idk
#grid search
for num_nodes in [16]:#16,32,64
    for dropout_prob in [0]:
        for lr in [0.01]:
            for batch_size in [32]:
              print(f"{num_nodes} nodes, dropout {dropout_prob},lr {lr}, batch size {batch_size}")
              model, history = trainer_fxn(x_train, y_train, num_nodes, dropout_prob, lr, batch_size, epochs)  
              valid_loss = model.evaluate(x_valid, y_valid)[0]
              plot_history(history)
              if valid_loss < least_val_loss:
                  least_val_loss = valid_loss
                  least_loss_model = model#gives best model, each time loss is less it saves that one
preds4 = least_loss_model.predict(x_test)#takes model with leeast loss
preds4 = (preds4 > 0.5).astype(int).reshape(-1,1)#makes it into...
print(classification_report(y_test, preds4))




