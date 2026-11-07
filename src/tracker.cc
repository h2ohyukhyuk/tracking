#include "tracking/tracker.h"
#include "tracking.h"
#include <opencv2/calib3d.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/video/tracking.hpp>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <limits>
#include <memory>
#include <stdexcept>
#include <vector>

struct TrackingHandle {
  std::unique_ptr<mediapipe::MotionBox> box;
  cv::Mat previous;
  std::vector<cv::Point2f> points;
  std::vector<int> ids;
  int next_id = 0;
  int frame = 0;
  TrackingRect roi{};
  char error[512]{};
};

namespace {
int fail(TrackingHandle* t, const char* text, int result = -1) {
  if (t) std::snprintf(t->error, sizeof(t->error), "%s", text);
  return result;
}
cv::Mat gray(const uint8_t* data, int w, int h, size_t stride) {
  if (!data || w < 16 || h < 16 || w > 32768 || h > 32768 ||
      stride < size_t(w) * 3 || stride > std::numeric_limits<size_t>::max() / size_t(h))
    throw std::invalid_argument("Invalid BGR frame or stride");
  cv::Mat result;
  cv::cvtColor(cv::Mat(h, w, CV_8UC3, const_cast<uint8_t*>(data), stride), result, cv::COLOR_BGR2GRAY);
  return result;
}
cv::Rect bounds(TrackingRect r, cv::Size size) {
  return cv::Rect(cvFloor(r.x), cvFloor(r.y), cvCeil(r.width), cvCeil(r.height)) & cv::Rect({}, size);
}
void replenish(TrackingHandle& t) {
  if (t.next_id > std::numeric_limits<int>::max() - 2000)
    throw std::runtime_error("Track ID limit reached; reinitialize");
  cv::Mat mask(t.previous.size(), CV_8U, cv::Scalar(255));
  for (auto p : t.points) cv::circle(mask, p, 6, cv::Scalar(0), -1);
  // Prioritize the target so a small ROI has enough optical-flow features.
  cv::Mat roi_mask(t.previous.size(), CV_8U, cv::Scalar(0));
  cv::Rect region = bounds(t.roi, t.previous.size());
  if (region.area()) mask(region).copyTo(roi_mask(region));
  std::vector<cv::Point2f> extra;
  cv::goodFeaturesToTrack(t.previous, extra, 160, 0.01, 5, roi_mask);
  for (auto p : extra) {
    t.points.push_back(p); t.ids.push_back(t.next_id++);
    cv::circle(mask, p, 6, cv::Scalar(0), -1);
  }
  if (t.points.size() < 800) {
    cv::goodFeaturesToTrack(t.previous, extra, 800 - int(t.points.size()), 0.01, 8, mask);
    for (auto p : extra) { t.points.push_back(p); t.ids.push_back(t.next_id++); }
  }
}
bool in_image(cv::Point2f p, cv::Size size) {
  return std::isfinite(p.x) && std::isfinite(p.y) && p.x >= 0 && p.y >= 0 && p.x < size.width && p.y < size.height;
}
}

