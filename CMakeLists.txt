cmake_minimum_required(VERSION 3.10.0)

project(Tracker)

find_package(protobuf CONFIG REQUIRED)

find_package(absl REQUIRED)

set(OpenCV_PATH C:/projects/opencv-4.2.0/install)
file(GLOB OpenCV_DLLS "${OpenCV_PATH}/x64/vc16/bin/*.dll")
find_package(OpenCV REQUIRED PATHS ${OpenCV_PATH} )
include_directories(${OpenCV_INCLUDE_DIRS})

file(GLOB Proto_FILES "${CMAKE_SOURCE_DIR}/proto/*.proto")
add_library(Proto_OBJECTS OBJECT ${Proto_FILES})
target_link_libraries(Proto_OBJECTS PUBLIC protobuf::libprotobuf)
target_include_directories(Proto_OBJECTS PUBLIC "${CMAKE_SOURCE_DIR}/proto")


protobuf_generate(
    TARGET Proto_OBJECTS
    IMPORT_DIRS "${CMAKE_SOURCE_DIR}/proto"
    PROTOC_OUT_DIR ${CMAKE_SOURCE_DIR})

add_executable(${CMAKE_PROJECT_NAME} main.c image_util.cc)
set_property(TARGET ${CMAKE_PROJECT_NAME} PROPERTY CXX_STANDARD 17)

target_link_libraries(${CMAKE_PROJECT_NAME} absl::strings ${OpenCV_LIBS})

add_custom_command(TARGET ${CMAKE_PROJECT_NAME}
                    POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    ${OpenCV_DLLS}
                    $<TARGET_FILE_DIR:${CMAKE_PROJECT_NAME}>)

