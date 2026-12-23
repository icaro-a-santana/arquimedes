#include <image_getter/image_getter_node.hpp>

using namespace std::chrono_literals;

void ImageGetterNode::run()
{
    if (this->connect_to_camera() == false) 
    {
        return;
    } 
    timer_ = this->create_wall_timer( 33ms, std::bind(&ImageGetterNode::timer_callback, this));

    RCLCPP_INFO(this->get_logger(), "%s Node initialized succesfully", this->get_name());
};

void ImageGetterNode::timer_callback()
{
    auto message_ = this->build_message();
    if (message_ != nullptr)
    {
        publisher_->publish(*message_);
    }
};

//builds image messages and its components
sensor_msgs::msg::Image::SharedPtr ImageGetterNode::build_message()
{
    // frame building
    cap_ >> frame_;
    if (frame_.empty())
    {
        RCLCPP_WARN(this->get_logger(), "Empty frame captured");
        return nullptr;
    }

    if (frame_.size() != image_size_) 
    {
        cv::resize(frame_, frame_, image_size_, 0, 0, cv::INTER_LINEAR);
    }

    // header building
    header_.stamp = this->get_clock()->now();
    header_.frame_id = "camera_optical_frame";

    // message building
    message_ = cv_bridge::CvImage(header_, "bgr8", frame_).toImageMsg();
    return message_;
};

//brief connects with the device camera through cv_bridge
bool ImageGetterNode::connect_to_camera()
{
    cap_.open(0, cv::CAP_V4L2);
    if (!cap_.isOpened())
    {
        RCLCPP_ERROR(this->get_logger(),"Failure when openning the camera");
        rclcpp::shutdown();
        return false;
    }
    return true;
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

