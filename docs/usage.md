# 빌드 및 사용 안내

[프로젝트 개요](../README.md)

모든 명령은 프로젝트 루트에서 실행합니다.

## Windows 빌드

- Visual Studio C++ Build Tools, Windows SDK, CMake 3.24 이상
- Python 3.9 이상 (최초 의존성 다운로드; 표준 라이브러리만 사용)
- OpenCV C++ SDK (현재 PC: `C:/projects/opencv-4.13.0/opencv/build`)

프로젝트 루트의 PowerShell에서:

```powershell
# DLL 및 예제, 테스트
.\scripts\build.ps1 -Linkage Shared
# 정적 라이브러리 및 예제, 테스트
.\scripts\build.ps1 -Linkage Static
# 둘 다 순서대로 빌드/검증
.\scripts\build.ps1 -Linkage Both
```

스크립트는 PATH에 CMake가 없으면 Visual Studio 설치에서 찾습니다.
다른 설치는 `-OpenCVDir C:/opencv/build`, 다른 VS 버전은
`-Generator 'Visual Studio 17 2022'`로 지정합니다.
`-Configuration Debug`도 지원합니다. 서로 다른 generator는 별도 빌드 폴더를 사용하세요.

직접 CMake를 사용할 수도 있습니다:

```powershell
python scripts/bootstrap_dependencies.py
cmake -S . -B out/shared -A x64 -DBUILD_SHARED_LIBS=ON
cmake --build out/shared --config Release --parallel 4
ctest --test-dir out/shared -C Release --output-on-failure

cmake -S . -B out/static -A x64 -DBUILD_SHARED_LIBS=OFF
cmake --build out/static --config Release --parallel 4
ctest --test-dir out/static -C Release --output-on-failure
```

`CMakePresets.json`의 `shared`와 `static`은 이 PC의 VS 2026용입니다.
예제/테스트가 필요 없으면 `TRACKING_BUILD_EXAMPLE=OFF`, `TRACKING_BUILD_TESTS=OFF`를 사용합니다.

## 산출물과 실행

| 구성 | 라이브러리 | 예제 |
|---|---|---|
| DLL | `out/shared/Release/tracking.dll`, import library `tracking.lib` | `out/shared/Release/tracking_demo.exe` |
| 정적 | `out/static/Release/tracking.lib` | `out/static/Release/tracking_demo.exe` |

Debug 구성은 `Debug/`에 생성되며 tracking 라이브러리 이름에는 `d`가 붙습니다.
OpenCV DLL과 FFmpeg 동영상 backend는 실행 파일 옆으로 자동 복사됩니다.
**정적 선택은 tracking 라이브러리의 링크 방식입니다.** 공식 OpenCV SDK는 DLL이므로
정적 tracking 예제에도 OpenCV DLL이 필요합니다. Protobuf와 Abseil은 정적으로 빌드됩니다.

```powershell
.\out\shared\Release\tracking_demo.exe
# 또는 경로를 직접 지정
.\out\static\Release\tracking_demo.exe 'C:\videos\sample.mp4'
```

1. 실행하면 Windows 파일 선택창이 열립니다. 동영상을 선택합니다.
2. 첫 프레임에서 마우스로 사각형을 드래그하고 Enter 또는 Space로 확정합니다.
3. 초록색 박스가 추적 결과입니다. `R`로 현재 프레임에서 ROI를 다시 지정할 수 있습니다.
4. Space: 일시정지/재생, `N`: 일시정지 상태에서 다음 프레임, `Q`/Esc: 종료.
5. ROI 선택 중 `C`: 선택 취소. 파일 선택 취소는 정상 종료합니다.

화면은 최대 1280×720에 맞춰 표시하며 ROI는 원본 해상도로 환산합니다.
영상 오디오는 재생하지 않습니다. 추적 상실 시 자동 재검출하지 않고 ROI 재선택을 기다립니다.
단색 영역, 빠른 이동, 가림, 큰 시점 변화에서는 추적이 끊길 수 있습니다.
Windows 파일 선택과 명령행은 Unicode를 처리하지만 실제 코덱 지원은 OpenCV/FFmpeg 구성에 따릅니다.

화면 없이 검증:

