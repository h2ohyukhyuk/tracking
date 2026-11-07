# Locate OpenCV and build the pinned dependencies prepared by bootstrap_dependencies.py.
if(NOT OpenCV_DIR AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../opencv-4.13.0/opencv/build/OpenCVConfig.cmake")
  set(OpenCV_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../opencv-4.13.0/opencv/build" CACHE PATH "OpenCV CMake package")
endif()
find_package(OpenCV 4 CONFIG REQUIRED COMPONENTS core imgproc video calib3d highgui videoio imgcodecs)

foreach(dep protobuf abseil-cpp eigen mediapipe)
  if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/third_party/${dep}")
    message(FATAL_ERROR "Missing ${dep}. Run: python scripts/bootstrap_dependencies.py")
  endif()
endforeach()

function(tracking_dependencies)
  # Function scope keeps dependencies static without changing the tracking option.
  set(BUILD_SHARED_LIBS OFF)
  set(ABSL_BUILD_TESTING OFF CACHE BOOL "" FORCE)
  set(ABSL_PROPAGATE_CXX_STD ON CACHE BOOL "" FORCE)
  set(ABSL_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
  add_subdirectory(third_party/abseil-cpp EXCLUDE_FROM_ALL)

  set(protobuf_BUILD_TESTS OFF CACHE BOOL "" FORCE)
  set(protobuf_BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
  set(protobuf_MSVC_STATIC_RUNTIME OFF CACHE BOOL "" FORCE)
  set(protobuf_WITH_ZLIB OFF CACHE BOOL "" FORCE)
  add_subdirectory(third_party/protobuf/cmake EXCLUDE_FROM_ALL)
endfunction()

tracking_dependencies()
