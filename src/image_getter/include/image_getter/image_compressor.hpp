#include <memory>
#include <rclcpp/rclcpp.hpp>

//Acquisiton
#include <cv_bridge/cv_bridge.h>

// Messages
#include <sensor_msgs/msg/image.hpp>
#include <sensor_msgs/msg/compressed_image.hpp>

#include <std_msgs/msg/string.hpp>

// Processing
#include <opencv2/opencv.hpp>

class ImageCompressor
{
    public:
        ImageCompressor() {};

    private:
        friend class ImageGetterNode;

        // Compression parameters
        std::string compression_type_;
        std::string compression_extension_;
        double compression_quality_;
        std::vector<int> comp_flags;
        std::vector<int> encode_config_;
        std::vector<unsigned char> comp_image_;

        void set_compression_type(std::string input_comp_type);
        bool parse_compression_config();
        std::vector<unsigned char> compress_image(const cv::Mat &image);
};