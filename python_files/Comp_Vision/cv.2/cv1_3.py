#Node/neuron is like..eg.line of best fit..is a fxn; relu (rectified linear unit) is like line of best fit that goes to 0 when y = 0..no negative values....gradient is 1 for all positive values..or sth
#types of neural network architectures; cnn's convolutional neural networks for vision, audio ..represented as 1D time series/sequence-recurring nn, language also sequence too, more complex rnn's autonomous cnn..hybrid or custom; standard models too with just,,,standard nodes n layers
#structured data like...specific ordered data, probably tabilized; unstructured like image, text, audio
#traditional learning models like log regs n svms had like...a point where perfomance just...became constant even with increasing data(plateaus).; neural net performance increases with more data

#logistic regression..in...binary classification..seems like binary- like true 1 or 0 of cat n not-cat; with an image, got..three frames/matrices i think marices better(3 64x64 matrices for a 64px img) of bgr, each pixel with its own intensity of red or blue or green. pixel intensity values are unrowed..into feature vector x that takes all pixel values into one long feature vector; total values will be 64 x 64 x 3 = 12288; m is no. of training examples..so multiple pics...coz 1 pic is one column, n is no. of values, so final matrix X is n rows x m columns, X.shape(n, m); y also stacked in cols Y y1 - ym with Y.shape(1, m); yhat = P(y=1|x)..whats the chance this is a cat pic 0<yhat<1; can use a line of best fit..yhat = wx + b; but this can give negative values or values > 1; so use sigmoid fxn on it that goes smoothly from 0 to 1, crosses vertical axis at 0.5; sigmoid = 1/(1+e^-z); if z is very large e goes to 0, results in 1; if z is very small or highly negative then e^infinity is infinity, then i/infinity is close to 0; to find the value of w and b; well technically he called his w transpose...yea k; z = wx+b then sigmoid(z)=yhat; loss fxn is defined to compare how correct yhat is as compared to y..could be (yhat - y)^2/2, but thats not too optimal sometimes especially in gradient descent; in logistic regression the loss fxn is defined as L(yhat, y)=-(ylogyhat + (1-y)log(1-yhat)); from P(y|x) = yhat^y * (1-yhat)^(1-y)..and since log is..god for something then logs added to it to form the L if y is y, yhat should also be really large, so -logyhat is large too; if y is0, yhat should be as small as possible, so -log(1-yhat) should be large; cost fxn applied to entire data. J(w,b) - 1/m of the sum of the loss values from L, using the parameters w and b; loss fxn to one training example, J to the entire model for the parameters of the model; J averages the losses; w and b should make j as smalll as possible; J is a convex fxn
#Gradient descent algorithm-  w and b are randomly initiallized, or selected their values are selected, and gradientdescent starts at that point and takes a step in the steepest direction(as low as possible along that convex fxn) till it gets to the global optimum, J(w,b) higher dimensional, cozidk the third is like the highness of the value, J(w) is just 2D; Repeat w := w - alpha x dJ(w)/dw---unil w converges; alpha is learning rate and how big a step it takes, dJ/dw is the change/update/slope of the convex fxn, if positive, w is decreased, if -ve w is increased, until converges, same for b; dw is gradient for J(w), db for b; Back propagation :forward  for values/predictions of J n maybe L, backwards when finding derivates of J wrt various parameters involved ig. 2 feature vectors, 2 w1, and w2, one value of b; z = w1x1 + w2x2 + b, then z to sigmoid = a, then a compared to y to get L; so w1 and w2 have to be reduced so that L is minimal; dL/da..or just da = -y/a - (1-y)/(1-a); da/dz = a(1-a); dL/dz= a-y; dw1 = x1dz; dw2 = x2dz..using chain rule yea; then update w1 to that w1 - alpha dw1;-this for one sample, that has x1 and x2 features; n=2; for m samples...its also an average of all the dJ/dw1's, dw2's; then apply gradient descent fxn w1:= w1 -alphadw1; kinda requires for loop through all the examples, and another forloop for the features; but vectorization techniques..avoid these for loops
#Vectorization-w transpose coz w is a column and x is a col so making w transpose for...multiplication; instead of for i in range(n-x):z += w(i)*x(i) and z+= b; numpy z = np.dot(w,x) + b; prevoiusly define d fxns take less time, use parallelism blah blah; instead of dw1, dw2, can have dw = np.zeros((n, 1)), then instead of dw1 = dw1m, dw2m, we just have dw/m
import numpy as np
import time
#a = np.array([1,2,3,4])
#with vectors
a = np.random.rand(10000)#i think this might be an array
b = np.random.rand(10000)
tic = time.time()#start
c = np.dot(a,b)# np.exp takes e to each element #np.abs, np.log, np.maximum, v**2 squares yea..instead of for loops
toc = time.time()#end
print("TIme: ", str(1000*(toc-tic)), "c=", c)#in ms, 0.0335
#with for loop
c = 0
tic = time.time()
for i in range(10000):
    c += a[i]*b[i]
