#include <memory>
#include <rclcpp/rclcpp.hpp>

#include <image_getter/image_driver.hpp>
#include <image_getter/image_compressor.hpp>

#include <sensor_msgs/msg/image.hpp>
#include <sensor_msgs/msg/compressed_image.hpp>
#include <std_msgs/msg/string.hpp>

#include <opencv2/opencv.hpp>

class ImageGetterNode : public rclcpp::Node
{
    public:
        void run();
        ImageGetterNode() :
            Node("image_getter_node"), 
            count_(0)
        {
            raw_image_pub_ = this->create_publisher<sensor_msgs::msg::Image>("/input/image/raw", 10);
            compressed_image_pub_ = this->create_publisher<sensor_msgs::msg::CompressedImage>("/input/image/compressed", 10);
        };

    private:
        // Publisher timer components 
        rclcpp::TimerBase::SharedPtr timer_;
        rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr raw_image_pub_;
        rclcpp::Publisher<sensor_msgs::msg::CompressedImage>::SharedPtr compressed_image_pub_;
        size_t count_;

        // Image components
        cv::VideoCapture cap_;
        cv::Mat frame_;
        std_msgs::msg::Header header_;
        sensor_msgs::msg::Image::SharedPtr message_;
        ImageDriver driver_;
        ImageCompressor compressor_;
        std::string compression_type_;
        
        void timer_callback();
        sensor_msgs::msg::Image::SharedPtr build_message();
        sensor_msgs::msg::Image::SharedPtr build_raw_image_message(cv::Mat image);
        sensor_msgs::msg::CompressedImage::SharedPtr build_compressed_image_message(cv::Mat image);
};