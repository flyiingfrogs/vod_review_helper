#include <iostream>
#include <opencv2/opencv.hpp>

int main() {
    std::cout<<"HELLO";
    cv::Mat img = cv::Mat::zeros(480, 640, CV_8UC3);
    cv::imshow("Test", img);
    cv::waitKey(0);
    return 0;
}