extern "C" {
TrackingHandle* tracking_create(void) {
  try { return new TrackingHandle; } catch (...) { return nullptr; }
}
void tracking_destroy(TrackingHandle* t) { delete t; }
const char* tracking_error(const TrackingHandle* t) { return t ? t->error : "Null tracker"; }

int tracking_initialize(TrackingHandle* t, const uint8_t* data, int w, int h, size_t stride, TrackingRect roi) {
  if (!t) return -1;
  t->error[0] = 0;
  t->box.reset();
  try {
    if (!std::isfinite(roi.x) || !std::isfinite(roi.y) || !std::isfinite(roi.width) || !std::isfinite(roi.height) ||
        roi.x < 0 || roi.y < 0 || roi.width < 8 || roi.height < 8 || roi.x + roi.width > w || roi.y + roi.height > h)
      return fail(t, "ROI must be at least 8x8 and completely inside the frame");
    t->previous = gray(data, w, h, stride);
    t->roi = roi; t->frame = 0; t->next_id = 0; t->points.clear(); t->ids.clear();
    replenish(*t);
    int inside = 0;
    for (auto p : t->points) if (cv::Rect2f(roi.x, roi.y, roi.width, roi.height).contains(p)) ++inside;
    if (inside < 6) return fail(t, "ROI has too few features; choose a textured target", 0);
    mediapipe::TrackStepOptions options;
    options.set_tracking_degrees(mediapipe::TrackStepOptions::TRACKING_DEGREE_OBJECT_ROTATION_SCALE);
    options.set_track_object_and_camera(true);
    t->box = std::make_unique<mediapipe::MotionBox>(options);
    mediapipe::MotionBoxState state;
    state.set_pos_x(roi.x / w); state.set_pos_y(roi.y / h);
    state.set_width(roi.width / w); state.set_height(roi.height / h);
    t->box->ResetAtFrame(0, state);
    return 1;
  } catch (const std::exception& e) { t->box.reset(); return fail(t, e.what()); }
    catch (...) { t->box.reset(); return fail(t, "Unexpected initialization error"); }
}

int tracking_update(TrackingHandle* t, const uint8_t* data, int w, int h, size_t stride,
                    double elapsed_ms, TrackingRect* roi) {
  if (!t) return -1;
  t->error[0] = 0;
  if (!t->box) return fail(t, "Tracker is not initialized or was lost", 0);
  try {
    if (!roi || w != t->previous.cols || h != t->previous.rows || !std::isfinite(elapsed_ms) || elapsed_ms <= 0)
      return fail(t, "Invalid output, frame size, or frame duration");
    cv::Mat current = gray(data, w, h, stride);
    replenish(*t);
    std::vector<cv::Point2f> next, back, old_good, new_good, bg_old, bg_new;
    std::vector<unsigned char> valid, reverse_valid;
    std::vector<float> errors;
    cv::calcOpticalFlowPyrLK(t->previous, current, t->points, next, valid, errors, {21,21}, 3);
    cv::calcOpticalFlowPyrLK(current, t->previous, next, back, reverse_valid, errors, {21,21}, 3);
    std::vector<int> good_ids;
    cv::Rect2f target(t->roi.x, t->roi.y, t->roi.width, t->roi.height);
    int target_features = 0;
    for (size_t i = 0; i < next.size(); ++i) {
      if (!valid[i] || !reverse_valid[i] || !in_image(next[i], current.size()) || cv::norm(back[i] - t->points[i]) > 1.5) continue;
      old_good.push_back(t->points[i]); new_good.push_back(next[i]); good_ids.push_back(t->ids[i]);
      if (target.contains(t->points[i])) ++target_features;
      else { bg_old.push_back(t->points[i]); bg_new.push_back(next[i]); }
    }
    if (target_features < 6) { t->box.reset(); return fail(t, "Target lost: insufficient consistent features", 0); }
    cv::Mat affine;
    if (bg_old.size() >= 12) affine = cv::estimateAffinePartial2D(bg_old, bg_new, cv::noArray(), cv::RANSAC, 2.0);
    if (affine.empty()) affine = (cv::Mat_<double>(2,3) << 1,0,0,0,1,0);
    const float scale = 1.0f / std::max(w,h);
    mediapipe::MotionVectorFrame mv;
    mv.aspect_ratio = float(w)/h;
    mv.duration_ms = float(std::clamp(elapsed_ms, 1.0, 1000.0));
    mv.valid_background_model = true;
    auto a = [&](int r, int c) { return affine.at<double>(r,c); };
    mv.background_model.set_h_00(a(0,0)); mv.background_model.set_h_01(a(0,1)); mv.background_model.set_h_02(a(0,2)*scale);
    mv.background_model.set_h_10(a(1,0)); mv.background_model.set_h_11(a(1,1)); mv.background_model.set_h_12(a(1,2)*scale);
    for (size_t i = 0; i < old_good.size(); ++i) {
      auto p = old_good[i]; auto q = new_good[i];
      cv::Point2f camera(float(a(0,0)*p.x+a(0,1)*p.y+a(0,2)-p.x), float(a(1,0)*p.x+a(1,1)*p.y+a(1,2)-p.y));
      mediapipe::MotionVector v(Vector2_f(p.x*scale,p.y*scale), Vector2_f(camera.x*scale,camera.y*scale),
        Vector2_f((q.x-p.x-camera.x)*scale,(q.y-p.y-camera.y)*scale));
      v.track_id = good_ids[i]; mv.motion_vectors.push_back(v);
    }
    // MotionBox uses binary search on x coordinates.
    std::sort(mv.motion_vectors.begin(),mv.motion_vectors.end(),[](const auto& a,const auto& b){return a.pos.x()<b.pos.x();});
    bool ok = t->box->TrackStep(t->frame, mv, true);
    auto state = t->box->StateAtFrame(++t->frame);
    if (!ok || state.track_status() < mediapipe::MotionBoxState::BOX_TRACKED) {
      t->box.reset(); return fail(t, "MediaPipe reported tracking loss", 0);
    }
    // Preserve the engine's rotated box internally, return its axis-aligned envelope.
    auto corners = mediapipe::MotionBoxCorners(state, Vector2_f(float(w),float(h)));
    float x0=float(w),y0=float(h),x1=0,y1=0;
    for (auto p : corners) { x0=std::min(x0,p.x()); y0=std::min(y0,p.y()); x1=std::max(x1,p.x()); y1=std::max(y1,p.y()); }
    x0=std::clamp(x0,0.0f,float(w)); y0=std::clamp(y0,0.0f,float(h));
    x1=std::clamp(x1,0.0f,float(w)); y1=std::clamp(y1,0.0f,float(h));
    if (!std::isfinite(x0+y0+x1+y1) || x1-x0<2 || y1-y0<2) { t->box.reset(); return fail(t,"Target outside image",0); }
    t->roi = {x0,y0,x1-x0,y1-y0}; *roi = t->roi;
    t->points = std::move(new_good); t->ids = std::move(good_ids); t->previous = current;
    t->box->TrimFront(30);
    return 1;
  } catch (const std::exception& e) { t->box.reset(); return fail(t,e.what()); }
    catch (...) { t->box.reset(); return fail(t,"Unexpected tracking error"); }
}
}
