from ..modules.clusterers.k_means_clusterer import KMeansClusterer
import cv2 as cv
import numpy as np

# Sample Image testing
path = cv.samples.findFile("lena.jpg")
image = cv.imread(path)

# Parameters
criteria = (cv.TERM_CRITERIA_EPS + cv.TERM_CRITERIA_MAX_ITER, 10, 1.0)
start_center = cv.KMEANS_PP_CENTERS
attempts = 1
num_clusters = 3
params = {
    "criteria" : criteria,
    "start_centers" : start_center,
    "attempts" : attempts,
    "num_clusters" : num_clusters }

# Execution
clusterer = KMeansClusterer()
clusterer.set_parameters(params)
print(params)
result = clusterer.apply(image)

# Show the image
cv.imshow("Resultado KMeans", result)
cv.waitKey(0)
cv.destroyAllWindows()