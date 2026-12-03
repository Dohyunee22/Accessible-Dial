# Accessible Dial

ESP32-S3 회전 입력 및 ESP32 조명 출력의 양방향 IoT 인터페이스. 밝기 명령은 0~100 정수(기본 1% 단위)이며, 수신부가 적용한 설정을 MQTT로 반환한다. 실제 센서·LCD 입력과 USB 모의 입력을 구분한다.

## 1. 구성 및 범위

| 구성 | 사양 및 역할 |
|---|---|
| Sender_v3 | ESP32-S3, AS5600 절대각 입력, GC9A01 LCD, MQTT 명령·상태 확인 |
| Receiver_v5 | Kepler-ESP A / ESP32-WROOM, RGB LED PWM, 9×8 Matrix, 부저, MQTT 수신·상태 발행 |
| Node-RED | `Receiver_v5/node_red_flow.json` (웹 UI) 또는 `node_red_lab_dashboard.json` (실습 Dashboard 포함) 중 하나 |
| tools | `measure_mqtt.py` (PC→수신부 ACK/RTT), `review_events.py` (시리얼 로그 분류) |
| tests | C++ 호스트 시험, Node-RED 함수 시험, Python 측정 로직 및 프로토콜 정적 검사 |

최신 첨부 햅틱 계획서(9) 3쪽을 송신부 사양 기준으로 사용한다. 초기 Accessible Dial 계획서의 MT6701/DRV8313 및 5단계 제어를 현재 기본 사양으로 사용하지 않는다. 수신부 GPIO는 보고서에서 확정되지 않아 기존 Kepler 설정을 유지한다. MS8313·2804 BLDC의 구동, FOC, 자동 보정 및 물리적 햅틱은 미구현이다. 모터·드라이버·외부 모터 전원이 분리된 독립 저전압 구성만 본 코드 검증 범위에 포함한다. 실제 부품의 정격 및 안전 검증은 실험 담당자에게 의뢰한다.

### 제어 기준
- 기본 `continuous`: 1% 단위, 상대 회전 360°당 100% 변화. `profile10`, `profile25`: 조명 10%/25% 단위의 논리 조작 모드. 물리적 클릭감이 아니다.
- 범위 0~100, 포화 시 불필요한 회전 누적 억제, 0/360 경계 보정(샘플 간 실제 이동 180° 미만 전제).
- 일반 변경은 적용 이후 짧은 확인음(150ms 간격 제한, 기존 패턴 재생 중 생략). 0%와 100%의 음높이를 구분한다. 수신부 `?`는 기존 상대 음높이, `exact`는 현재 0~100의 Morse 숫자 리듬을 재생한다. 송신부 `confirm`은 확인된 적용값을 기준으로 원격 readback을 요청한다. 학습이 필요한 부호이며 음성 안내 또는 접근성 입증은 아니다. `audio off`는 일반 변경음을 끄지만 끝점 및 명시적 확인은 유지한다.
- CdS 상대 ADC 측정 및 조작 프로파일 추천은 선택 기능이며 기본 비활성. 센서의 극성과 임계값 확인 전에는 추천을 활성화하지 않는다. 추천은 사용자 확인 후 반영한다.

## 2. 개발 환경

PlatformIO `espressif32@6.9.0` / Arduino-ESP32 2.x. 직접 라이브러리 버전은 각 `platformio.ini`에 명시한다. 송신부 및 수신부 설정은 각각 `include/config.h`에 있다.

| 프로젝트 | 환경 | 기능 |
|---|---|---|
| Sender_v3 | `esp32s3_sensor_lcd` | 보고서 기준 센서 및 LCD 입력/표시 소스 |
| Sender_v3 | `esp32s3_sensor` | AS5600 읽기 전용 입력 |
| Sender_v3 | `esp32s3`, `esp32dev` | USB 가상 각도 입력 |
| Receiver_v5 | `esp32dev` | 기존 수신부 출력 및 통신 |

실제 보드 모델과 저전압 부품 모듈을 실험 담당자가 확인한 후 환경을 선택한다. `WIFI_SSID`가 빈 문자열이면 USB 시험/모의 모드이다. MQTT 사용 시 양쪽 `config.h`에 같은 실습망 SSID, 브로커 LAN IP 및 인증 정보를 설정한다. 실제 비밀번호는 공유 저장소에 포함하지 않는다.

## 3. USB 진단 명령

| 프로젝트 | 명령 |
|---|---|
| Sender | `0`~`100`, `+`, `-`, `?`, `confirm`, `sync`, `continuous`, `profile10`, `profile25` |
| Sender (가상 각도 모드) | `angle 350`, `angle 8` 등 |
| Sender (선택 기능) | `recommend`, `accept` |
| Receiver | `0`~`100`, `+`, `-`, `?`, `exact`, `audio on`, `audio off`, `scale`, `matrix`, `adc` |

