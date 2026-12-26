#include <image_getter/image_driver.hpp>

cv::Mat ImageDriver::acquire_image()
{
    cap_ >> frame_;
    if (frame_.empty())
    {
        return cv::Mat();
    }

    if (frame_.size() != image_size_) 
    {
        cv::resize(frame_, frame_, image_size_, 0, 0, cv::INTER_LINEAR);
    }
    return frame_;
};

bool ImageDriver::connect_to_camera()
{
    cap_.open(0, cv::CAP_V4L2);
    if (!cap_.isOpened())
    {
        rclcpp::shutdown();
        return false;
    }
    return true;
}