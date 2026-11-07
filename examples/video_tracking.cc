#include "tracking/tracker.h"
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#include <commdlg.h>
#include <shellapi.h>
#endif

namespace {
#ifdef _WIN32
std::string utf8(const wchar_t* text) {
  int n = WideCharToMultiByte(CP_UTF8,0,text,-1,nullptr,0,nullptr,nullptr);
  if (!n) throw std::runtime_error("Invalid file path");
  std::string out(n,'\0');
  WideCharToMultiByte(CP_UTF8,0,text,-1,out.data(),n,nullptr,nullptr);
  out.pop_back(); return out;
}
#endif
std::string choose_video() {
#ifdef _WIN32
  wchar_t file[32768]{};
  OPENFILENAMEW ofn{}; ofn.lStructSize=sizeof(ofn);
  ofn.lpstrFile=file; ofn.nMaxFile=32768;
  ofn.lpstrFilter=L"Video files\0*.mp4;*.avi;*.mov;*.mkv;*.wmv;*.m4v;*.webm\0All files\0*.*\0";
  ofn.lpstrTitle=L"Select a video for MediaPipe tracking";
  ofn.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR|OFN_EXPLORER;
  if (GetOpenFileNameW(&ofn)) return utf8(file);
  if (CommDlgExtendedError()) throw std::runtime_error("Could not open file selection dialog");
  return {};
#else
  std::cout << "Video file: "; std::string path; std::getline(std::cin,path); return path;
#endif
}
constexpr const char* window="MediaPipe tracking | R: ROI  Space: pause  N: step  Q/Esc: quit";
double view_scale(const cv::Mat& frame) { return std::min({1.0,1280.0/frame.cols,720.0/frame.rows}); }
bool select_roi(const cv::Mat& frame, TrackingRect& roi) {
  cv::Mat view; double s=view_scale(frame); cv::resize(frame,view,{},s,s);
  cv::Rect r=cv::selectROI(window,view,true,false);
  if (r.empty()) return false;
  roi={float(r.x/s),float(r.y/s),float(r.width/s),float(r.height/s)};
  // Rounding after display scaling must not place the ROI outside the image.
  roi.width=std::min(roi.width,frame.cols-roi.x); roi.height=std::min(roi.height,frame.rows-roi.y);
  return true;
}
}

int main(int argc,char** argv) {
  try {
    std::vector<std::string> args;
#ifdef _WIN32
    SetProcessDPIAware();
    int wide_argc=0; auto wide_argv=CommandLineToArgvW(GetCommandLineW(),&wide_argc);
    if (!wide_argv) throw std::runtime_error("Cannot read command line");
    for(int i=1;i<wide_argc;++i) args.push_back(utf8(wide_argv[i]));
    LocalFree(wide_argv);
#else
    for(int i=1;i<argc;++i) args.emplace_back(argv[i]);
#endif
    std::string path; bool headless=false, has_roi=false; int max_frames=0; TrackingRect roi{};
    for(size_t i=0;i<args.size();++i) {
      if(args[i]=="--help") { std::cout<<"tracking_demo [video] [--roi x y width height] [--headless] [--max-frames N]\nWithout a path, opens a video file dialog on Windows.\n";return 0; }
      if(args[i]=="--headless") headless=true;
      else if(args[i]=="--roi" && i+4<args.size()) {
        roi.x=std::stof(args[++i]);roi.y=std::stof(args[++i]);roi.width=std::stof(args[++i]);roi.height=std::stof(args[++i]);has_roi=true;
      } else if(args[i]=="--max-frames" && i+1<args.size()) {
        max_frames=std::stoi(args[++i]); if(max_frames<1) throw std::runtime_error("--max-frames must be positive");
      } else if(path.empty() && args[i].rfind("--",0)!=0) path=args[i];
      else throw std::runtime_error("Unknown or incomplete argument: "+args[i]);
    }
    if(headless && (path.empty()||!has_roi)) throw std::runtime_error("--headless requires a video path and --roi");
    if(path.empty()) path=choose_video();
    if(path.empty()) return 0;
    cv::VideoCapture cap(path);
    if(!cap.isOpened()) throw std::runtime_error("Cannot open video: "+path);
    cv::Mat frame;
    if(!cap.read(frame)||frame.empty()) throw std::runtime_error("Video has no readable frame");
    double fps=cap.get(cv::CAP_PROP_FPS); if(!std::isfinite(fps)||fps<1||fps>240) fps=30;
    const double frame_ms=1000.0/fps;
    std::unique_ptr<TrackingHandle,decltype(&tracking_destroy)> tracker(tracking_create(),tracking_destroy);
    if(!tracker) throw std::runtime_error("Cannot allocate tracker");
    if(!headless) cv::namedWindow(window,cv::WINDOW_AUTOSIZE);
    if(!has_roi && !select_roi(frame,roi)) { cv::destroyAllWindows();return 0; }
    auto init=[&](){return tracking_initialize(tracker.get(),frame.data,frame.cols,frame.rows,frame.step,roi);};
    int status=init();
    if(headless && status!=1) throw std::runtime_error(tracking_error(tracker.get()));
    bool paused=status!=1, step=false;
    int frames=1, tracked=0, lost=0;
    for(;;) {
      auto start=cv::getTickCount();
      if(!headless) {
        cv::Mat view=frame.clone();
        if(status==1) cv::rectangle(view,cv::Rect2f(roi.x,roi.y,roi.width,roi.height),{0,255,0},2);
        double s=view_scale(frame); cv::resize(view,view,{},s,s);
        std::string label=status==1?(paused?"PAUSED - R to choose ROI":"TRACKING"):"LOST / INVALID ROI - press R";
        cv::putText(view,label,{12,26},cv::FONT_HERSHEY_SIMPLEX,0.65,status==1?cv::Scalar(0,255,0):cv::Scalar(0,0,255),2);
        cv::imshow(window,view);
        int key=cv::waitKey(paused?30:1)&255;
        if(key==27||key=='q'||key=='Q'||cv::getWindowProperty(window,cv::WND_PROP_VISIBLE)<1) break;
        if(key=='r'||key=='R') {
          if(select_roi(frame,roi)) { status=init();paused=status!=1; if(status!=1) std::cerr<<tracking_error(tracker.get())<<'\n'; }
          continue;
        }
        if(key==' ') paused=!paused;
        step=paused&&(key=='n'||key=='N');
        if(paused&&!step) continue;
      }
      if(max_frames && frames>=max_frames) break;
      if(!cap.read(frame)||frame.empty()) break;
      ++frames;
      status=tracking_update(tracker.get(),frame.data,frame.cols,frame.rows,frame.step,frame_ms,&roi);
      if(status==1) ++tracked;
      else {
        ++lost; std::cerr<<tracking_error(tracker.get())<<'\n';
        if(headless) break;
        paused=true;
      }
      if(!headless&&!paused) {
        double elapsed=(cv::getTickCount()-start)*1000.0/cv::getTickFrequency();
        // Do not consume keyboard events during pacing; next iteration handles them.
        if(frame_ms>elapsed) std::this_thread::sleep_for(std::chrono::milliseconds(int(frame_ms-elapsed)));
      }
    }
    if(!headless) cv::destroyAllWindows();
    std::cout<<"frames="<<frames<<" tracked="<<tracked<<" lost="<<lost<<" roi="<<roi.x<<","<<roi.y<<","<<roi.width<<","<<roi.height<<'\n';
    return headless && (lost||frames<2)?2:0;
  } catch(const std::exception& e) { std::cerr<<"Error: "<<e.what()<<'\n';return 1; }
}