줄 종료 LF 또는 CRLF. `SIM_APPLIED`는 모의 적용이며 실제 수신 ACK가 아니다. 센서 모드에서는 시리얼 가상 각도 입력을 거부한다. `scale`과 `matrix`는 독립 진단용이며 `adc`는 선택 센서 기능에 한정한다.

## 4. MQTT 3.1.1 계약

| Topic | 내용 | Retain |
|---|---|---|
| `home/light/set` | value, seq, source, boot | false |
| `home/light/state` | value, seq, status=applied, source=light, request_source, duty, level, matrix_ok, boot, revision | true |
| `home/light/availability` | online/offline (LWT) | true |
| `home/light/error` | status=rejected, reason, request_source, seq | false |
| `home/light/query` | seq, source | false |
| `home/light/sync` | 조회 응답: value, seq, request_source, status=synced, source=light, boot, revision, duty, level, matrix_ok, applied_seq, applied_source | false |
| `home/light/feedback` | event=endpoint 또는 confirm, value, seq, source, boot | false |
| `accessibledial/state/ambient` | raw, uptime_ms, boot, age_ms (선택 기능) | false |

`value`는 정수 0~100, `seq`/`revision`은 uint32, `source`는 1~23자 ASCII 영문·숫자·밑줄·하이픈. `level`은 기존 상태 수신 코드와의 호환을 위한 가까운 5단계 메타데이터이며 별도의 제어값이 아니다. `boot`는 연결별 8자리 hex 세션 토큰(인증 수단 아님). query의 seq와 applied_seq는 서로 다르다. `state`는 PWM 적용 보고이며 실제 광량이 아니다.

명령/조회 응답의 식별자와 세션, 상태 갱신 순번을 검증한다. 연결 장애나 ACK 시간 초과 후 미확정 명령을 자동 재전송하지 않고 상태를 재조회한다. 동일 상태의 정상 조회 시 누적 회전량을 유지하며 외부 상태 변경 또는 센서 공백 후에는 기준점을 재설정한다. 조작 종료까지 외부 변경을 보류하는 정책은 미구현이다. 통신 단절 중 수신부 USB 제어는 유지되지만 별도 송신부의 원격 명령은 전달되지 않는다.

## 5. Node-RED

개인/실습용 로컬 인증 브로커에 한정한다. 두 Flow 중 하나만 Import하고 이전 버전의 동일 탭은 비활성화한다. Node-RED 브로커 설정에 실제 인증 정보를 지정한다. 웹 UI는 `http://localhost:1880/accessible-dial`, 실습 Dashboard 모듈이 설치된 경우 해당 Flow의 `/ui`도 사용 가능하다. 상태 조회 실패 시 제어를 제한한다. HTTP 페이지 인증 및 운영 환경 TLS/ACL은 별도 검증이 필요하며 외부 인터넷에 노출하지 않는다.

## 6. 검증

macOS/Linux에서 GCC 또는 Clang, Node.js, Python 3가 있는 경우 프로젝트 루트에서 `bash run_checks.sh`를 실행한다. `CXX=clang++ CXXFLAGS='-fsanitize=undefined -fno-sanitize-recover=all' bash run_checks.sh`로 호스트 UBSan 시험을 실행할 수 있다. PlatformIO가 설치된 경우 `bash build_targets.sh`는 컴파일만 수행하며 업로드하지 않는다.

`TEST_PLAN.md`는 실물 시험 계획, `REQUIREMENTS.md`는 요구사항과 구현 범위, `TEST_RESULTS.txt` 및 `TARGET_BUILD_STATUS.txt`는 현재 버전의 실제 검사 결과다.

`tools/measure_mqtt.py`는 `paho-mqtt==2.1.0`을 사용한다. PC→수신부 ACK 및 RTT를 기록하며 실제 송신부 RTT·광량·촉각을 측정하지 않는다. 50회 및 100회 시험의 계획/수행 횟수, 성공률, 성공 응답시간의 중앙값/P95를 구분한다. CSV를 덮어쓰지 않는다. `tools/review_events.py`는 저장된 송신부 EVENT 로그를 오프라인 분류한다.

## 7. 제한

