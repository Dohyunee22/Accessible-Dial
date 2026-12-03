# Accessible Dial | Team Handover

2026-12-03 · 하드웨어 통합 후보 / 소프트웨어 인수인계판

이 폴더는 현재 프로젝트의 단일 작업 기준이다. 공개용 판에는 내부 보고서 및 과거 원본 아카이브를 포함하지 않았다. **실제 작업 대상은 아래 두 프로젝트뿐**이다. 과거 소스나 웹 가상 모델을 물리 펌웨어로 혼합하지 않는다.

| 대상 | 작업 폴더 | 기본 PlatformIO 환경 |
|---|---|---|
| Sender (ESP32-S3) | `firmware/AccessibleDial/Sender_v3` | `esp32s3_rotary_blocks` |
| Receiver (ESP32) | `firmware/AccessibleDial/Receiver_v5` | `esp32dev_rotary_handover` |

## 최신 변경: White & Blocks / Persistent Time

Light 바로 다음 Timer → Stopwatch → Activity. 실행 중 화면 고정, MM:SS 초 단위 갱신, 양방향 회전 종료, 결과 유지, 700ms 회전 간격 후 다음 탐색. 타이머 5/15/25/45분, 남은 시간 재개·초기화. 스톱워치 시작·재개·초기화, 기존 99분 상한. 한 번에 한 시간 도구만 실행.

부팅 후 테마는 기존 저장값과 관계없이 White(0)로 시작한다. 다른 저장 필드는 유지한다. Blocks는 Activity 다음의 독립 페이지이다. 메뉴에서 START GAME 선택 후 2초 정지하면 시작. 좌우 회전으로 블록 이동, 회전 후 650ms 정지로 90도 회전(한 번), 8초간 무조작으로 종료한다. 블록은 자동 낙하하며 완성된 줄을 지우고 점수를 표시한다. 센서 오류에서 게임을 종료하며 결과 화면은 회복 후 700ms 이상 정지한 다음 회전하면 탐색으로 돌아간다. 시간 도구와 게임은 동시 실행하지 않는다.

## 먼저 읽을 문서

1. `docs/HARDWARE_AND_SCOPE_KR.md` — 보고서와 실제 소스의 차이, 지원/미지원 장치.
2. `docs/ROTARY_MANUAL_KR.md` — 전체 16페이지의 89개 메뉴(밝기 연속 제어 포함).
3. `docs/HANDOFF_CONTRACT_KR.md` — 담당자 간 논리 상태 계약, 실제 적용 확인, 코드 책임과 제한.
4. `docs/ACCEPTANCE_KR.md` — 보고서 목표 및 아직 수행하지 않은 시험.
5. `validation/TIME_HOST_RESULTS.txt`, `validation/TIME_WASM_RESULTS.txt`, `validation/TIME_BROWSER_RESULTS.txt`, `validation/TARGET_BUILD_STATUS.txt` — 이전 시간 도구 업데이트 검증. 최신 통합 결과는 `validation/WHITE_BLOCKS_FULL_HOST_RESULTS.txt`, `validation/BLOCKS_HOST_RESULTS.txt`, `validation/WHITE_BLOCKS_PRESERVATION.txt`.

## 확인 명령 (PC 호스트/컴파일 전용)

`bash check_host.sh` : C++11 호스트 검증, 실제 Sender 함수의 모의 어댑터 검사, 이전 회귀 시험. g++, Python 3, Node.js 필요.

`bash compile_only.sh` : 최신 Sender blocks와 기존 Receiver handover의 타깃 컴파일만 수행. PlatformIO가 설치되어야 한다. 업로드/플래싱/장치 구동 명령은 포함하지 않는다.

**현재 환경에서는 PlatformIO 및 ESP32 타깃 컴파일러가 없으므로 타깃 빌드를 실행하지 못했다. 실물 동작, 전기적 적합성, 음향 및 햅틱은 미검증이다.** 기존 구성의 네트워크 접속 정보는 비어 있거나 로컬 환경용 자리표시자다. 조도 센서 및 추천은 기존 비활성 설정을 유지했다. 실제 사용은 담당자와 실험 지도자의 승인 및 검증 이후에만 판단한다. 이 패키지에는 모터 구동, FOC, 보정, 전압·토크 설정을 추가하지 않았다.

## 디렉터리

- `firmware/AccessibleDial/` — 활성 펌웨어, 기존 검증, `handover_validation/`, `time_validation/`, 새 `blocks_validation/`.
- `firmware/AccessibleDial_Haptic_Review/` — 기존 오프라인 로그 검토 자료(역사적 기준이며 구동 코드 아님).
- `firmware/HARDENING/`, `firmware/CONTEXT_POLICY_PENDING/` — 회귀 시험 의존성.
- `web/white-studio-minimal/` — White & Blocks 16페이지/89개 메뉴의 최신 웹 가상 데모. 왼쪽 바로가기 기본 활성화, 좌우 회전 버튼, White 초기 테마, 공통 시간 도구와 Blocks 로직. 실제 MQTT, 모터 또는 센서 연결이 없다. 이전 웹 이력은 Git 커밋에서 확인한다.
- `web/white-studio-minimal/site/assets/` — 기존 디자인 보드와 Studio Groove 가로·세로 영상만 보존(펌웨어 버저와 별개).

기존 Node-RED 제어용 flow 및 시험용 도구는 역사적 회귀 검증을 위해 남겨 두었다. 이번 프로파일에서 운영용으로 구분한 것은 `firmware/AccessibleDial/Receiver_v5/node_red_monitor_only.json`이며, 구독/Debug만 포함한다. 네트워크에 연결하거나 배포하지 않았다. 전체 ZIP은 내부 팀 전달용으로, 공개 저장소에 일괄 업로드하지 않는다.

최신 웹 검증: `validation/WHITE_BLOCKS_WEB_CORE_RESULTS.txt`, `validation/WHITE_BLOCKS_WEB_BROWSER_RESULTS.txt`, `validation/MEDIA_CURATION_RESULTS.txt`. 갤러리 정리 외 활성 펌웨어 파일은 이전 White & Blocks 마스터와 바이트 동일하다.
