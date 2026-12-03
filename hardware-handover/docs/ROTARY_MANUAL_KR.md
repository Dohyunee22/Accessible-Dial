# 회전 전용 사용자 매뉴얼

## 한 가지 공통 조작 규칙

1. 탐색 상태에서 시계/반시계 회전으로 다음/이전 페이지.
2. 조작 가능한 페이지에서 1.5초 정지하면 메뉴 진입(새 물리 작동이 자동 실행되는 것은 아님).
3. 메뉴에서 회전해 항목 선택. 처음 강조된 항목을 실행할 때에는 다른 항목으로 한 번 움직였다가 되돌아온다.
4. 선택한 상태에서 2초 정지하면 한 번 실행. 회전이 감지되면 정지 타이머 재시작. 메뉴 선택 움직임이 없으면 8초 후 이탈. Light는 조절 중 8초 정지하면 탐색 복귀.
5. Light를 처음 선택하려면 페이지를 이동했다가 Light로 돌아오거나 Guide/System의 Quick Home 이용. 정보 전용 Environment/Sensor는 메뉴 없이 조회한다. Sound Sculpture는 5초 정지하면 종료한다.

화면 탐색과 옵션 이동은 일정한 한 단계씩(연속 메뉴 가속 없음). Light의 1/10/25% 단계와 Dial DNA는 기존 Calm 입력 정책을 따른다. 연결 확인 중 또는 센서 오류에는 메뉴 커밋이 차단된다. 일시적인 회전 누락/쿼리 실패에서는 미완료 동작을 재실행하지 않는다. 10초 주기 건강 확인은 활성 메뉴 중 최대 15초 시점까지 늦출 수 있지만 실제 동작 검증 필요. 별도 버튼·터치·웹·시리얼 쓰기 명령을 사용하지 않는다.

## 전체 16페이지 (물리 탐색 순서)

| 순서 / 페이지 | 메뉴 항목 (영문 LCD 라벨의 의미) | 기능 및 조건 |
|---|---|---|
| 1. Light | 연속 조절 | 0–100% LED PWM 요청/확인, 선택 단계와 DNA |
| 2. Timer | CANCEL / START 5 MIN / START 15 MIN / START 25 MIN / START 45 MIN / RESUME TIMER / RESET TIMER | 초 단위 카운트다운, 실행 중 화면 유지, 좌우 회전 종료, 남은 시간 보존 및 재개, 정상 완료 표시. |
| 3. Stopwatch | CANCEL / START / RESUME / RESET STOPWATCH | 초 단위 경과시간, 양방향 회전 종료, 경과시간 유지, 이어서 시작 및 초기화. 기존 99분 제한. |
| 4. Activity | CANCEL / CLEAR SESSION / FOCUS 5 MIN / FOCUS 25 MIN / STOP FOCUS / FOCUS STATUS / FOCUS 15 MIN / FOCUS 45 MIN / STOPWATCH TOGGLE / STOPWATCH STATUS / RESET STOPWATCH / PAUSE RESUME FOCUS | 타이머, 일시정지·재개, 스톱워치 누적/정지/초기화. LCD와 매트릭스는 분 단위. 연결 장애 중 타이머 내부 시간은 계속 지나지만 일반 조작은 재동기화까지 제한. |
| 5. Blocks | CANCEL / START GAME | 6×12 보드, 7종 블록, 좌우 이동, 회전 후 650ms 정지하면 한 번 회전, 자동 낙하·줄 제거·점수. 8초 무조작 또는 센서 오류 시 종료. 결과 화면에서 700ms 정지 후 새 회전으로 탐색 복귀. |
| 6. Environment | 읽기 전용 | 신선한 상대 ADC 및 분류. 없으면 NO FRESH DATA. |
| 7. Control | STEP 1% / STEP 10% / STEP 25% / TOGGLE DIAL DNA / DIAL DNA STATUS / CANCEL | 조절 감도. DNA는 1% 모드에서만 최대 2배로 제한. |
| 8. Suggestion | CANCEL / APPLY SUGGESTION / TEACH CURRENT / PREVIEW PREFERENCE / APPLY PREFERENCE / CLEAR PREFERENCES | 실제 환경의 밝기/어둠 분류 및 사용자가 직접 학습한 값. PREVIEW 후 같은 메뉴에서 명시적으로 APPLY PREFERENCE로 회전·정지해야 적용. 미리보기 30초 또는 환경 변경 시 무효. |
| 9. Network | CANCEL / REFRESH LINK | 상태 확인/명시적 재동기화(정상 연결 중). 장애 복구는 자동. |
| 10. Accessibility | AUDIO READBACK / WHITE THEME / DARK THEME / HIGH CONTRAST / TOGGLE LARGE / TOGGLE AUTO HOME / TOGGLE IDLE / SAVE SETTINGS / TOGGLE QUIET / CANCEL / TOGGLE AUDIO | 읽기, 테마, 접근성, 정숙, 음향 요청 설정. 저장은 기존 NVS 지원 필드만. |
| 11. Guide | CANCEL / AUDIO READBACK / SECRET MELODY / SOUND SCULPTURE / SIGNATURE PREVIEW / QUICK HOME | 8음계, 시그니처 송어, 23.9초 기존 오리지널 멜로디, 홈. 버저 초기화 보고가 없거나 음향 off인 경우 해당 재생 요청 거절. |
| 12. Favorites | APPLY PRESET 1–3 / STORE PRESET 1–3 / RELAX 25% / READ 65% / WORK 85% / STORE CAPSULE 1 / RESTORE CAPSULE 1 / STORE CAPSULE 2 / RESTORE CAPSULE 2 / RECALL LAST STATE / CANCEL | 프리셋 3개, 장면 3개, 세션 프로필 2개, 이전 확인 상태 복원. Capsule에는 밝기 외 테마/감도/글자/절전/정숙/음향/프리셋 및 선택적 ADC 메타데이터 포함. 조명 값 변경 시 일치한 ACK 이후 로컬 설정 반영. |
| 13. Trend | CANCEL / CLEAR SESSION / AMBIENT RHYTHM / COMPARE CAPSULE 1 / COMPARE CAPSULE 2 | 원래 그래프 및 실제 ADC 범위/저장 환경과 비교. 미확인 샘플이면 차단. |
| 14. Performance | CANCEL / CLEAR SESSION / INTERACTION RHYTHM | UI settle 관측/조작 통계. 실제 MQTT RTT나 모터 제어 주기를 뜻하지 않는다. |
| 15. Sensor | 읽기 전용 | AS5600 진단 상태. |
| 16. System | CANCEL / SAVE SETTINGS / RESTORE DEFAULTS / TOGGLE IDLE / TOGGLE AUTO HOME / TOGGLE AMBIENT ALERT / AMBIENT ALERT STATUS / QUICK HOME / MATRIX STATUS / AUDIO STATUS | 시스템 설정, 환경 알림, 홈, 신규 수신부 상태 확인. 조도 비활성 시 AMBIENT UNAVAILABLE. |

