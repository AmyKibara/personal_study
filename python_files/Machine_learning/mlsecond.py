#linear regression-goat is to find line of best fit, linear y=mx+c with m the grad and c the y-intercept, with x values the features, and y the label, and given a new x thn the y_hat would be along the line of best_fit. Residual/error is absolute diffrence of |y_actual - y_hat(pred)|; goal is to reduce the sum of the residuals; can be sqaured then summed-that adds higher penalty- simple linear regression, with y=b0 +b1x; multiple linear regression for multiple values of x; equation becomes y=b0 + b1x1  +...+ bnxn; Assumptions made are linearity..where y increases as x increases; independence is where one value/point/samples r independent; Normality is in the graph of residulals against x, where the points have to follow a normal distribution; homoskedasticity is variance of the points should be almost the same; shouldn't idk decrease...yea;
#evaluations for it: Mean Absolute error takes all absoluteresiduals sums em up and divides by no. of points; gives average value between predicted value and actual value--mean squared error sums up all errs, squres them, divides by points to find mse. ; root mean sqaured err; finds root of mse to find how far y_hat diff from y_act instead of y_hat sqaured; coefficient of determination R sqaured = 1-rss/tss (1-sum of squared residuals--err wrt predicted vals; smaller than tss/total sum of squares that takes each y value-mean of y's then sqaured--err wrt the avg values)r squared real small; adjusted r squared adjusts for every term/feature improves the model 

import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
from imblearn.over_sampling import RandomOverSampler
from sklearn.preprocessing import StandardScaler
from sklearn.linear_model import LinearRegression
import copy
import seaborn as sns
import tensorflow as tf

#bike shaes..per hour...buh this one takes for only one hour- were trynna predict bike count
data_cols = ["bike_count", "hour", "temp", "humidity", "wind", "visibility", "dew_pt_temp", "radiation", "rain", "snow", "functional"]
df = pd.read_csv("C:/-VEES/thorn/mls/ml/SeoulBikeData.csv").drop(["Date", "Holiday", "Seasons"], axis=1)#forgets about those cols
#print(df.head())
df.columns = data_cols#rewrites col names to my col naes
df["functional"] = (df["functional"] == "Yes").astype(int)
df = df[df["hour"] == 12]#only noon
#print(df.head)
df = df.drop(["hour"], axis=1)
""" for i in df.columns[1:]:#every col except the first(0)
    plt.scatter(df[i], df["bike_count"])#x,y
    plt.title(i)
    plt.ylabel("Bike count at noon")
    plt.xlabel(i)
    plt.show() """
df = df.drop(["wind", "visibility", "functional"], axis=1)
print(df.head())
""" for i in df.columns[1:]:#every col except the first(0)
    plt.scatter(df[i], df["bike_count"])#x,y
    plt.title(i)
    plt.ylabel("Bike count at noon")
    plt.xlabel(i)
    plt.show() """
train, val, test = np.split(df.sample(frac=1), [int(0.6*len(df)), int(0.8*len(df))])

def get_xy(dataframe,y_label, x_label=None):#y_label defined before x_label coz..its positional
    dataframe = copy.deepcopy(dataframe)#we're making copy coz of editings
    #extracting x
    if x_label is None:#if x_label is none, which is everythin; it takes every value except y label
        x = dataframe[[i for i in dataframe.columns if i!= y_label]].values#i really dont know y this one is here
    else:
        if len(x_label) == 1:#for...simple linear regression...in the case where the x is only one feature ig
            x = dataframe[x_label[0]].values.reshape(-1,1)#reshaping
        else:
            x = dataframe[x_label].values
    y = dataframe[y_label].values.reshape(-1,1)#i think these our preds or whatevs
    data = np.hstack((x,y))
    return data,x,y
#simple linear regression; uses one value of x, like temp
_, x_train_temp, y_train_temp = get_xy(train, "bike_count", x_label=["temp"])
_, x_val_temp, y_valid_temp = get_xy(val, "bike_count", x_label=["temp"])
_, x_test_temp, y_test_temp = get_xy(test, "bike_count", x_label=["temp"])
temp_model = LinearRegression()
temp_model.fit(x_train_temp, y_train_temp)
print(temp_model.coef_, temp_model.intercept_)
print(temp_model.score(x_test_temp, y_test_temp))#me r squared 0 means no association lol that's bad; higher values for how much the two values would co-relate

