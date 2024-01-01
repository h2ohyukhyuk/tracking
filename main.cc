#include <iostream>
#include "absl/strings/str_join.h"
#include <opencv2/opencv.hpp>

int main(int argc, char* argv[]){

    std::vector<std::string> v = {"foo","bar","baz"};
    std::string s = absl::StrJoin(v, "-");
    std::cout << "Joined string: " << s << "\n";

    std::string strImgPath = "C:/projects/tracking/dog.jpg";
    cv::Mat img = cv::imread(strImgPath);
    cv::imshow("", img);
    cv::waitKey();

}