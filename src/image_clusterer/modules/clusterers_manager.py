import numpy as np
from clusterers import Clusterer

class ClusterersManager():
    def __init__(self):
        self.curr_cluster_type_ = None
        self.clusterers_ = list[Clusterer]

    def set_cluster_type(cluster_type : str)->bool:
        return None
    
    def parse_clustering_config()->dict:
        return params
    
    def apply_clustering(input_image : np.ndarray)->np.ndarray:
        return clustered_image
    