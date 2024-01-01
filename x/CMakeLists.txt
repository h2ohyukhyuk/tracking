cmake_minimum_required(VERSION 3.10.0)

project(Tracker)

# Process Abseil's CMake build system
add_subdirectory(abseil-cpp)

find_package(Eigen3 3.4 REQUIRED NO_MODULE)

set(OpenCV_PATH C:/projects/opencv-4.2.0/install)
find_package(OpenCV REQUIRED PATHS ${OpenCV_PATH} )
include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(${CMAKE_PROJECT_NAME} main.cc)
set_property(TARGET ${CMAKE_PROJECT_NAME} PROPERTY CXX_STANDARD 17)

target_link_libraries(${CMAKE_PROJECT_NAME} ${OpenCV_LIBS} Eigen3::Eigen absl::strings absl::synchronization)

if (MSVC)
  file(GLOB OpenCV_DLLS "C:/projects/opencv-4.2.0/install/x64/vc16/bin/*.dll")
  add_custom_command(TARGET ${CMAKE_PROJECT_NAME}
                     POST_BUILD
                     COMMAND ${CMAKE_COMMAND} -E copy_if_different
                     ${OpenCV_DLLS}
                     $<TARGET_FILE_DIR:${CMAKE_PROJECT_NAME}>)
endif (MSVC)