#include "tracking/tracker.h"
#include <opencv2/opencv.hpp>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>

void require(bool ok,const char* message) { if(!ok) throw std::runtime_error(message); }
int main() {
  try {
    cv::setNumThreads(1);
    cv::RNG rng(1234);
    cv::Mat patch(80,100,CV_8UC3); rng.fill(patch,cv::RNG::UNIFORM,0,255);
    cv::GaussianBlur(patch,patch,{3,3},0.5);
    auto frame=[&](int i,cv::Size size) {
      cv::Mat image(size,CV_8UC3,cv::Scalar(30,30,30));
      patch.copyTo(image(cv::Rect(50+2*i,60+i,100,80)));return image;
    };
    std::unique_ptr<TrackingHandle,decltype(&tracking_destroy)> t(tracking_create(),tracking_destroy);
    require(bool(t),"create failed");
    require(tracking_initialize(nullptr,nullptr,0,0,0,{})==-1,"null handle");
    for(auto size : {cv::Size(480,320),cv::Size(320,480)}) {
      TrackingRect roi{50,60,100,80}; auto first=frame(0,size);
      require(tracking_initialize(t.get(),first.data,size.width,size.height,first.step,{-1,0,20,20})==-1,"invalid ROI");
      require(tracking_initialize(t.get(),first.data,size.width,size.height,first.step,roi)==1,tracking_error(t.get()));
      require(tracking_update(t.get(),first.data,size.width-1,size.height,first.step,33.3,&roi)==-1,"size mismatch");
      for(int i=1;i<=50;++i) {
        auto image=frame(i,size);
        require(tracking_update(t.get(),image.data,size.width,size.height,image.step,1000.0/30,&roi)==1,tracking_error(t.get()));
        if(std::abs(roi.x-(50+2*i))>8||std::abs(roi.y-(60+i))>8||std::abs(roi.width-100)>12||std::abs(roi.height-80)>12)
          throw std::runtime_error("Translated ROI drift at frame "+std::to_string(i)+": "+std::to_string(roi.x)+","+std::to_string(roi.y));
      }
      cv::Mat blank(size,CV_8UC3,cv::Scalar(0,0,0));
      require(tracking_update(t.get(),blank.data,size.width,size.height,blank.step,33.3,&roi)==0,"occlusion must report loss");
      require(tracking_initialize(t.get(),blank.data,size.width,size.height,blank.step,{50,60,100,80})==0,"textureless ROI must fail");
      require(tracking_initialize(t.get(),first.data,size.width,size.height,first.step,{50,60,100,80})==1,"reinitialize failed");
    }
    // Save a deterministic video for headless and interactive example validation.
    cv::VideoWriter writer("sample-tracking.avi",cv::VideoWriter::fourcc('M','J','P','G'),30,{480,320});
    require(writer.isOpened(),"video writer failed");
    for(int i=0;i<60;++i) writer.write(frame(i,{480,320}));
    writer.release();
    cv::VideoCapture cap("sample-tracking.avi");require(cap.isOpened(),"video readback failed");
    std::cout<<"PASS: landscape/portrait motion, 50 frames with history trimming, invalid input, loss, reinitialization, video roundtrip\n";
    return 0;
  } catch(const std::exception& e) { std::cerr<<"FAIL: "<<e.what()<<'\n';return 1; }
}
