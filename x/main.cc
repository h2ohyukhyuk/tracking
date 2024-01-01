#include <iostream>
#include <opencv2/opencv.hpp>
#include <Eigen/Dense>
#include "absl/strings/str_join.h"

int main(int argc, char* argv[]){
    Eigen::MatrixXd m(2,2);
    m(0,0) = 3;
    m(1,0) = 2.5;
    m(0,1) = -1;
    m(1,1) = m(1,0) + m(0,1);
    std::cout << m << std::endl;

    std::vector<std::string> v = {"foo","bar","baz"};
    std::string s = absl::StrJoin(v, "-");
    std::cout << "Joined string: " << s << "\n";

    std::string strImgPath = "C:/projects/tracking/dog.jpg";
    cv::Mat img = cv::imread(strImgPath);
    cv::imshow("", img);
    cv::waitKey();
    return 0;
}