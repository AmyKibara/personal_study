list1 = [-34, -19999, -4, 4, -590, 9, -700]
minval = list1[0]
counter = 1
while counter <= (len(list1)-1):
    v = list1[counter]
    if v < minval:
        minval = v
    else:
        pass
    counter += 1
print(minval)

def find_min(list1):
    minval = list1[0]
    counter = 1
    while counter <= (len(list1)-1):
        v = list1[counter]
        if v < minval:
            minval = v
        else:
            pass
        counter += 1
    return minval
list2 = [90, 78, 65, 79, 44, 3, 12]
i = len(list2) - 1
list3 = []
counter = 0
while counter <= i:
    min = find_min(list2)
    list3.append(min)
    list2.remove(min)
    counter += 1
print(list3)

def mira(a,b,*args,c,d):#or just *
    print(a,b,c,d)#c and d must be keyword args
    for i in args:
        print(a+b+c+d+i)
#mira(1,2,3,4) dont work
mira(1,2,c=3,d=4)
mira(20,300,40,60,c=80,d=90)
print("*"*30)


import numpy as np
a = np.array([1,2,3,4,5])#list of same data type
b = np.array((1,6,3,5,8), dtype="f")#np array made from list or tuple
print(type(a), a.dtype)
print(b, b.dtype)#float32
c = np.array([
    [1,2,3],
    [4,5,6]
])
print(c.shape, c.ndim)#(2,3), 2; 
d = np.array([[[[1,2,3],[4,5,6]],[[6,7,8],[3,6,9]]]])
print(d.shape, d.ndim)#(1,2,2,3), 4; n dim for how much its subdivided
print(d[0][1][1][2])
e = np.array([[0,1,2],[3,4,5],[6,7,8]])#no. of elements within each dimension should remain consistnet
print(e.shape, e.ndim)#2 dimensional 3x3 array
print(type(d.shape))#tuple
f = np.array([1,2])
g = np.array(1)
print(f.shape, f.ndim)#2, 1
print(g.shape, g.ndim)#(), 0
print(e.size)#9
print(d.size)#12--no. of elements
print(e.nbytes)#9*8
print(d.nbytes)#12*8
h = np.zeros(dtype="i", shape=(2,3))
i = np.ones(dtype="i", shape=(5,))
print(h)
print(i)
j = np.reshape(np.arange(10), (-1,1))#array ranging from 0 to 9, reshapes it to (10, 1)
print(j)
k = np.arange(0,101,10)#0,10,last element 100
print(k)
print(list(range(0,5)))
l = np.random.permutation(np.arange(10))#order of l scattered; shuffles
m = np.random.randint(0,10)#random int btwn 0 and 1, just 0 here
print(m)
n = np.random.randint(0,high=10,size=5)
print(n)
o = np.random.rand(10)#10 random positive floats in a list
print(o, o.shape)
p = np.random.randn(10)#both positive n negative vals
print(p)
q = np.random.rand(2,3,4)#array of random no. of shape(2,3,4)
print(q)
r = k[3:9].copy()
r[0] = -1290#changing sliced one also changes the original one, unless u copy
print(k[:10])
s = np.array([1,2,3,4,5,6,7,8,9,10])
var1 = (s==5)*np.arange(s.size)
print(var1)
var2 = np.argwhere(s==5)[0][0] #argwhere returns 2d array with only 1 element, otherwise the list is empty
print(var2)
t = np.round(10*np.random.rand(4,5))#returns floats rounded off with a shape of (4,5)
print(t, t[1,2], t[1,:])#the entire row
print(t[:,1])#in all the rows gets the index 1
print(t[1:3, 2:4])#submatrix
print(t.T)
import numpy.linalg as la#has linear algebra inv, eigenvals, det
u = np.round(10*np.random.rand(4,4))
la.inv(u)
print(u)
u.sort(axis=0)#sorts the cols individually
print(u)
u.sort(axis=1)#sorts rows individually, more 2d sorting for 2 axes
print(u)
v = np.arange(10,20)
print(v[[1,3,5]])#multiple indexing, makes a deepcopy of these indexes, unlike slicing which is just a view with same memory space
print(v[(v>15) & (v<19)])#emelemnts greater than 15, less than 19; & | for arrays, and,or,not for single objects
print(v[[True, False, True, True, False, True, True, False, True, True]])#has to have the exact no. as the list itemsa
x = v+5#adds 5 to each value..broadcasting; matrix rules like rows n cols apply when adding two arrays
print(v*2)
y = np.hstack((x, v))#stacks horizontally returns another array
print(y)
z = np.vstack((x,v))
print(z.shape)#2,10 
y.sort()#in ascending or alphabetic order, or np.sort(z) 
print(y)
print("*"*30)


import pandas as pd
A = pd.Series([1,2,8,9,9], index=["p","o","i","u","y"])#series for 1d arrays default indexing is 0123...yea, using explicit indices when slicing the final index included
print(A, A.values, A.index)#really like a dict
print(A["i":"y"])
B_dict = {"a":5, "c":9, "i":88}#Nan for i
C_dict = {"a":10, "b":16, "c":18, "i":-1}
B = pd.Series(B_dict)
C = pd.Series(C_dict)
print(B[0:2])#slicing with implicit indices
D = pd.DataFrame((B,C))
print(D.T)#2,5; transposing flips to vertical
G = np.array(D)
print(G)
A = (1,2,3,4)
B = [5,6,7,8]
E = pd.DataFrame({"Names":B, "Tests":A})#have to kinda be of the same datatype, cant have lists with dicts
print(E, E.columns)#columns are names and tests
E["Results"] = E["Names"] + 1#adds a col
print(E)
del E["Tests"] #removes a column or 2
F = E[E['Results']>7]
print(F)
print(D)
D.T.dropna()#drops an entire row/indexlist; transposing kinda leaves in data
print(D.fillna(12))
H = D.T.dropna()
I = D.dropna()
print(H)
print(I)
J = pd.Series(["a", "b", "c"], index=[1,3,5])
print(J[1])#a-explicit over implicit for calling index, 0 doesnt worrk
print(J.iloc[0])#implicit indexing with iloc
print(J[1:3])#implicit for slicing
print(J.loc[1:3])#explicit loc for slicing
print(F.loc[3,:])
print(F.iloc[::-1,:])
df = pd.read_csv("C:/-VEES/thorn/mls/mlls/ml3/diabetes.csv")
print(df.columns)
df.drop(['DiabetesPedigreeFunction', 'SkinThickness', 'Pregnancies'], axis=1, inplace=True)#instead of del; axis 1 for cols, inplace True instead of assigning it to a new variable df = df.drop
print(df.columns)
from sklearn.impute import SimpleImputer
print(df.head(10))
df.rename(columns={'Glucose':'sugar', 'BloodPressure':'BP'}, inplace=True)
print(df.columns)#pd.to_datetime(df["date"])#YMD 
print(df.describe)#df info apparently more detailed including ow much nulls there r; ig...missing values can be imputed
print(df.info)
imputer = SimpleImputer(strategy="constant")
df2 = pd.DataFrame(imputer.fit_transform(df), columns = df.columns)#or dropna or fillna
print(df2.info)
df3 = df.groupby("BMI")[["BMI", "Age", "Outcome"]]#.sum() exists, groups by BMI and shows the BMI, Age and outcome only
print(df3.head())
df4 = np.array(df["BMI"])
df4.sort()
df4 = pd.DataFrame(df4)
print(df4)
df["BMI"] = df4
df5 = df.groupby(["BMI"])[["BMI", "Age", "Outcome"]]
print(df5.head)

