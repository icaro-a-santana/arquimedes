#include <memory>

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <std_msgs/msg/string.hpp>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>

class ImageGetterNode : public rclcpp::Node
{
    public:
        void run();
        ImageGetterNode() :
            Node("image_getter_node"), 
            count_(0)
        {
            publisher_ = this->create_publisher<sensor_msgs::msg::Image>("/input/image", 10);
        };

    private:
        // Publisher timer components 
        rclcpp::TimerBase::SharedPtr timer_;
        rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher_;
        size_t count_;

        // Image components
        cv::VideoCapture cap_;
        cv::Mat frame_;
        std_msgs::msg::Header header_;
        sensor_msgs::msg::Image::SharedPtr message_;
        const cv::Size image_size_{640, 480};
        
        void timer_callback();
        sensor_msgs::msg::Image::SharedPtr build_message();
        bool connect_to_camera();
};