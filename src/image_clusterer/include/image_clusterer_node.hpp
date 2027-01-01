#include <rclcpp/rclcpp.hpp>

#include <sensor_msgs/msg/image.hpp>
#include <opencv2/opencv.hpp>

class ImageClustererNode : public rclcpp::Node
{
    public:
        void run();
        ImageClustererNode() :
            Node("image_getter_node"), 
            count_(0)
        {
            image_sub_ = this->create_subscription<sensor_msgs::msg::Image>("/input/image/raw", 10, std::bind(&ImageClustererNode::input_image_callback, this, std::placeholders::_1));
            image_pub_ = this->create_publisher<sensor_msgs::msg::Image>("/input/image/clustered", 10);
        };

    private:
        // Publisher and Subscriber timer components 
        rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr image_pub_;
        rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr image_sub_;
        size_t count_;

        // Image components
        cv::VideoCapture cap_;
        cv::Mat frame_;
        std_msgs::msg::Header header_;
        sensor_msgs::msg::Image::SharedPtr message_;
        
        void input_image_callback(const sensor_msgs::msg::Image::ConstSharedPtr & message);
        sensor_msgs::msg::Image::SharedPtr build_message();
};