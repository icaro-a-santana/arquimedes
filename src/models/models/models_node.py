import rclpy
from rclpy.node import Node

from sensor_msgs.msg import Image
from ultralytics import YOLO as yolo
from cv_bridge import CvBridge

class ModelsNode(Node):

    def __init__(self):
        super().__init__('models_node')
        # Messages
        self.infered_image_ = None
        self.processed_image_ = None
        self.output_image_ = None

        # Default Model
        self.default_model = yolo('/home/icaro/Desktop/ros2project/yolo26n-pose_openvino_model', task='pose')
        self.model = self.default_model

        # Cv Bridge
        self.bridge = CvBridge()

        # Publishers and subscribers
        self.proc_image_pub_ = self.create_publisher(Image, '/image/infered', 10)
        self.proc_image_sub_ = self.create_subscription(Image, 
                                '/input/image/raw', self.proc_image_sub_callback, 1)

        # Loop
        timer_period = 0.033
        self.timer = self.create_timer(timer_period, self.run)
        

    def proc_image_sub_callback(self, msg):
        self.processed_image_ = self.bridge.imgmsg_to_cv2(msg, 'bgr8')

    def infer_model(self):
        self.infered_image_ = self.model(self.processed_image_, verbose=False, device='cpu')[0]
        self.infered_image_ = self.infered_image_.plot()

    def publish_image(self, image: Image):
        self.proc_image_pub_.publish(image)

    def run(self):
        if self.processed_image_ is not None:
            self.infer_model()
            self.output_image_= self.bridge.cv2_to_imgmsg(self.infered_image_, 'bgr8')
            self.publish_image(self.output_image_)        

def main(args=None):
    rclpy.init(args=args)

    models_node = ModelsNode()

    rclpy.spin(models_node)
    models_node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()