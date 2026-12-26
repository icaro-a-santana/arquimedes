#include <memory>
#include <rclcpp/rclcpp.hpp>

//Acquisiton
#include <cv_bridge/cv_bridge.h>
#include <std_msgs/msg/string.hpp>

// Processing
#include <opencv2/opencv.hpp>

class ImageDriver
{
    public:
        ImageDriver() {};

    private:
        friend class ImageGetterNode;

        // Image components
        cv::VideoCapture cap_;
        cv::Mat frame_;
        const cv::Size image_size_{640, 480};
        cv::Mat acquire_image();
        bool connect_to_camera();        
};