#include <memory>
#include <functional>

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>
#include <opencv2/imgproc.hpp>

class ImageProcessorNode : public rclcpp::Node
{
    public:
        ImageProcessorNode();
        void run();

    private:
        // Publisher timer components 
        rclcpp::TimerBase::SharedPtr timer_;
        rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr processed_image_pub_;
        rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr raw_image_sub_;
        size_t count_;

        // Image components
        cv::VideoCapture cap_;
        cv::Mat frame_;
        std_msgs::msg::Header header_;
        sensor_msgs::msg::Image::SharedPtr message_;

        void input_image_callback(const sensor_msgs::msg::Image::ConstSharedPtr & message);
        cv::Mat process_frame(const cv::Mat & frame) const;
};