# 각도 입력 재생 도구

기존 각도 인식 코드에서 저장한 데이터를 받아 Accessible Dial의 C++ UI 모델에 재생하는 PC용 도구입니다. 각도 인식과 화면 상태 전환을 따로 확인할 수 있습니다. 실제 보드에 업로드하는 펌웨어나 모터 구동 코드는 아닙니다.

## 실행

Node.js 22, Python 3, wasm32용 clang++, wasm-ld, 호스트 C++ 컴파일러가 필요합니다. 저장소 루트에서:

```bash
cd tools/angle-input-porting
bash test.sh
node replay.cjs samples/synthetic_timer_raw12.csv raw12 normal > result.csv
node replay.cjs samples/synthetic_wrap_degrees.csv degrees normal
```

빌드 파일은 `.build/`에 생성됩니다. `test.sh`는 입력 어댑터, 재생기, 기존 코어 테스트 5종과 합성 CSV 2종의 기대 출력 비교를 실행합니다.

## 로그 형식

CSV 헤더는 `ms,angle,valid`입니다. `ms`는 증가하는 uint32 범위의 상대 밀리초입니다. `raw12`는 0–4095 정수, `degrees`는 0 이상 360 미만의 도 단위 값입니다. 유효한 샘플은 `valid=1`, 실패한 샘플은 `valid=0`으로 기록합니다. 실패한 샘플의 각도는 비워도 됩니다.

```csv
ms,angle,valid
0,350,1
50,25,1
100,340,1
150,,0
200,80,1
```

```bash
node replay.cjs my_angle_log.csv degrees normal > my_result.csv
```

위 예시는 합성 데이터입니다. 다른 해상도는 확인된 단위로 변환해 기록하세요. 방향을 비교하려면 오프라인 재생에서 `reverse` 옵션을 사용할 수 있습니다. 100ms를 초과하는 샘플 간격은 기존 AngleInput 규칙에 따라 기준점을 다시 잡습니다. 중복/역순 시각이나 범위 밖 유효값은 오류로 처리합니다. 타임스탬프 래핑이 있다면 상대 시간으로 변환한 로그를 사용합니다.

## 결과 읽기

| 필드 | 의미 |
|---|---|
| `status` | invalid / baseline / tracking |
| `clicks`, `motion` | 논리 회전 증분과 움직임 판정 |
| `page`, `editing` | UI 페이지 및 편집 상태 |
| `requested_virtual`, `applied_virtual` | 가상 요청값과 확인값 |
| `timer_running`, `stopwatch_running`, `game_phase` | 로컬 서비스 상태 |

`clicks`가 계속 0이면 로그의 단위·시간 간격과 유효성을 확인합니다. 이벤트는 발생하는데 페이지가 유지되면 편집 상태나 타이머/게임의 입력 제한을 확인합니다. 가상 확인값은 물리 출력값이 아닙니다.

## 코드 구성

- `include/angle_port.h`: `AnglePort::Adapter`와 `Event{status, clicks, motion}`. 기존 `AngleInput`과 `DialLogic`을 사용합니다.
- `simulation/replay_bridge.cpp`: 기존 C++ 모델에 기록된 입력을 연결합니다.
- `tests/test_adapter.cpp`, `tests/test_replay.cjs`: 입력 경계 및 상태 전환 시험.
- `samples/`: 합성 로그와 기대 출력.

각도 입력 계약의 검증은 센서 출력 단위, 기록 로그 및 UI 상태 전이를 비교하는 방식으로 수행합니다. 실제 타깃 스케줄링과 물리 통합은 별도의 검증 단계입니다. [기준 SIL 릴리스](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/releases/tag/sil-v1.1.0) · [포팅 CI](../../.github/workflows/angle-input-porting.yml)
