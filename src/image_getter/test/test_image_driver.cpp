#include <image_getter/image_driver.hpp>

int main()
{
    ImageDriver driver = ImageDriver();
    driver.connect_to_camera();
    cv::Mat acquired_image = driver.acquire_image();
    cv::imshow("output_image", acquired_image);
    cv::waitKey(0);
}