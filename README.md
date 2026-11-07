# MediaPipe Tracking

기존 **MediaPipe MotionBox** 엔진을 DLL 또는 정적 라이브러리로 빌드하는 C++ 프로젝트입니다.
공개 C API와 동영상 파일 선택 → 마우스 ROI 지정 → 추적 예제를 제공합니다.
OpenCV는 영상 입출력·특징점·광학 흐름을 담당하며, ROI 추적은 기존 MediaPipe 엔진으로 처리합니다.
별도 학습 모델은 필요하지 않습니다.

## 폴더 구조

```text
tracking/
├─ include/tracking/    공개 C API
├─ src/
│  ├─ tracker.cc        영상 입력과 MotionBox를 연결하는 구현
│  ├─ mediapipe/        기존 MediaPipe 추적 엔진
│  └─ compat/           standalone 빌드용 호환 헤더
├─ proto/               엔진에 필요한 Protobuf 스키마 5개
├─ examples/            동영상·ROI 추적 실행 예제
├─ tests/               추적 정확도·오류 처리·영상 실행 검증
├─ cmake/               의존성·Protobuf 생성·실행 DLL 복사 설정
├─ scripts/             의존성 준비 및 Windows 빌드 스크립트
├─ third_party/         고정 버전 외부 의존성 및 라이선스
├─ docs/                상세 빌드·실행·API 안내
└─ out/                 빌드 결과·생성 코드·로그 (Git 제외)
```

## 빌드와 실행

Visual Studio C++ Build Tools, Windows SDK, CMake 3.24 이상, Python 3.9 이상이 필요합니다.
이 PC의 OpenCV는 `C:/projects/opencv-4.13.0/opencv/build`에서 자동으로 찾습니다.
프로젝트 루트의 PowerShell에서 실행하세요.

```powershell
.\scripts\build.ps1 -Linkage Shared  # DLL + 예제 + 테스트
.\scripts\build.ps1 -Linkage Static  # 정적 라이브러리 + 예제 + 테스트
.\scripts\build.ps1 -Linkage Both    # 두 방식 모두 빌드·검증

.\out\shared\Release\tracking_demo.exe
```

예제를 실행하면 동영상 파일 선택창이 열립니다. 첫 프레임에서 마우스로 ROI를 그린 뒤
Enter 또는 Space로 확정합니다. `R`은 ROI 재선택, Space는 일시정지, `Q`/Esc는 종료입니다.
정적 빌드의 예제는 `out/static/Release/tracking_demo.exe`입니다.

정적 링크 선택은 tracking 라이브러리에 적용됩니다. 두 방식 모두 OpenCV DLL이 필요하며,
빌드 시 실행 파일 옆에 자동 복사됩니다.

[상세 빌드 옵션, API 사용법과 소스 출처](docs/usage.md)를 참고하세요.
