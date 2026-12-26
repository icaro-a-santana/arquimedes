#include <image_processor/image_processor_node.hpp>

using namespace std::chrono_literals;

ImageProcessorNode::ImageProcessorNode() :
            Node("image_processor_node"), 
            count_(0)
        {   
            raw_image_sub_ = this->create_subscription<sensor_msgs::msg::Image>("/input/image/raw", 10, std::bind(&ImageProcessorNode::input_image_callback, this, std::placeholders::_1));
            processed_image_pub_ = this->create_publisher<sensor_msgs::msg::Image>("/image/processed", 10);
        };

void ImageProcessorNode::input_image_callback(const sensor_msgs::msg::Image::ConstSharedPtr & message)
{
    cv_bridge::CvImageConstPtr cv_image;
    cv_image = cv_bridge::toCvShare(message, sensor_msgs::image_encodings::BGR8);
    cv::Mat processed = this->process_frame(cv_image->image);

    auto output =cv_bridge::CvImage(message->header, sensor_msgs::image_encodings::MONO8, processed).toImageMsg();

    processed_image_pub_->publish(*output);
}

cv::Mat ImageProcessorNode::process_frame(const cv::Mat & frame) const
{
    cv::Mat gray;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    return gray;
}

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<ImageProcessorNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}

