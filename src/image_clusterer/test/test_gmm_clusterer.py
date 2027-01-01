from ..modules.clusterers.gmm_clusterer import GMMClusterer
import cv2 as cv
import numpy as np

# Sample Image testing
path = cv.samples.findFile("lena.jpg")
image = cv.imread(path)

# Parameters
max_iterations = 1
attempts = 1
num_clusters = 3
params = {
    "num_clusters" : num_clusters,
    "max_iterations" : max_iterations,
    "random_state" : attempts }

# Execution
clusterer = GMMClusterer()
clusterer.set_parameters(params)
print(params)
result = clusterer.apply(image)

# Show the image
cv.imshow("Resultado GMM", result)
cv.waitKey(0)
cv.destroyAllWindows()