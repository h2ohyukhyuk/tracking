cmake_minimum_required(VERSION 3.24)
project(MediaPipeTracking VERSION 1.0.0 LANGUAGES C CXX)

option(BUILD_SHARED_LIBS "Build tracking as a DLL/shared library (OFF: static library)" ON)
option(TRACKING_BUILD_EXAMPLE "Build interactive video/ROI example" ON)
option(TRACKING_BUILD_TESTS "Build deterministic integration tests" ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
if(MSVC)
  add_compile_options(/utf-8 /bigobj)
  add_compile_definitions(NOMINMAX _USE_MATH_DEFINES)
endif()

include(cmake/Dependencies.cmake)
include(cmake/Protobuf.cmake)
include(cmake/Runtime.cmake)

set(mp "${CMAKE_CURRENT_SOURCE_DIR}/third_party/mediapipe")
add_library(tracking
  src/tracker.cc
  src/mediapipe/tracking.cc
  "${mp}/mediapipe/util/tracking/motion_models.cc"
  "${mp}/mediapipe/util/tracking/measure_time.cc")
add_library(Tracking::tracking ALIAS tracking)
target_compile_definitions(tracking PRIVATE TRACKING_BUILDING_LIBRARY)
if(BUILD_SHARED_LIBS)
  target_compile_definitions(tracking PUBLIC TRACKING_SHARED)
endif()
target_include_directories(tracking PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
  PRIVATE src/compat src/mediapipe "${mp}" "${mp}/mediapipe/util/tracking"
    third_party/eigen ${OpenCV_INCLUDE_DIRS})
target_link_libraries(tracking PRIVATE tracking_proto ${OpenCV_LIBS}
  absl::log absl::check absl::str_format absl::strings absl::synchronization
  absl::time absl::flat_hash_set absl::node_hash_map)
set_target_properties(tracking PROPERTIES DEBUG_POSTFIX d)

if(TRACKING_BUILD_EXAMPLE)
  add_executable(tracking_demo examples/video_tracking.cc)
  target_include_directories(tracking_demo PRIVATE ${OpenCV_INCLUDE_DIRS})
  target_link_libraries(tracking_demo PRIVATE Tracking::tracking ${OpenCV_LIBS})
  if(WIN32)
    target_link_libraries(tracking_demo PRIVATE comdlg32 shell32)
  endif()
  tracking_runtime(tracking_demo)
endif()

if(TRACKING_BUILD_TESTS)
  enable_testing()
  add_executable(tracking_test tests/tracking_test.cc)
  target_include_directories(tracking_test PRIVATE ${OpenCV_INCLUDE_DIRS})
  target_link_libraries(tracking_test PRIVATE Tracking::tracking ${OpenCV_LIBS})
  tracking_runtime(tracking_test)
  add_test(NAME tracking_integration COMMAND tracking_test)
  set_tests_properties(tracking_integration PROPERTIES FIXTURES_SETUP synthetic_video)
  if(TRACKING_BUILD_EXAMPLE)
    add_test(NAME tracking_video_example COMMAND tracking_demo
      "${CMAKE_CURRENT_BINARY_DIR}/sample-tracking.avi" --roi 50 60 100 80 --headless)
    set_tests_properties(tracking_video_example PROPERTIES FIXTURES_REQUIRED synthetic_video)
  endif()
endif()