toc = time.time()
print("LOOp", str(1000*(toc-tic)), "c=", c)#9ms
#multiple samples plus vectors can be Z = [z1,z2...zm] = wtranspose * X + [b,b,b] which got a shape of (1,m), forming wTx + b, then we find z1, z2, z3, X is all my x1,x2,x3 for m samples n 3 features; Z = np.dot(w.T, X) + b; b is a no. made into a vector. yhat=a can be A = [a1,a2,a3] = sigmoid * Z; DZ = [dz1, dz2...dzm] ; dz = A -Y; db = 1/m * np.sum DZ; dw = 1/m XdZ-transpose db=1/m np.sum(DZ); then w :=w -alphadw; b:= b-alphadb; 
#Broadcasting
A = np.array([[56, 0, 4.4, 68.0], 
              [1.2, 104, 52, 8],
              [1.8, 135, 99, 0.9]])#(3,4)
print(A)
cal = A.sum(axis=0)#vertically..sum along cols, 1 along rows, has shape of 4,
print(cal, cal.shape)
percentage =100* A/(cal.reshape(1,4))#broadcasting...cols kinda have to be the same, or rows theres something that has to be commonn..so broadcasting is the..making it common, so that both matrices are m by n okay[]; not reshaping here works too
print(percentage)
print(A.T)#assert (a.shape == (5,1)) makes sure it has this shape when unsure
#Simple neural net- there's input layer, with the features like 3 features, 3x1, a hidden layer whose values are hidden, and the final layer made of 1 node that makes the output layer; input layer not quite official layer. Hidden layer has w,b, w1 for hidden layer, w2 for output layer. each node in hidden layer computes wtx + b, then passes it through sigmoid fxn to make it either 0 or 1 to give a1 ; 2nd node computes z2 and a2; each node does that and returns an a; all the w's in 4 by 1 matrix; w1T = 4*3..3 ig coz , then w1*x + b all of em to get all the z's; z1(4,1) = w1(4,3)x(3,1) + b(4,1) a(4,1)=sigmoid z1; z2 = w2(1,4)a1 * b2(1,1); a2(1,1) = sigmoidz2(1,1°6);;; 

# for i to m, z1 = w1x+b1; a1 = sigz; z2 = w2a1 + b; a2 = sigz2;;;;;; x = a0; z1 = w1a0 + b; activation fxns (g) like sigmoid(btw 0 and 1); tanh(z) goes from -1, 1 = e^z - e^-z / e^z + e^-z; tanh centres data...makes mean close to 0, which is like good for the next layer; can use tanh and sigmoid; can have tanh for hidden layer and sigmoid for output; relu is differentiable; if output not 0 or 1; relu is default activation fxn; where slope is 0 when value is -ve and 1 when +ve; sigmoid is 0 at level 0 and 1; relu a = max(0,z) leaky relu a = max(0.01z, z)//slope not completely 0 as -ve; linear output fx, then g(z) = z; behaves like a regressor..not too useful in classification, but kinda useful in linear regression; slope of sigmoidz = (1/(1+e^-z))*(1-1/1-e^-z) = g(1-g)..always close to 0 if very plus or very minus; slope of tanh is 1 -tanh^2; large =0, small= 0, z=0, slope=1; relu slope(0 if z<0; 1;1 if z>=0;) leaky relu slope is 0.01 if z<0; 1 if z>=0;;;;;;; 
# parameters w1, b1, w2, b2; layers n0, n1, n2; matrix shapes w1 = n1n0 b1 =n1,1 w2 = n2,n1 b2 = n2,1; cost fxn J(w1,b1,w2,b2) = 1/m * sum L(yhat,y); Gradient descent-repeat {find yhat dw1 = dj/dw1; db, dw2, db2; update: w1 = w1 -lr*dw1)};; dz2 = a2 - y; dw2 = 1/mdz2*a1T; db2 = 1/mnp.sum(dz2,axis=1,keepdims=true that ensures shape is n2,1 not n2); dz1 = w2Tdz2 --n1,m *g1z1--n1,m; dw1 = 1/mdz1*a0T db1 = 1/mnp.sum(dz1,axis=1,keepdims=true)//either keepdims or reshape
""" lr = 0.01
epochs =1000
for epoch in range(epochs):
    z1 = np.dot(x_train, W1) + b1
    a1 = sigmoid(z1)
    z2 = np.dot(a1, W2) + b2
    y_pred = sigmoid(z2)
     
    loss = binary_cross_entropy(y_train, y_pred)
    dL_dy = (y_pred - y_train)
    dW2 = np.dot(a1.T, dL_dy)
    db2 = np.sum(dL_dy, axis = 0, keepdims = True)
    da1 = np.dot(dL_dy, W2.T)
    dz1 = da1*a1*(1-a1)
    dW1 = np.dot(x_train.T, dz1)
    db1 = np.sum(dz1, axis=0, keepdims=True)
    W2 -= lr*dW2
    b2 -= lr*db2
    W1 -= lr*dW1
    b1 -= lr*db1
    if epoch % 100 == 0:
        print(epoch, loss)
         z1 = np.dot(x_test, W1) + b1
a1 = sigmoid(z1)
z2 = np.dot(a1, W2) + b2
y_pred_test = sigmoid(z2)
predictions = (y_pred_test > 0.5).astype(int)
acc = np.mean(predictions ==y_test)
print(acc) """
