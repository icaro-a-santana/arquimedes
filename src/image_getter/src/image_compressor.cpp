#include <image_getter/image_compressor.hpp>

void ImageCompressor::set_compression_type(std::string input_comp_type)
{
    compression_type_ = input_comp_type;
    parse_compression_config();
};

bool ImageCompressor::parse_compression_config()
{
    comp_flags.clear();
    if (compression_type_ == "DCT")
    {
        comp_flags.push_back(cv::IMWRITE_JPEG_QUALITY);
        comp_flags.push_back(2);
        compression_extension_= ".jpeg";
    }
    else if (compression_type_ == "RLE")
    {   
        comp_flags.push_back(cv::IMWRITE_PNG_COMPRESSION);
        comp_flags.push_back(1);
        comp_flags.push_back(cv::IMWRITE_PNG_STRATEGY);
        comp_flags.push_back(cv::IMWRITE_PNG_STRATEGY_RLE);
        compression_extension_= ".png";
    }
    else if (compression_type_ == "Huffman")
    {
        comp_flags.push_back(cv::IMWRITE_PNG_COMPRESSION);
        comp_flags.push_back(1);
        comp_flags.push_back(cv::IMWRITE_PNG_STRATEGY);
        comp_flags.push_back(cv::IMWRITE_PNG_STRATEGY_HUFFMAN_ONLY);
        compression_extension_= ".png";
    }

    else {
        comp_flags.push_back(cv::IMWRITE_PNG_COMPRESSION);
        comp_flags.push_back(1);
        comp_flags.push_back(cv::IMWRITE_PNG_STRATEGY);
        comp_flags.push_back(cv::IMWRITE_PNG_STRATEGY_RLE);
        compression_extension_= ".png";
    
        encode_config_ = comp_flags;
        return false;
    };

    encode_config_ = comp_flags;
    return true;
};

std::vector<unsigned char> ImageCompressor::compress_image(const cv::Mat &image)
{
    cv::imencode(compression_extension_, image, comp_image_, encode_config_);
    return comp_image_;
};