# 인수인계 안내

현재 작업 기준은 이 폴더의 `firmware/AccessibleDial/`입니다. 루트 `firmware/`와 `web/`은 이전 버전입니다. 웹 시뮬레이터와 실제 펌웨어는 구분해서 사용합니다.

| 프로젝트 | 경로 | 대상 환경 |
|---|---|---|
| Sender | `firmware/AccessibleDial/Sender_v3` | `esp32s3_rotary_blocks` |
| Receiver | `firmware/AccessibleDial/Receiver_v5` | `esp32dev_rotary_handover` |

## 확인 순서

1. [하드웨어 범위](docs/HARDWARE_AND_SCOPE_KR.md): 보고서와 소스의 차이.
2. [회전 조작 매뉴얼](docs/ROTARY_MANUAL_KR.md): 전체 메뉴 및 시간 도구, Blocks.
3. [상태 계약](docs/HANDOFF_CONTRACT_KR.md): 요청값, 확인값, 진단 상태.
4. [검증 항목](docs/ACCEPTANCE_KR.md): 실물 확인이 필요한 항목.
5. [각도 로그 재생](../tools/angle-input-porting/README.md): 기존 각도 인식 결과와 UI 모델의 오프라인 비교.

## PC에서 확인

`bash check_host.sh`는 호스트 C++ 시험을 실행합니다. g++, Python 3, Node.js가 필요합니다. `compile_only.sh`는 기존 타깃 컴파일 전용 스크립트입니다. 업로드 및 물리 장치 구동은 별도 검증 범위입니다.

[웹 시뮬레이터](web/white-studio-minimal/README.md)에서는 White 부팅, 16페이지, Timer/Stopwatch, Blocks, 가상 요청/확인을 볼 수 있습니다. 실제 MQTT나 센서에 접속하지 않습니다. 현재 사용 범위와 과거 결과는 [검증 기록](../docs/portfolio/VERIFICATION.md)을 참고하세요.

SIL 및 호스트 검증으로 소프트웨어 기준선을 확립합니다. 실제 장치 통합과 물리 출력 검증은 지도하에 별도 승인 단계로 진행합니다. 이전 Node-RED 쓰기 흐름은 역사적 자료이며, 현재 후보의 모니터는 읽기 전용입니다. 원래 배포본의 체크섬과 과거 검증 로그는 그대로 보존합니다.