호스트 검증은 실제 ESP32 타깃 컴파일과 실물 검증의 대체가 아니다. 실제 타깃 빌드, 센서·LCD·PWM·Matrix·부저 동작, MQTT 브로커 및 응답시간은 별도 확인 대상이다. PubSubClient 발행 QoS0 및 응용 ACK는 exactly-once를 보증하지 않는다. 연결당 송신자 16개 및 최근 32개/60초 응답 캐시 제한이 있다. 동기식 MQTT API 지연으로 센서 mailbox 샘플이 누락될 수 있으며 이 경우 회전 기준을 재설정한다. 보고서의 16종 물리 햅틱, 별도 팬 제어, 전류/온도 직접 측정 및 실제 사용자 접근성 평가는 미구현 또는 미검증이다. 성능 목표 49/50, 96/100 및 RTT 중앙값 150ms는 측정 결과가 아니다.

설계 원문과 현 구현의 차이 및 이번 변경은 `DESIGN_BASIS.md` 참조.

## 8. 이번 개정의 범위
- 두 Node-RED Flow의 최근 32개/5초 명령 식별 기록으로 중첩 요청의 session_mismatch를 추적한다. 기록 용량 또는 시간 한도 밖 오류는 주기적 fresh query에 의존한다.
- 음향 readback은 요청 당시 값과 수신부 적용값이 일치할 때만 실행하며 중복 명령은 기존 replay 정책으로 억제한다. 음향 전용 요청에는 성공 ACK가 없으며 송신 측 publish 성공은 실제 재생을 증명하지 않는다. 물리 확인 버튼 핀은 추가하지 않았다.
- 불완전 MQTT 계측은 종료 코드 2를 반환한다. 종료 코드 0은 계획된 시행 횟수 완료를 뜻하며 성공률 목표 달성 여부와 다르다.
- 기존 입력 mailbox 및 동기식 통신 구조는 유지했다. 입력 누락이 완전히 제거되었다고 주장하지 않는다.
- 모터 출력이 없는 기존 범위를 유지하며 햅틱 의도는 별도 PC 검토 도구에 구현했다.

## 재검토 개정 (2026-12-02)
- 기본 Dashboard의 `native_cmd`도 가상 노브 및 HTTP 명령과 동일한 최근 요청 기록을 사용한다. retained sync/error 메시지는 실시간 응답으로 인정하지 않으며, 조회 시간 역행·만료·누락된 적용 상태는 제어를 허용하지 않는다.
- 송신부, Node-RED, 측정 도구는 동일 연결 토큰·리비전의 적용값 및 적용 명령 식별자(source/seq)가 모순되는 동기화 응답을 거부한다. 새로운 연결은 별도 상태로 처리한다.
- 측정 도구는 정상적인 거부 응답만 연관시키며, bool/비정상 식별자/retained 오류를 제외하고 조회 publish 반환값을 검사한다.
- 호스트 검사에서 `NDEBUG`와 `PYTHONOPTIMIZE`에 의해 assertion이 무력화되지 않도록 실행 옵션을 보강했다. 상위 폴더 `bash run_all_checks.sh`로 두 프로젝트 및 참조 일치 검사를 연속 수행할 수 있다.
- 이 변경은 모터 구동, 배선, 실제 FOC 제어를 추가하지 않는다. 타깃 빌드 및 실물 검증 미실행.

## 과거 버전 통합 변경
- Lab 2 및 이전 수신부의 내장 터치 입력 중 현재값 확인 기능만 선택적으로 복원했다. `touch` 진단은 읽기만 하며 `TOUCH_CONFIRM_ENABLED`는 기본 false. 보드별 터치 임계값은 실측 확인이 필요하다. 터치 확인은 로컬 실제 적용값의 숫자 리듬을 요청하며 밝기 제어에 영향이 없다.
- 구형 무세션 제어 토픽과 L1~L5 제어는 복원하지 않았다. 25% 논리 프로파일과 0~100 단일 상태가 기준이다.
- 전체 출처, 버전 비교 및 미충족 요구사항은 상위 `INTEGRATION_REPORT.md` 참고.

## 독립 재검토
- 동일 리비전 STATE 충돌 시 송신부·두 Flow에서 재동기화가 필요하도록 보완. 완전히 동일한 반복은 기존대로 무시.
- `build_targets.sh`는 다섯 환경의 컴파일 결과를 각각 기록한다. 실제 장치 업로드 및 모터 동작은 하지 않는다.

## Lab 원문 대조 개정
Lab 3 PDF 10쪽의 밝은 환경 ADC 288~800, 어두운 환경 1900~2400 이상에 따라 선택형 CdS 추천의 기본 극성을 수정했다. 1350은 두 범위 사이의 임시 기준값이며 실제 보정값이 아니다. 기본 비활성을 유지한다. Lab 4의 GPIO2 버튼은 기존 부저 전원과 충돌하므로 복원하지 않는다. 상세 원문 대조 및 증빙 기준은 상위 LAB_SOURCE_AUDIT.md 참조.
