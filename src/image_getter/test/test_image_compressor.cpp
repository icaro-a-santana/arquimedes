#include <image_getter/image_compressor.hpp>

int main(){
    cv::Mat image = cv::Mat::zeros(200, 200, CV_8UC1);
    cv::Rect white_square(50, 50, 100, 100);
    cv::rectangle(image, white_square, cv::Scalar(255), cv::FILLED);
    cv::imshow("test_image", image);
    cv::waitKey(0);

    ImageCompressor compressor = ImageCompressor();
    compressor.set_compression_type("Huffman");
    compressor.parse_compression_config();
    auto compressed_image = compressor.compress_image(image);
    cv::Mat decoded_image = cv::imdecode(compressed_image,cv::IMREAD_UNCHANGED);
    cv::imshow("output_image", decoded_image);
    cv::waitKey(0);
};