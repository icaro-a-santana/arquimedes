from abc import ABC, abstractmethod
import numpy as np 

class Clusterer(ABC):
    def __init__(self)-> None:
        pass

    @abstractmethod
    def apply(self, image : np.ndarray)-> np.ndarray:
        pass

    @abstractmethod
    def set_parameters(self, params : dict)-> None:
        pass