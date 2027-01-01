from .clusterer import Clusterer
import numpy as np
import cv2 as cv

class KMeansClusterer(Clusterer):
    def __init__(self):
        self.criteria_ = None
        self.start_centers_ = None
        self.num_clusters_ = None
        self.attempts_ = None

    def apply(self, image : np.ndarray)-> np.ndarray:
        parsed_image = image.reshape((-1,3))
        parsed_image = np.float32(parsed_image)
        _, label, center = cv.kmeans(parsed_image, self.num_clusters_, None, self.criteria_, self.attempts_, self.start_centers_ )
        center = np.uint8(center)
        prev_result = center[label.flatten()]
        result = prev_result.reshape(image.shape)
        return result

    def set_parameters(self, params : dict)-> None:
        self.criteria_ = params["criteria"]
        self.start_centers_ = params["start_centers"]
        self.num_clusters_ = params["num_clusters"]
        self.attempts_ = params["attempts"]
        return None