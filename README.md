# qml-tetris

Qt Quick(QML)과 C++로 구현한 데스크톱 테트리스 게임입니다.  
게임 로직은 C++에서 처리하고, 화면 렌더링과 사용자 입력은 QML Canvas 기반 UI에서 담당합니다.

## 소개

`qml-tetris`는 Qt 6 기반의 테트리스 구현 예제입니다.  
C++ 클래스가 블록 생성, 이동, 회전, 충돌 판정, 라인 삭제, 게임 오버 같은 핵심 게임 상태를 관리하고, QML은 게임 보드와 블록, 다음 블록 미리보기, 이펙트 애니메이션을 표시합니다.

## 주요 기능

- Qt Quick 기반 GUI
- C++로 작성된 테트리스 게임 로직
- QML Canvas를 이용한 보드 및 블록 렌더링
- 10 x 20 기본 게임 필드
- 자동 블록 낙하
- 좌우 이동, 아래 이동, 회전, 즉시 낙하 입력
- 다음 블록 미리보기
- 예상 낙하지점 표시
- 라인 클리어 이펙트
- 즉시 낙하 이펙트
- 게임 오버 처리

## 기술 스택

- C++17 이상
- Qt 6.8+
- Qt Quick / QML
- CMake

## 프로젝트 구조

```text
qml-tetris/
├── CMakeLists.txt
├── header/
│   ├── block.h
│   ├── element.h
│   ├── gamecontroller.h
│   └── map.h
├── src/
│   ├── block.cpp
│   ├── element.cpp
│   ├── gamecontroller.cpp
│   ├── main.cpp
│   └── map.cpp
└── qml/
    ├── Main.qml
    └── canvas/
        ├── BlockCanvas.qml
        ├── MapCanvas.qml
        ├── NextBlockCanvas.qml
        └── effect/
            ├── ClearLineEffectCanvas.qml
            └── DirectFallEffectCanvas.qml
```

## 동작 구조

### C++ 게임 로직

| 파일 | 역할 |
|---|---|
| `main.cpp` | Qt 애플리케이션을 초기화하고 QML 엔진을 실행합니다. |
| `GameController` | QML과 C++ 게임 로직 사이의 중간 컨트롤러입니다. 사용자 입력, 블록 이동, 낙하, 게임 시작 등을 처리합니다. |
| `Map` | 게임 보드 상태를 관리합니다. 벽, 빈 칸, 고정 블록을 저장하고 라인 클리어 및 게임 오버를 판정합니다. |
| `Block` | 현재 블록과 다음 블록의 모양, 색상, 회전, 좌표를 관리합니다. |
| `Element` | 보드나 블록을 구성하는 기본 단위입니다. |

### QML UI

| 파일 | 역할 |
|---|---|
| `Main.qml` | 전체 화면 구성, 게임 패널, 다음 블록 패널, 키 입력, 타이머를 관리합니다. |
| `MapCanvas.qml` | 게임 보드의 벽과 빈 칸을 그립니다. |
| `BlockCanvas.qml` | 현재 블록, 고정 블록, 예상 낙하지점, 블록 이펙트를 그립니다. |
| `NextBlockCanvas.qml` | 다음에 등장할 블록을 표시합니다. |
| `ClearLineEffectCanvas.qml` | 라인 삭제 시 깜빡이는 이펙트를 처리합니다. |
| `DirectFallEffectCanvas.qml` | 즉시 낙하 시 이동 경로 이펙트를 처리합니다. |

## 조작 방법

| 키 | 동작 |
|---|---|
| `←` | 블록을 왼쪽으로 이동 |
| `→` | 블록을 오른쪽으로 이동 |
| `↓` | 블록을 한 칸 아래로 이동 |
| `Space` | 블록 회전 |
| `Enter` | 블록 즉시 낙하 |

## 빌드 및 실행

### 1. 저장소 클론

```bash
git clone https://github.com/Inkiiee/qml-tetris.git
cd qml-tetris
```

### 2. CMake 설정

```bash
cmake -S . -B build
```

### 3. 빌드

```bash
cmake --build build
```

### 4. 실행

빌드가 완료되면 생성된 실행 파일을 실행합니다.

```bash
./build/apptet
```

Windows 환경에서는 빌드 방식이나 생성기 설정에 따라 실행 파일 경로가 달라질 수 있습니다.

## 개발 환경

이 프로젝트는 Qt 6.8 이상을 기준으로 구성되어 있습니다.  
Qt Creator를 사용하면 `CMakeLists.txt`를 열어 더 쉽게 빌드하고 실행할 수 있습니다.

권장 환경:

- Qt 6.8 이상
- CMake 3.16 이상
- C++ 컴파일러
  - Windows: MSVC 또는 MinGW
  - macOS: Clang
  - Linux: GCC 또는 Clang

## 게임 흐름

1. QML에서 `GameController.start_game(10, 20)`을 호출합니다.
2. C++의 `Map`이 보드를 초기화합니다.
3. `GameController`가 현재 블록과 다음 블록을 생성합니다.
4. QML `Timer`가 일정 간격으로 `drop_block()`을 호출해 블록을 아래로 이동시킵니다.
5. 사용자는 키보드 입력으로 블록을 이동, 회전, 즉시 낙하시킬 수 있습니다.
6. 블록이 더 이상 내려갈 수 없으면 보드에 고정됩니다.
7. 한 줄이 모두 채워지면 해당 라인이 삭제되고 이펙트가 재생됩니다.
8. 새 블록을 배치할 수 없는 상태가 되면 게임이 종료됩니다.

## 실행 화면

<p align="center"> <img src="assets/screenshot-1.png" alt="qml-tetris 실행 화면 1" width="45%"> <img src="assets/screenshot-2.png" alt="qml-tetris 실행 화면 2" width="45%"> </p>

게임 진행 화면, 다음 블록 미리보기, 고정된 블록, 예상 낙하지점 등을 확인할 수 있습니다.

## 향후 개선 아이디어

- 점수 시스템 추가
- 레벨 및 낙하 속도 증가 기능
- 게임 시작/일시정지/재시작 UI 추가
- 게임 오버 화면 개선
- 최고 점수 저장 기능
- 사운드 이펙트 추가
- README에 실행 화면 GIF 또는 스크린샷 추가

## 라이선스

현재 저장소에 별도의 라이선스 파일이 포함되어 있지 않습니다.  
오픈소스로 공개하려면 `MIT`, `Apache-2.0`, `GPL` 등 프로젝트 목적에 맞는 라이선스를 추가하는 것을 권장합니다.