총 89개 라벨: Light 1 + 나머지 88개 메뉴 경로. 상태 조회와 취소를 포함한 수이며, 별개의 89개 앱이라는 뜻은 아니다. 기존 15개 매트릭스 모드는 해당 기능의 보조 출력으로 자동 선택되며 독립적인 제어 메뉴가 아니다. LCD/매트릭스가 동일한 논리값을 참조하되 네트워크/표시 갱신 시간의 차이는 실물에서 검증해야 한다.

## 실행 중 화면 유지

`TURN L/R TO STOP` 안내를 항상 표시. 유효한 좌우 회전 클릭 중 어느 방향이든 한 번 받아 시간 도구만 종료한다. Timer는 남은 시간, Stopwatch는 경과 시간을 `STOPPED`로 유지하고 Timer 자연 종료는 `00:00 / COMPLETE` 유지. 마지막 회전 클릭 후 700ms 이상 정지한 뒤 다음 회전으로 기능 탐색을 재개한다. 측정 중 홈/절전 전환 및 다른 기능 메뉴 커밋을 차단한다. 기존 Activity의 시간 도구 시작도 독립 화면으로 이동한다. Timer와 Stopwatch는 동시 실행하지 않는다. 재개하려면 다음/이전 화면으로 이동한 뒤 시간 화면으로 돌아와 메뉴에서 재개 항목을 선택한다. 링크 장애에도 로컬 시간은 계속 표시되며 실제 센서 오류 시에는 회전이 차단된다. 재부팅하면 초기화된다. Matrix는 남은 분(올림) 또는 경과 분(내림)을 숫자로 보인다.

## 저장·음향의 한계

기존 설정 저장 포맷과 프리셋은 보존. Capsule, Recall, 환경 선호값, DNA/Quiet/Audio의 신규 세션 상태와 시간 서비스는 RAM 기반이라 재부팅 후 유지된다고 가정하지 않는다. 버저 음향은 단음 주파수/시간 제어이며 음성 합성이나 브랜드 MP4의 음악을 재생하는 장치가 아니다. Quiet는 일반 탐색/밝기음을 줄이며 완전 음소거는 Audio off 요청에 따른다. 수신부 정책은 3초 lease이며 유실 시 기본 Normal로 복귀하므로 영구 음소거 보장은 아니다. 재생 전달은 best-effort로 실제 소리 발생은 검증하지 않았다.

## White & Blocks 추가 규칙

- 부팅은 White 테마. 설정 메뉴에서 Dark 또는 High Contrast로 바꿀 수 있으나 다음 부팅에서는 White로 돌아온다.
- Blocks 실행 중 화면 고정, 자동 홈/절전 차단. 다른 기능의 명령을 보내지 않는다. 타이머·스톱워치가 동작하는 동안 게임을 시작할 수 없다.
- 회전 1회 입력은 좌우 한 칸 이동으로 제한한다. 마지막 움직임 후 650ms 정지하면 블록 회전이 한 번 발생하고, 새 이동 전에는 반복하지 않는다.
- 8초 무조작 종료. GAME OVER 또는 SESSION ENDED / SENSOR CHECK 결과가 유지된다. 센서와 연결 상태가 정상인 경우 700ms 이상 정지 후 회전하여 탐색을 재개한다.
- 게임은 LCD 로컬 기능이며, Receiver에는 기존 매트릭스 상태 피드백만 전송한다. 실제 LCD/다이얼에서의 감도와 글자 가독성은 검증 필요.

## 웹 시연 전용
왼쪽 바로가기 및 좌우 버튼을 기본 활성화한다. 동일한 가상 상태를 조작하며 실제 장치와 연결되지 않는다. 시간 도구 및 게임 실행/결과 화면에서 다른 기능의 바로가기는 차단된다. 물리 다이얼 조작 규칙은 바뀌지 않는다.
