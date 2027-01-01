from ..modules.clusterers.dbscan_clusterer import DBSCANClusterer
import cv2 as cv
import numpy as np

# Sample Image testing
path = cv.samples.findFile("lena.jpg")
image = cv.imread(path)

# Parameters
distance= 2.1
min_samples = 1
num_jobs = 3
params = {
    "distance" : distance,
    "min_samples" : min_samples,
    "num_jobs" : num_jobs }

# Execution
clusterer = DBSCANClusterer()
clusterer.set_parameters(params)
print(params)
result = clusterer.apply(image)

# Show the image
cv.imshow("Resultado DBSCAN", result)
cv.waitKey(0)
cv.destroyAllWindows()