""" plt.scatter(x_train_temp, y_train_temp, label="data", color="blue")#plots my points
x = tf.linspace(-20,40,100)#i think this my line of best fit, plots my lineover range of -24 n 40 takes 100 items
plt.plot(x, temp_model.predict(np.array(x).reshape(-1,1)), label = "Fit", color="red", linewidth=3)#predicts x n makes x into an array, shapes in n plots it
plt.legend()#key 
plt.title("bikes v temp")
plt.ylabel("bike count")
plt.xlabel("temp")
plt.show() """
def plot_loss(history):#copy_pasted
    plt.plot(history.history['loss'], label='loss')
    plt.plot(history.history['val_loss'], label='val_loss')#validation accuracy
    plt.xlabel('Epoch')#trial
    plt.ylabel('Mean squeared err')
    plt.legend()
    plt.grid(True)
    plt.show()
train, val, test = np.split(df.sample(frac=1), [int(0.6*len(df)), int(0.8*len(df))])
_, x_train_all, y_train_all = get_xy(train, "bike_count", x_label=df.columns[1:])
_, x_val_all, y_valid_all = get_xy(val, "bike_count", x_label=df.columns[1:])
_, x_test_all, y_test_all = get_xy(test, "bike_count", x_label=df.columns[1:])
mul_model = LinearRegression()
mul_model.fit(x_train_all, y_train_all)
print(mul_model.score(x_test_all, y_test_all))#improves, which is actually good

#single linear regression with neural net-uses back propagation..with the learning rates n all
temp_normalizer = tf.keras.layers.Normalization(input_shape=(1,), axis=None)#normalization layer
temp_normalizer.adapt(x_train_temp.reshape(-1))
temp_nn_model = tf.keras.Sequential([
    temp_normalizer,
    tf.keras.layers.Dense(1)#one layer without any activation fxns makes it linear
])
temp_nn_model.compile(optimizer=tf.keras.optimizers.Adam(learning_rate=0.1), loss="mean_squared_error")
history = temp_nn_model.fit(x_train_temp.reshape(-1), y_train_temp, verbose=0, epochs =10, validation_data=(x_val_temp, y_valid_temp)
)
#plot_loss(history)
""" plt.scatter(x_train_temp, y_train_temp, label="data", color="blue")#plots my points
x = tf.linspace(-20,40,100)#i think this my line of best fit, plots my lineover range of -24 n 40 takes 100 items
plt.plot(x, temp_nn_model.predict(np.array(x).reshape(-1,1)), label = "Fit", color="red", linewidth=3)#predicts x n makes x into an array, shapes in n plots it
plt.legend()#key 
plt.title("bikes v temp")
plt.ylabel("bike count")
plt.xlabel("temp")
plt.show() """

""" normalizer = tf.keras.layers.Normalization(input_shape=(6,), axis=None)
normalizer.adapt(x_train_all.reshape(-1))
nn_all_model = tf.keras.Sequential([normalizer, tf.keras.layers.Dense(1)])
nn_all_model.compile(optimizer=tf.keras.optimizers.Adam(learning_rate=0.1), loss="mean_squared_error")
history = nn_all_model.fit(x_train_all.reshape(-1), y_train_all, verbose=0, epochs =10, validation_data=(x_val_all, y_val_all))
plot_loss(history) """
#neural_model with layers
layered_normalizer=tf.keras.layers.Normalization(input_shape=(6,), axis=-1)
layered_normalizer.adapt(x_train_all)
nn_layered_model= tf.keras.Sequential([
    layered_normalizer, 
    tf.keras.layers.Dense(32, activation='relu'),
    tf.keras.layers.Dense(32, activation='relu'),
    tf.keras.layers.Dense(1),
    ])
nn_layered_model.compile(optimizer=tf.keras.optimizers.Adam(learning_rate=0.001), loss="mean_squared_error")
new_histry = nn_layered_model.fit(x_train_all, y_train_all, epochs=100, verbose=0, validation_data=(x_val_all, y_valid_all))
plot_loss(new_histry)
#MSE comparisons
y_pred_layered = nn_layered_model.predict(x_test_all)
y_pred_lr = mul_model.predict(x_test_all)
def MSE(preds, actual):
    return (np.square(preds-actual)).mean()
print(MSE(y_pred_layered, y_test_all))#actually higher loss
print(MSE(y_pred_lr, y_test_all))
ax = plt.axes(aspect="equal")
plt.scatter(y_test_all, y_pred_layered, label="Layerd NN")
plt.scatter(y_test_all, y_pred_lr, label="Linear regress")
plt.xlabel("actual vals")
plt.ylabel("preds")
limits=[0,1800]
plt.xlim(limits)
plt.ylim(limits)
plt.legend()
_ = plt.plot(limits, limits, c="red")#i think this just draw a diagonal line
plt.show()
