#include <image_getter/image_getter_node.hpp>

using namespace std::chrono_literals;

void ImageGetterNode::run()
{
    if (driver_.connect_to_camera() == false) 
    {
        RCLCPP_ERROR(this->get_logger(),"Failure when openning the camera");
        return;
    }

    this->compression_type_ = this->declare_parameter("compression_type", "DCT");

    timer_ = this->create_wall_timer( 33ms, std::bind(&ImageGetterNode::timer_callback, this));

    RCLCPP_INFO(this->get_logger(), "%s Node initialized succesfully", this->get_name());
};

void ImageGetterNode::timer_callback()
{   
    frame_ = this->driver_.acquire_image();
    if (frame_.empty())
    {
        RCLCPP_WARN(this->get_logger(), "Empty frame captured");
        return;
    }

    auto raw_image_message_ = this->build_raw_image_message(frame_);
    auto compressed_image_message_ = this->build_compressed_image_message(frame_);

    if (raw_image_message_ != nullptr)
    {
        raw_image_pub_->publish(*raw_image_message_);
    }

    if (compressed_image_message_ != nullptr)
    {
        compressed_image_pub_->publish(*compressed_image_message_);
    }
};

sensor_msgs::msg::Image::SharedPtr ImageGetterNode::build_raw_image_message(const cv::Mat image)
{
    // header building
    header_.stamp = this->get_clock()->now();
    header_.frame_id = "camera_optical_frame";

    // message building
    auto message = cv_bridge::CvImage(header_, "bgr8", image).toImageMsg();
    return message;
};

sensor_msgs::msg::CompressedImage::SharedPtr ImageGetterNode::build_compressed_image_message(const cv::Mat image)
{
    // encodes compressed image
    this->compressor_ = ImageCompressor();
    this->compressor_.set_compression_type(this->compression_type_);
    auto comp_image = compressor_.compress_image(image);

    // message building
    auto message = std::make_shared<sensor_msgs::msg::CompressedImage>();

    message->data = comp_image;
    message->header.stamp = this->get_clock()->now();
    message->format =  "jpeg";
    message->header.frame_id = "camera_optical_frame";

    return message;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<ImageGetterNode>();
    node->run();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}

