#include <detector/detector_node.hpp>

using namespace std::chrono_literals;

DetectorNode::DetectorNode() :
            Node("detector_node"), 
            count_(0)
        {   
            raw_image_sub_ = this->create_subscription<sensor_msgs::msg::Image>("/image/processed", 10, std::bind(&DetectorNode::input_image_callback, this, std::placeholders::_1));
            processed_image_pub_ = this->create_publisher<sensor_msgs::msg::Image>("/image/infered", 10);
        };

void DetectorNode::input_image_callback(const sensor_msgs::msg::Image::ConstSharedPtr & message)
{   
    cv_bridge::CvImageConstPtr cv_image;
    cv_image = cv_bridge::toCvShare(message, sensor_msgs::image_encodings::BGR8);
    cv::Mat processed = this->process_frame(cv_image->image);

    auto output =cv_bridge::CvImage(message->header, sensor_msgs::image_encodings::MONO8, processed).toImageMsg();

    processed_image_pub_->publish(*output);
}

cv::Mat DetectorNode::process_frame(const cv::Mat & frame) const
{
    // New implementation
    cv::Mat blob = cv::dnn::blobFromImage(frame, 1.0 / 255.0, cv::Size(640, 640), cv::Scalar(), true, true);



    // Previous implementation
    cv::Mat gray;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2HSV);
    return gray;
}

std::vector<Ort::Value> DetectorNode::infer(cv::Mat image_preprocessed)
{   
    const std::array<int64_t, 4> shape{1, 3, 640, 640};
    auto mem = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
    
    Ort::Value input = Ort::Value::CreateTensor<float>(mem, image_preprocessed.ptr<float>(), image_preprocessed.total(), shape.data(), shape.size());
    const char * in_names[] = {"images"};
    const char * out_names[] = {"output0"};

    std::vector<Ort::Value> output_data = session_->Run(Ort::RunOptions{nullptr}, in_names, &input, 1, out_names, 1);
    return output_data
}

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<DetectorNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}

