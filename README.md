# Tenet Project (WTIIN)

**Unreal Engine 5.5** 기반의 **3 vs 3 팀 데스매치 멀티플레이어 액션 게임**입니다.
언리얼 데디케이티드 서버와 **Boost.Asio로 직접 구현한 로비/매칭 서버**를 함께 사용하며, PC(Windows)와 모바일(Android) 환경을 지원합니다.

> 언리얼 프로젝트명: `WTIIN` (`WTIIN.uproject`)

---

## 소개 영상

[![What Time Is It Now 게임 소개 영상](https://img.youtube.com/vi/oeGqXaVlVGg/hqdefault.jpg)](https://youtu.be/oeGqXaVlVGg)

▶ 이미지를 클릭하면 YouTube에서 게임 소개 및 설명 영상(5분)을 볼 수 있습니다.

---

## 수상 내역

- **2025 한국공학대전** 학과우수작 선정
- **2025 AI·SW 캡스톤 디자인경진대회** 장려상 수상 (한국공학대학교 SW중심대학사업단)

---


## 주요 특징

- **팀 데스매치**: 레드 / 블루 두 팀이 대결하며, 먼저 **30킬**을 달성하거나 제한 시간이 끝나면 게임이 종료됩니다.
- **캐릭터 선택 단계**: 매치 시작 전 제한 시간 안에 캐릭터를 고르며, 같은 팀 안에서는 캐릭터가 중복되지 않습니다. 시간 안에 고르지 않으면 무작위로 배정됩니다.
- **7종의 플레이어블 캐릭터**: 근접형 / 원거리형으로 나뉘며 각자 고유한 스킬을 가집니다.
- **되감기(Rewind) 시스템**: 캐릭터 상태를 기록해 두었다가 과거 상태로 되돌리는 회귀 스킬을 구현했습니다.
- **파괴 가능한 지형**: Chaos 물리 기반으로 블록을 부술 수 있고, 일부 스킬로 부서진 블록을 복구할 수 있습니다.
- **커스텀 로비 서버**: 로그인 → 매치 요청 → 인원이 모이면 게임 서버 프로세스를 띄우고 포트를 클라이언트에 전달합니다.
- **모바일 UI**: 가상 이동 버튼, 공격 / 스킬 버튼, 스킬 쿨다운, 킬 로그, 전투 결과 화면 등을 제공합니다.
- **튜토리얼 / 연습 모드**: 별도 게임모드로 기본 조작(이동, 공격, 스킬)을 익힐 수 있습니다.

---

## 캐릭터

| 캐릭터 | 타입 | 스킬 요약 |
|---|---|---|
| **Descent** | 원거리 | 일정 범위에 투사체 속도를 바꾸는 영역 생성 (`ProjectileSpeed`) |
| **Rico** | 원거리 | 스킬 투사체가 닿은 파괴된 블록을 원래대로 복구 |
| **Sig** | 원거리 | 범위 내 아군 부활 영역 생성 (`Resurrection`) |
| **Force** | 원거리 | 두 개의 포탈(A/B)을 설치해 순간 이동 |
| **Mad** | 근접 | 범위 내 대상을 과거 상태로 되돌리는 회귀 영역 (`Regression`) |
| **Sley** | 근접 | 스킬 사용 중 부딪힌 블록을 강하게 파괴 |
| **Tabi** | 근접 | 범위 내 대상을 얼리는 빙결 영역 (`Freeze`) |

---

## 기술 스택

| 구분 | 내용 |
|---|---|
| 엔진 | Unreal Engine 5.5 (C++ / Blueprint) |
| 언어 | C++ |
| 네트워크 (인게임) | UE 데디케이티드 서버, Replication / RPC |
| 네트워크 (로비) | Boost.Asio 기반 TCP 서버 (포트 `31400`) |
| 주요 모듈 | Enhanced Input, UMG, Niagara, Chaos(Geometry Collection / Field System), AI Module, Navigation System |
| 플랫폼 | Windows, Android (클라이언트) / Windows, Linux (서버) |
| IDE | Visual Studio 2022 (`.vsconfig` 참고) |

---

## 시스템 구조

```
 ┌──────────────┐   ① 로그인 / 매치 요청 (TCP 31400)   ┌────────────────┐
 │ 게임 클라이언트 │ ───────────────────────────────▶ │   Lobby Server  │
 │  (UE5, PC/모바일)│ ◀─────────────────────────────── │  (Boost.Asio)   │
 └──────┬───────┘   ③ 매치 성공 + 게임 서버 포트 전달     └───────┬────────┘
        │                                                      │ ② 인원이 모이면
        │ ④ 전달받은 포트로 접속                                 │    게임 서버 프로세스 생성
        ▼                                                      ▼
 ┌──────────────────────────────────────────────────────────────────┐
 │           UE5 Dedicated Server (WTIINServer, 매치마다 1개)          │
 │                  무작위 맵 선택 · 지정 포트로 실행                    │
 └──────────────────────────────────────────────────────────────────┘
```

1. 클라이언트가 로비 서버에 접속해 닉네임으로 로그인합니다.
2. 매치를 요청하면 로비 서버의 대기열에 들어갑니다.
3. 대기열에 정해진 인원(`MAX_GAME_PLAYER_NUM`)이 모이면 로비 서버가 사용 가능한 포트를 할당하고, 맵을 무작위로 골라 데디케이티드 서버 프로세스를 실행합니다.
4. 각 클라이언트에게 포트 번호를 보내고, 클라이언트는 해당 게임 서버로 접속합니다.
5. 게임 서버 프로세스가 끝나면 로비 서버가 이를 감지해 포트와 세션 ID를 반환합니다.

### 로비 프로토콜 (`Server/LobbyServer/LobbyServer/Protocol.h`)

| ID | 패킷 | 방향 | 설명 |
|---|---|---|---|
| 1 | `CS_LOGIN_PKT` | C → S | 로그인 (닉네임, 최대 7바이트) |
| 2 | `SC_LOGIN_OK_PKT` | S → C | 로그인 결과 |
| 3 | `CS_MATCH_PKT` | C → S | 매치 요청 |
| 4 | `SC_MATCH_OK_PKT` | S → C | 매치 성공 (게임 서버 포트, 맵 번호) |
| 5 | `CS_MATCH_CANCEL_PKT` | C → S | 매치 취소 |

---

## 폴더 구조

```
Tenet-Project/
├── WTIIN.uproject            # 언리얼 프로젝트 파일
├── Config/                   # 엔진 / 게임 / 입력 / 플랫폼(Android, Linux) 설정
├── Content/
│   └── WTIIN/                # 게임 에셋 (레벨, 모델, 애니메이션, UI, VFX, 사운드 등)
├── Source/
│   ├── WTIIN.Target.cs       # Game 타깃
│   ├── WTIINClient.Target.cs # Client 타깃
│   ├── WTIINServer.Target.cs # Dedicated Server 타깃
│   ├── WTIINEditor.Target.cs # Editor 타깃
│   └── WTIIN/
│       ├── Game/             # GameMode, GameState, PlayerState, GameInstance
│       │                     # (데스매치 / 메인메뉴 / 튜토리얼 / 연습 모드)
│       ├── Player/           # PlayerController (인게임 / 메인메뉴 / 튜토리얼 / 연습), 사운드
│       ├── Character/        # 캐릭터 베이스, 근접 / 원거리 공통 클래스, NPC
│       ├── CharacterPlayable/# 플레이어블 캐릭터 7종
│       ├── CharacterStat/    # 스탯 컴포넌트, 되감기(Rewind) 컴포넌트
│       ├── ActorSkill/       # 스킬 영역 및 상태 효과 (빙결, 회귀, 부활, 투사체 속도 등)
│       ├── ActorProjectile/  # 캐릭터별 투사체
│       ├── ActorIndicator/   # 공격 / 스킬 범위, 타깃, 포탈 인디케이터
│       ├── Actor/            # 파괴 가능한 블록, 부쉬, 포탈, 무덤, BGM 매니저 등
│       ├── Animation/        # AnimInstance, 공격 / 스킬 판정 AnimNotify
│       ├── Interface/        # 게임 시스템 인터페이스
│       ├── UI/               # HUD, 메뉴, 캐릭터 선택, 매칭 대기, 결과 화면 등 위젯
│       ├── GameData/         # 캐릭터 스탯 데이터, 게임 싱글톤, 세이브 정보
│       ├── Backend/          # 로비 서버 통신 클라이언트 (LobbyClient)
│       └── Physics/          # 콜리전 채널 정의
└── Server/
    ├── LobbyServer/          # 로비 / 매칭 서버 (Windows, Visual Studio 솔루션)
    ├── LobbyServer-Linux/    # 로비 / 매칭 서버 (Linux 버전)
    └── DummyClient/          # 로비 서버 테스트용 더미 클라이언트
```

---

## 개발 환경

- Windows 10 / 11
- Unreal Engine **5.5**
- Visual Studio 2022
  - 필요한 워크로드: C++를 사용한 게임 개발, C++를 사용한 데스크톱 개발, .NET 데스크톱 개발
  - Windows 11 SDK (22621), MSVC v14.38
  - 프로젝트를 열면 `.vsconfig`를 통해 누락된 구성 요소 설치 안내가 표시됩니다.
- **Boost** (클라이언트 빌드 및 로비 서버 빌드에 필요)
- (서버 타깃 빌드 시) Unreal Engine **소스 빌드** 버전
- (모바일 빌드 시) Android SDK / NDK

---

## 빌드 및 실행

### 1. 게임 클라이언트

1. 저장소를 클론합니다.
   ```bash
   git clone https://github.com/hhj-ini/Tenet-Project.git
   ```
2. `WTIIN.uproject` 우클릭 → **Generate Visual Studio project files** 를 실행합니다.
3. 생성된 `WTIIN.sln`을 Visual Studio로 열고 `Development Editor` / `Win64` 구성으로 빌드합니다.
4. 에디터에서 실행합니다. 패키징된 게임의 시작 맵은 `MainMenuLevel`입니다.

### 2. 데디케이티드 서버

1. Unreal Engine 소스 빌드 환경에서 `WTIINServer` 타깃을 빌드합니다.
2. 에디터의 **Platforms → Windows (또는 Linux) → Server** 로 패키징합니다.
3. 수동 실행 예시:
   ```bash
   WTIINServer.exe /Game/WTIIN/Level/Maps/20250510 -log -port=7777
   ```
   보통은 로비 서버가 매치마다 자동으로 실행합니다.

### 3. 로비 서버

- **Windows**: `Server/LobbyServer/LobbyServer.sln`을 열어 빌드합니다. (Boost 경로 설정 필요)
- **Linux**: `Server/LobbyServer-Linux/` 소스를 빌드합니다.
- 실행하면 TCP **31400** 포트에서 클라이언트 접속을 받습니다.

---

## ⚠️ 실행 환경을 바꿀 때 확인할 것

서버 주소와 실행 파일 경로가 코드에 직접 들어가 있으므로, 환경(로컬 / LAN / 클라우드, Windows / Linux)이 바뀌면 아래 항목을 함께 수정해야 합니다.

| 파일 | 위치 | 내용 |
|---|---|---|
| `Source/WTIIN/Game/WTGameInstance.cpp` | `SendLogin()` | 로비 서버 접속 IP (endpoint) |
| `Source/WTIIN/Backend/LobbyClient.cpp` | `ProcessPacket()` | 매치 성공 후 접속할 게임 서버 IP |
| `Server/LobbyServer/LobbyServer/GameServerManager.cpp` | `SpawnServerProcess()` | 패키징된 `WTIINServer` 실행 파일 경로 |
| `Server/LobbyServer/LobbyServer/WTIINNetwork.h` | `MAX_GAME_PLAYER_NUM` | 매치 인원 수 (정식 6명, 현재 디버깅용 3명) |

각 파일에는 환경별 IP와 경로가 주석으로 남아 있으니, 필요한 줄의 주석만 해제해서 사용하면 됩니다.

---

## 게임 규칙 요약

| 항목 | 값 |
|---|---|
| 매치 인원 | 3 vs 3 (총 6명) |
| 종료 조건 | 한 팀이 킬 수 30을 먼저 달성하거나 제한 시간이 끝날 때 |
| 맵 | 매치마다 2개 맵 중 무작위 선택 |
| 리스폰 | 사망 후 일정 시간 뒤 팀 시작 지점에서 부활 |
