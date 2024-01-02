## Prerequisites

#### find package 설명
https://runebook.dev/ko/docs/cmake/command/find_package?

### gtest

[Document](https://github.com/google/googletest/blob/main/googletest/README.md)

```sh
$ mkdir gtest
$ cd gtest
$ git clone clone https://github.com/google/googletest.git -b v1.14.0
$ cd googletest
$ mkdir build
$ cmake -DCMAKE_INSTALL_PREFIX="C:/Program Files (x86)/GTest" ..
$ cmake --build . --target install --config Release
```
### absl

[Document](https://abseil.io/docs/cpp/uickstart-cmake#linking-your-code-to-the-abseil-repository)
```sh
$ git clone https://github.com/abseil/abseil-cpp.git
$ cd abseil-cpp
$ mkdir build && cd build
$ cmake -DCMAKE_INSTALL_PREFIX="C:/Program Files (x86)/absl" -DCMAKE_BUILD_TYPE=RELEASE -DABSL_BUILD_TESTING=ON -DABSL_USE_GOOGLETEST_HEAD=ON -DCMAKE_CXX_STANDARD=17 ..
$ cmake --build . --target install --config Release
```

### protobuf

[protobuf cmake build](https://github.com/protocolbuffers/protobuf/blob/main/cmake/README.md)

```sh
$ mkdir protobuf-3.20.3
$ cd protobuf-3.20.3
$ git clone -b v3.20.3 https://github.com/protocolbuffers/protobuf.git
$ cd protobuf
$ git submodule update --init --recursive
$ mkdir build_dir
$ cd build_dir
$ cmake -DCMAKE_INSTALL_PREFIX="C:/Program Files (x86)/protobuf" -Bcmake-out -DCMAKE_BUILD_TYPE=RELEASE -DCMAKE_CXX_STANDARD=14 -Dprotobuf_ABSL_PROVIDER=package -DCMAKE_PREFIX_PATH="C:\Program Files (x86)\absl" ../cmake
$ cd cmake-out
$ cmake --build . --target install --config Release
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
$ cmake --build . --target install --config Release

```