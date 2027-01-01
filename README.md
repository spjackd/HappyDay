# HappyDay

HappyDay는 C++와 [raylib](https://www.raylib.com/)로 만든 2D 플랫폼 게임입니다. 플레이어를 조작해 장애물을 피하고 각 레벨의 목표 지점에 도달하세요.

## 게임 플레이

- 현재 두 개의 레벨이 있으며, 목표 지점에 도달하면 다음 레벨로 이동합니다.
- 가시에 닿거나 맵 아래로 떨어지면 현재 레벨을 다시 시작합니다.
- 숨겨진 발판, 밟으면 떨어지는 발판, 움직이는 발판 등 다양한 타일이 있습니다.
- 화면에는 플레이 시간과 시도 횟수가 표시됩니다.

## 조작법

| 입력 | 동작 |
| --- | --- |
| ← / A | 왼쪽 이동 |
| → / D | 오른쪽 이동 |
| Space | 점프 |
| 마우스 휠 | 카메라 확대/축소 |
| C | 카메라 확대율 초기화 |

## 빌드

현재 프로젝트는 Windows용 Visual Studio C++ 솔루션이며, MSVC v145 도구 집합과 Windows SDK를 사용합니다. Visual Studio에서 **Desktop development with C++** 워크로드를 설치하고, vcpkg를 사용할 수 있도록 설정하세요. 의존성은 `vcpkg.json` 매니페스트에 선언되어 있으며 raylib 5.5를 사용합니다.

저장소 루트에서 Developer PowerShell 또는 MSBuild가 설정된 터미널을 열고 다음 명령을 실행합니다.

```powershell
msbuild HappyDay.slnx /m /p:Configuration=Release /p:Platform=x64 /p:VcpkgEnableManifest=true
```

빌드 결과는 `x64/Release`에 생성됩니다. 실행 시 작업 디렉터리에 `assets/icon.png`가 있어야 합니다. GitHub Releases에서 배포 파일을 받은 경우 압축을 푼 디렉터리에서 실행 파일과 `assets` 폴더를 함께 유지하세요.

## 프로젝트 구조

```text
HappyDay/
├── HappyDay.slnx             # Visual Studio 솔루션
├── vcpkg.json                # raylib 의존성 선언
├── HappyDay/
│   ├── Game.cpp / Game.hpp   # 게임 루프, 화면 및 카메라
│   ├── Player.cpp / Player.hpp
│   ├── Entity.cpp / Entity.hpp
│   ├── Level.cpp / Level.hpp
│   ├── LevelData.hpp         # 레벨 타일 데이터
│   ├── LevelManager.cpp / LevelManager.hpp
│   ├── GameConfig.hpp        # 화면 및 게임 설정
│   └── assets/icon.png       # 창 아이콘
└── .github/workflows/build.yml
```

`main` 브랜치의 푸시와 풀 리퀘스트에서 Windows 빌드가 실행됩니다. `v*` 형식의 태그를 푸시하면 빌드 파일의 압축, 출처 증명 생성 및 GitHub Release 게시도 진행됩니다.
