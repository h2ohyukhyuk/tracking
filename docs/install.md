## Prerequisites

### absl

[Document](https://abseil.io/docs/cpp/quickstart-cmake#linking-your-code-to-the-abseil-repository)
```sh
$ git clone https://github.com/abseil/abseil-cpp.git
$ cd abseil-cpp
$ mkdir build && cd build
$ cmake -DABSL_BUILD_TESTING=ON -DABSL_USE_GOOGLETEST_HEAD=ON -DCMAKE_CXX_STANDARD=14 ..
$ cmake --build . --target install
```

### opencv
```sh
$ mkdir opencv-4.2
$ cd opencv-4.2
$ git clone https://github.com/opencv/opencv_contrib.git
$ git clone https://github.com/opencv/opencv.git
$ cd opencv_contrib
$ git checkout 4.2
$ cd ../opencv
$ git checkout 4.2
$ mkdir ../build
$ cd ../build
$ cmake -D CMAKE_BUILD_TYPE=RELEASE -D CMAKE_INSTALL_PREFIX=../install -D WITH_TBB=OFF -D WITH_IPP=OFF -D WITH_1394=OFF -D BUILD_WITH_DEBUG_INFO=OFF -D BUILD_DOCS=OFF -D INSTALL_C_EXAMPLES=ON -D BUILD_EXAMPLES=OFF -D BUILD_TESTS=OFF -D BUILD_PERF_TESTS=OFF -D WITH_QT=OFF -D WITH_GTK=ON -D WITH_OPENGL=OFF -D OPENCV_EXTRA_MODULES_PATH=../../opencv_contrib-4.2.0/modules -D OPENCV_ENABLE_NONFREE=ON -D WITH_V4L=ON  -D WITH_FFMPEG=ON -D WITH_XINE=ON -D OPENCV_GENERATE_PKGCONFIG=ON ../
$ cmake --build . --target install

```

### protobuf

[protobug download](https://github.com/protocolbuffers/protobuf/releases/tag/v3.20.3)