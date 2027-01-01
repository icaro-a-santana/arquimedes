from .clusterer import Clusterer
import numpy as np
import cv2 as cv
from sklearn.cluster import DBSCAN
class DBSCANClusterer(Clusterer):
    def __init__(self):
        self.DBS_ = None
        self.distance_ = None
        self.min_samples_ = None
        self.num_jobs_ = None

    def apply(self, image : np.ndarray)-> np.ndarray:
        image_resized = cv.resize(image,(128,128), interpolation=cv.INTER_AREA)
        reshaped_image = image_resized.reshape(-1,3).astype(np.float32)
        labels = self.DBS_.fit_predict(reshaped_image)
        unique_labels = np.unique(labels)
        result = np.zeros_like(reshaped_image, dtype=np.uint8)

        for label in unique_labels:
            mask = labels == label
            if label == -1:
                result[mask] = [0, 0, 0]
            else:
                mean_color = reshaped_image[mask].mean(axis=0)
                result[mask] = np.uint8(mean_color)

        result = result.reshape(image_resized.shape)
        result = cv.resize(result,(image.shape[1], image.shape[0]), interpolation=cv.INTER_AREA)
        return result

    def set_parameters(self, params : dict)-> None:
        self.distance_ = params["distance"]
        self.min_samples_ = params["min_samples"]
        self.num_jobs_ =  params["num_jobs"]

        self.DBS_ = DBSCAN(eps=self.distance_, 
                           min_samples=self.min_samples_ , 
                           n_jobs=self.num_jobs_)
        return None