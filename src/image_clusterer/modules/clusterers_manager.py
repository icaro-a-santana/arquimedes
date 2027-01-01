import numpy as np
from .clusterers.clusterer import Clusterer
from .clusterers.k_means_clusterer import KMeansClusterer
from .clusterers.gmm_clusterer import GMMClusterer
from .clusterers.dbscan_clusterer import DBSCANClusterer
class ClusterersManager():
    def __init__(self):
        self.curr_clusterer_ = None
        self.clusterers_ = {"kmeans" : None,
                            "gmm" : None,
                            "dbscan" : None }

    def set_clusterer_type(self, clusterer_type : str)->None:
        if clusterer_type == "kmeans":
            if not self.clusterers_["kmeans"]: self.clusterers_["kmeans"] = KMeansClusterer()
            self.curr_clusterer_ = "kmeans"
        if clusterer_type == "gmm":
            if not self.clusterers_["gmm"]: self.clusterers_["gmm"] = GMMClusterer()
            self.curr_clusterer_ = "gmm"
        if clusterer_type == "dbscan":
            if not self.clusterers_["dbscan"]: self.clusterers_["dbscan"] = DBSCANClusterer()
            self.curr_clusterer_ = "dbscan"
        return None
    
    def update_clusterers_parameters(self, clusterer_type : str, params : dict)->None:
        if isinstance(self.clusterers_[clusterer_type], Clusterer):
                        self.clusterers_["kmeans"].set_parameters(params)
        
        if clusterer_type == "kmeans":
            
            else: 
                raise TypeError(f"The {clusterer_type} must be initialized before setting its parameters")
            
        if clusterer_type == "gmm":
            self.clusterers_["gmm"].set_parameters(params)

        if clusterer_type == "dbscan":
            self.clusterers_["dbscan"].set_parameters(params)

        return None
    
    def apply_clustering(self, input_image : np.ndarray)->np.ndarray:
        clustered_image = self.clusterers_[self.curr_clusterer_].apply(input_image)
        return clustered_image
    