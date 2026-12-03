# 요구사항 대응표

기준: 최신 「2조햅틱디바이스(8).pdf」 2~9쪽, 초기 Accessible Dial 계획서, 기존 송수신 프로젝트. 현재 기본 제어값은 0~100 정수이며 초기 5단계 제어와 구분한다.

| ID | 요구사항 | 구현 위치 | 검증 범위 |
|---|---|---|---|
| FR01 | AS5600 각도 및 자석 상태 | Sender `report_hardware.h`, `angle_input.h`, `sample_guard.h`, `main.cpp` | 순수 함수 시험; 실물 미검증 |
| FR02 | 1% 밝기 조절, 경계 및 상대 회전 | Sender `dial_logic.h` | 호스트 시험 |
| FR03 | 논리 프로파일 1/10/25% | Sender `dial_logic.h` | 호스트 시험; 물리 클릭 아님 |
| FR04 | 요청/적용값 및 센서 상태 표시 | Sender `interface_state.h`, `main.cpp` | 상태 함수 시험; LCD 미검증 |
| FR05 | MQTT 양방향 동기화 및 복구 | Sender/Receiver `main.cpp`, `state_contract.h`, `session_guard.h`, `replay.h` | 정적/단위 검증; 브로커 미검증 |
| FR06 | LED PWM·Matrix·부저 | Receiver `logic.h`, `matrix_frame.h`, `main.cpp` | PWM/Matrix 논리 시험; 실제 출력 미검증 |
| FR07 | Node-RED 원격 제어 | Receiver 두 JSON Flow | JS 함수 및 그래프 시험; 런타임 미검증 |
| FR08 | 선택형 조도 정보·추천 | Sender `interface_state.h`, 양측 `main.cpp` | 호스트 시험; 기본 비활성 |
| FR09 | 로그와 성능 측정 | `tools/` | Python 로직 시험; 실측 미실행 |
| FR10 | 실제 BLDC·FOC·자동 보정·물리 햅틱 | 범위 밖 | 미구현, 실험 담당자 별도 검증 필요 |
| FR11 | 조작 완료 후 외부 상태 반영·팬 제어 | 범위 밖 | 미구현 |
| FR12 | 적용 변경음, 서로 다른 끝점음, 숫자 리듬 readback | Receiver `audio_feedback.h`, `main.cpp`; Sender `confirm` | 101개 부호·101×101 값 일치·시간 경계 호스트 시험, 실물 미검증 |
| FR13 | 중첩 Node-RED 요청 오류 상관관계 | 두 Flow 및 `test_flow.js` | JS 호스트 시험, 런타임 미검증 |
| FR14 | 불완전 계측의 실패 종료 코드 | `tools/measure_mqtt.py` | Python 호스트 시험 |
| FR15 | 추상 햅틱 피드백 의도 및 장애 우선순위 | 별도 `AccessibleDial_Haptic_Review` | PC 가상 상태 시험; 물리 구동 아님 |

## 정리 변경
- 사용하지 않던 구형 5단계 MQTT 명령·상태 토픽 경로, USB L1~L5 프리셋, 터치 입력 및 관련 설정 제거. 상태 메시지의 level 필드는 기존 계약 유지용으로 보존.
- 1/10/25% 조작 모드, 선택 조도 기능, USB 진단, 세션/순번 검증, 오류 처리, 두 Node-RED Flow 및 성능 측정 유지.
- 기존 개정 문서 5종 및 과거 결과 텍스트는 현재 배포본에서 제외. 현재 README, 요구사항, 시험 계획 및 이번 실행 결과로 통합. 과거 ZIP 원본은 변경하지 않음.
- 오프라인 로그 도구 이름을 실제 역할에 맞게 변경. 코드에 다른 프로젝트의 알고리즘/라이브러리는 추가하지 않음.

## 재검토 개정 추적
| ID | 요구사항 | 검증 근거 |
|---|---|---|
| FR16 | native/virtual/HTTP 요청의 거부 상관관계 일치 | `Receiver_v5/tests/test_flow.js` 회귀 검증 |
| FR17 | retained 조회/오류 응답, 시간 역행, 상태 누락 거부 | 양쪽 Flow JS 호스트 검증 |
| FR18 | 같은 세션·리비전의 적용값 및 적용 명령 일치 | `Sender_v3/tests/test_state_contract.cpp`, `tests/test_measure.py`, Flow JS 검증 |
| FR19 | 거부 응답의 식별자/형식 및 조회 publish 검사 | 측정 도구 순수 함수 검사, 실제 브로커 미검증 |
| FR20 | 진단 이벤트 분류 및 assertion 활성화 | `tests/test_review_events.py`, 검사 스크립트 |

| ID | 추가 요구사항 | 구현 및 검증 |
|---|---|---|
| FR21 | 선택형 내장 터치로 현재 적용값 확인, 밝기 변경 없음 | `touch_confirm.h`, `test_touch_confirm.cpp`, 수신부 main.cpp; 호스트 검증, 실물 미검증, 기본 비활성 |

| FR22 | 동일 리비전 STATE의 값/명령 식별자 충돌 시 재동기화 | 두 Flow 회귀 시험, 송신부 helper 단위 및 연결 정적 검사 |
| FR23 | 선택형 CdS 추천의 실제 센서 극성 검증 및 기본 비활성 | `Sender_v3/include/config.h`, `test_interface_state.cpp`; Lab 3 과거 ADC 값으로 호스트 검증, 실물 보정 미수행 |
