# 코드 책임과 인수인계 경계

## 단일 기능 기준

| 모듈 | 책임 |
|---|---|
| `Sender_v3/include/report_hardware.h`, `angle_input.h`, `sample_guard.h` | 기존 센서·LCD 사양과 입력 검증 |
| `Sender_v3/include/calm_input.h`, `dial_logic.h` | 기존 회전 입력 정규화와 밝기 단계 |
| `Sender_v3/include/rotary_ui.h` | 페이지, 메뉴, 회전/정지 상태 머신 및 의미 인텐트 |
| `Sender_v3/include/adaptive_session.h`, `context_services.h`, `studio_services.h` | 시간, 환경 알림, 개인화, Capsule, Recall, DNA, Sculpture |
| `Sender_v3/include/white_ui_core.h`, `white_ui_view.h`, `white_ui_render.h` | 상태 투영과 시각 표현. 렌더러 변경 금지 원칙. View 보완으로 공통 의미값 반영. |
| `Sender_v3/src/main.cpp` | 센서/표시 큐, 실제 Sender 상태, MQTT 송수신/적용 확인, 로컬 기능 처리 |
| `Receiver_v5/src/main.cpp` | 기존 LED PWM, 수신부 검증, 실제 적용 보고, 매트릭스/버저 스케줄러 |
| 양측 `rotary_wire.h`, `sonic_wire.h`, `quiet_policy.h` | 동일한 통신 ID와 정책. 임의 수정/재번호 금지. |
| `Receiver_v5/include/matrix_extended.h`, `matrix_frame.h`, `sonic_audio.h`, `audio_feedback.h` | 기존 시각·음향 패턴(원본 그대로). |

## 신규 상태 관측 규약 (읽기 전용, 제어 명령 아님)

`Sender_v3/include/handover_state.h`의 `Handover::Observation`은 UI 및 통신 상태의 복사 가능한 논리 데이터이다. 루프 종료 시 생성하고 동일 Sender 루프에서 `?` 읽기 전용 진단 시 확인할 수 있다. `lastObservation`은 스레드 안전 메일박스나 실시간 제어 인터페이스가 아니다. 별도 태스크에서 직접 참조하도록 설계되지 않았다. 보고서의 실시간 햅틱 태스크는 이 코드에서 구현하지 않았다.

| 필드 | 의미 |
|---|---|
| `producedAt` | 상태 생성 시각(밀리초, 관측 신선도 판단용) |
| `page` | 기존 WhiteUI Page ID. 화면 순서는 rotary_ui의 order 배열과 별도 |
| `mode` | 0 browse, 1 option, 2 brightness edit, 3 armed(진입 대기). Sound Sculpture는 별도 내부 상태이며 별도 모터 모드 아님 |
| `option / options` | 메뉴의 현재 선택 인덱스와 개수(미선택 -1) |
| `desired / applied / step` | 요청값 / 수신 보고값 / 논리 증감 간격 |
| `live / sensorHealthy / pending / simulation` | 연결/센서/요청/모의 상태의 논리 표시 |
| `available`, `current()` | 진단 데이터 유효성 및 200ms 관측 유효기간. 모터 전원 또는 구동 허용 신호가 절대 아님 |

기존 `feedback()`의 `VALUE_CHANGED`, `ENDPOINT`, `ACK_APPLIED`, `SIM_APPLIED`, `SYNCED`, 센서/오류 로그는 의미 확인용. `ACK_APPLIED`는 일치한 Receiver PWM 적용 보고, `ENDPOINT`는 논리 범위, `SIM_APPLIED`는 모의 상태이다. 이벤트 로그만으로 물리적 안전, 토크, 반발 또는 실제 촉각을 판단하지 않는다.

조원의 후속 작업은 독립적으로 검증된 햅틱 담당 코드의 책임이다. UI 논리 및 네트워크 상태와 물리 구동 안전 검증을 혼동하지 않는다. 이번 패키지는 FOC·모터 출력·드라이버 초기화·전기 보정·구동 인터록·출력값 설정을 추가하지 않는다. 모터 관련 안전과 통합 승인 여부는 지도자와 담당자가 판단해야 한다.

## 통신 규약과 오류 경계

- SET 요청/STATE 확인 및 QUERY/SYNC 재동기화. 기존 `boot`, `revision`, `request_source`, `seq`, `duty` 검증 보존.
- Receiver의 부가 `matrix_ok`, `audio_ok`, `ambient_enabled`는 상태 초기화/설정 보고. 유효 bool이 누락되면 새 출력 능력을 UNKNOWN으로 다룬다. 이전 프로파일과의 혼합은 이번 검증 대상이 아님.
- Receiver의 rotary owner/세션 및 sequence 검사는 기존 응용 수준 권한 구분이지 인증이 아니다. 브로커 접근 권한이 실제로 설정되었는지 미검증. 외부 쓰기 제어를 추가하지 않는다.
- PubSubClient 기존 발행은 QoS 0이며 Receiver 구독 QoS 1 요청을 쓴다. 계획서의 전 구간 QoS 1 보장은 구현되었다고 주장하지 않는다. 매트릭스/음향에는 적용 ACK가 별도로 없으며 lease/priority로 상태 회복을 지원한다.
- 복원 중 새로운 기능 커밋을 차단. SET 발행 후 연결이 끊기면 Receiver가 실제로 설정했을 수도 있다. 이 경우 로컬 프로필 변경을 보류하고 재동기화하며 자동 반대 명령을 보내지 않는다.
- 2.5초 명령 확인 제한/매트릭스 lease, 3초 프로필 복원 제한 및 음향 정책 lease는 기존 설정 유지. 최종 타이밍은 물리 검증 대상.

## Persistent Time Edition

`Sender_v3/include/time_session.h`는 타이머/스톱워치의 순수 로컬 상태·표시·회전 소비 규칙이다. 기존 Focus/Stopwatch 서비스를 재사용하고 원래 13개의 Page ID를 유지하며 Timer=13, Stopwatch=14를 추가한다. Sender 기본 프로파일 `esp32s3_rotary_time`은 기존 handover를 확장한다. Receiver 및 물리 제어 코드는 변경하지 않았다. 실행/결과 화면을 잠그는 `Model::timeLocked`는 UI 상태일 뿐 전기적 제어나 안전 승인 신호가 아니다. 시간 도구만 표시하며 밝기/네트워크 제어 경로에 새 요청을 생성하지 않는다.

## White & Blocks (최신 Sender)

기본 환경 `esp32s3_rotary_blocks`는 `esp32s3_rotary_time`을 확장한다. BlocksGame=15를 추가하며 기존 0–14 페이지 ID를 유지한다. `block_game.h`는 6×12 배열 기반의 값 타입, 일곱 블록 및 회전·충돌·낙하·줄 제거와 종료 규칙을 관리한다. GPIO, MQTT, 동적 할당, 모터 출력 API가 없다. `white_ui_render.h`는 전용 증분 LCD 렌더러를 제공한다. 게임 입력은 일반 회전 상태 머신에 전달하기 전에 소비된다. 매트릭스에는 기존 mode 2로 줄 수를 표시하며 기존 오류/미확정 출력 우선순위를 유지한다. 수신부 소스 및 프로토콜은 그대로이다. 실제 타깃 컴파일과 물리 LCD 및 통신 동작은 검증 필요.
