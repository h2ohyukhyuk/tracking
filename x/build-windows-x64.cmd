rmdir build /s /q
mkdir build\windows
mkdir build\windows\x64

set CMAKE_ARGS=%CMAKE_ARGS% -G="Visual Studio 16 2019" -A=x64

rem Use-specified CMake arguments go last to allow overridding defaults
set CMAKE_ARGS=%CMAKE_ARGS% %*

echo %CMAKE_ARGS%

cd build\windows\x64 && cmake ..\..\.. %CMAKE_ARGS%
cmake --build . -j 4 --config Release

Release\Tracker.exe