```powershell
.\out\shared\Release\tracking_demo.exe .\out\shared\sample-tracking.avi --roi 50 60 100 80 --headless
```

종료 코드: 0 정상, 1 입력/실행 오류, 2 headless 추적 상실 또는 2프레임 미만.
CTest는 가로·세로 영상에서 50프레임의 위치 오차와 history trimming,
잘못된 입력, 특징 없는 ROI, 가림으로 인한 상실, 재초기화, 영상 저장/읽기 및 실제 예제 실행을 확인합니다.

## 라이브러리 사용

공개 API: `include/tracking/tracker.h`. 입력은 BGR8 영상, stride는 바이트 단위,
ROI는 원본 영상의 픽셀 좌표입니다. update에 전달하는 시간은 이전 영상 프레임과의 간격(ms)입니다.
결과는 내부 회전 박스를 감싸는 축 정렬 사각형입니다.
인스턴스 하나는 하나의 스트림에서 순차적으로 사용합니다. 영상 크기가 바뀌면 재초기화하세요.

```cpp
#include <tracking/tracker.h>
TrackingHandle* tracker = tracking_create();
TrackingRect roi{50, 60, 100, 80};
int ok = tracking_initialize(tracker, first.data, first.cols, first.rows, first.step, roi);
// 다음 프레임마다 호출 (성공 1, 상실 0, 입력/실행 오류 -1)
if (ok == 1)
    ok = tracking_update(tracker, next.data, next.cols, next.rows, next.step, 1000.0/30, &roi);
if (ok != 1) std::cerr << tracking_error(tracker);
tracking_destroy(tracker);
```

기존 CMake 프로젝트에서는 `add_subdirectory(path/to/tracking)` 후
`target_link_libraries(my_app PRIVATE Tracking::tracking)`를 사용하세요.
이 타깃은 DLL import/export 정의와 정적 빌드의 전이 링크 의존성을 전파합니다.
수동 DLL 사용 시 `TRACKING_SHARED`를 정의하고 import library를 링크합니다.
수동 정적 링크는 `tracking.lib` 외에 `tracking_proto.lib`, Protobuf, Abseil 및 OpenCV의
링크 의존성이 필요하므로 CMake 타깃 사용을 권장합니다. C API 경계로 C++/STL 타입을 노출하지 않습니다.

## 복구 범위와 출처

- `src/mediapipe/tracking.cc`, `tracking.h`: 기존 저장소의 MotionBox 구현을 이동했습니다. 알고리즘은 그대로 유지합니다.
- 누락된 `motion_models`, `measure_time`, vector/singleton/OpenCV 호환 헤더는
  [MediaPipe v0.10.14](https://github.com/google-ai-edge/mediapipe/tree/4cf89a70942ca3252e46ace7e4552f53be9bef2e)에서 복구했습니다.
  원본 라이선스는 `third_party/mediapipe/LICENSE`, 파일별 해시는 같은 폴더의 `UPSTREAM.json`에 있습니다.
- `src/compat/mediapipe/framework/port/logging.h`는 VLOG를 Abseil에 연결하는 호환 헤더입니다.
- Protobuf 3.20.3, Abseil 20240116.2, Eigen 3.4.0은 다운로드 SHA-256을 고정했습니다.
  `scripts/bootstrap_dependencies.py`로 준비하며, 내려받은 소스는 `third_party/`에 보관합니다.
- `proto/`에는 실제 엔진에서 사용하는 스키마 5개만 있습니다.
  C++ 코드는 빌드마다 함께 빌드한 protoc로 `out/<구성>/generated/`에 생성합니다.
- 예전 이미지 데모, 사용하지 않는 Calculator·box_tracker 소스, 중복 생성 코드와
  오래된 Visual Studio 빌드 산출물은 정리했습니다.
  현재 빌드 범위는 단일 ROI 영상 추적을 위한 MotionBox 엔진입니다.
- 과거 빌드 산출물과 데모 이미지는 `out/legacy/`, 실행 로그는 `out/logs/`에 보관합니다.
  이 폴더들은 현재 빌드 입력에 포함되지 않습니다.

원본 Apache-2.0 표시를 유지합니다. 배포 시 사용한 OpenCV 및 third_party 라이선스도 포함하세요.
