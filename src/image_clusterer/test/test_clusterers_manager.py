from ..modules.clusterers_manager import ClusterersManager
import cv2 as cv
import numpy as np

# Sample Image testing
path = cv.samples.findFile("lena.jpg")
image = cv.imread(path)

# Parameters
kmeans_params = {
    "criteria" : (cv.TERM_CRITERIA_EPS + cv.TERM_CRITERIA_MAX_ITER, 10, 1.0),
    "start_centers" : cv.KMEANS_PP_CENTERS,
    "attempts" : 1,
    "num_clusters" : 3 }

gmm_params = {
    "num_clusters" : 3,
    "max_iterations" : 1,
    "random_state" : 1 }

dbscan_params = {
    "distance" : 2.1,
    "min_samples" : 1,
    "num_jobs" : 3 }

# Execution
manager = ClusterersManager()
manager.set_clusterer_type("kmeans")
print(kmeans_params)
manager.update_clusterers_parameters("kmeans", kmeans_params)
kmeans_image = manager.apply_clustering(image)

manager.set_clusterer_type("gmm")
print(gmm_params)
manager.update_clusterers_parameters("gmm", gmm_params)
gmm_image = manager.apply_clustering(image)

manager.set_clusterer_type("dbscan")
print(dbscan_params)
manager.update_clusterers_parameters("dbscan", dbscan_params)
dbscan_image = manager.apply_clustering(image)

# Show the images
cv.imshow("Resultado KMeans", kmeans_image)
cv.waitKey(0)

cv.imshow("Resultado GMM", gmm_image)
cv.waitKey(0)

cv.imshow("Resultado DBSCAN", dbscan_image)
cv.waitKey(0)
cv.destroyAllWindows()