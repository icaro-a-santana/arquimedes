from .clusterer import Clusterer
import numpy as np
from sklearn.mixture import GaussianMixture
class GMMClusterer(Clusterer):
    def __init__(self):
        self.GM_ = None
        self.num_clusters_ = None
        self.max_iterations_ = None
        self.random_state_ = None

    def apply(self, image : np.ndarray)-> np.ndarray:
        reshaped_image = image.reshape(-1, 3)
        labels = self.GM_.fit_predict(reshaped_image)
        centers = np.uint8(self.GM_.means_)
        result = centers[labels].reshape(image.shape)
        return result

    def set_parameters(self, params : dict)-> None:
        self.num_clusters_ = params["num_clusters"]
        self.max_iterations_ = params["max_iterations"]
        self.random_state_ = params["random_state"]

        self.GM_ = GaussianMixture(
            n_components = self.num_clusters_,
            covariance_type = "full",
            max_iter = self.max_iterations_,
            random_state = self.random_state_,
        )
        return None