#unsupervised_learning-without labels to predict
#k-means clustering-tries to compute k clusters from data; plots x1 against x0, with k=2..so 2 main clusters; k is predefined by user; computer chooses three random points to be the centroids of the three clusters, then the distance between all the points and each of the centroid is calculated, and points are then assigned to the closest centroid; then new centroids are made(maximization) within the grouped 'clusters' then reassigned to the points (expectation), then again n again until the exact same clusters r found-stability/convergence- expectation-maximization
#principal component analysis-used for dimensionality reduction where many dimensions/features r reduced to one feature/dimesion that gives all the info; of axis drawn of two features x0 and x1, PCA line drawn diagonally or horzontally...a line more or less and the points transformed to be along tha line now 1D instead of 2D, and the new points form the new data set; largest variance means more spread out points..which is what we actually want; also decreases residuals(btwn a point and its transformation); new data set can be plotted with y, or multiple pca's can make more pca's when plotted against each other; like sphere to circle in 2d space

import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
import seaborn as sns
from sklearn.cluster import KMeans

cols = ["area", "perimeter", "compactness", "length", "width", "asymmetry", "groove", "class"]
df = pd.read_csv("C:/-VEES/thorn/mls/ml/seeds_dataset.txt", names=cols, sep="\s+")#separator sep so that not all numbers fall under first col with \s for spaces 
print(df.head())
print(df['class'].unique())#1,2,3..so clusters according to these three 
""" for i in range(len(cols)-1):#emits class..gonna guess those
    for j in range(i+1, len(cols)-1):#for the next class
        x_label=cols[i]
        y_label=cols[j]
        sns.scatterplot(x=x_label, y=y_label, data=df, hue='class')#visualizes what class theyre in
        plt.show() """

x="compactness"
y="asymmetry"
X = df[[x,y]].values
kmeans = KMeans(n_clusters = 3).fit(X)#3 clusters of the class
myclusters = kmeans.labels_#makes the clusters ig, can be compared with df['class'].values; labels of clusters dont really matter...the order does yea
cluster_df = pd.DataFrame(np.hstack((X, myclusters.reshape(-1,1))), columns =[x,y,"class"])
#k-means classes
sns.scatterplot(x=x, y=y, hue="class", data = cluster_df)#uses perimeter and assymetry points and finds out where the three classes would lie
#plt.show()

#orignial classes
sns.scatterplot(x=x, y=y, hue="class", data = df)#shows where actual classes are
#plt.show()

#higher dimensions
z = df[cols[:-1]].values
k_means_all = KMeans(n_clusters = 3).fit(z)
clusters = k_means_all.labels_
cluster_frame = pd.DataFrame(np.hstack((z, clusters.reshape(-1,1))), columns =df.columns)
sns.scatterplot(x=x, y=y, hue="class", data=cluster_frame)
#plt.show()
#pca
from sklearn.decomposition import PCA
pca = PCA(n_components=2)#top 2 PCA's
new_x = pca.fit_transform(z)
print(z.shape)#210 rows, 7 cols
print(new_x.shape)#210 rows,  2 cols--same as n_components of the pca
plt.scatter(new_x[:,0], new_x[:,1])
#plt.show()#actually shows somehing neat in ipynb
pca_kmeans_df = pd.DataFrame(np.hstack((new_x, clusters.reshape(-1,1))), columns =["pca1", "pca2", "class"])
pca_true_df = pd.DataFrame(np.hstack((new_x, df["class"].values.reshape(-1,1))), columns =["pca1", "pca2", "class"])
sns.scatterplot(x="pca1", y="pca2", hue="class", data=pca_kmeans_df)
plt.show()
sns.scatterplot(x="pca1", y="pca2", hue="class", data=pca_true_df)
plt.show()
#so pca just reduces n kmeans clusters them



