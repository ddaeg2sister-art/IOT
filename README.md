# IoT 시스템제어 실습 & 프로젝트

2026학년도 2학기 의료IT공학과 IoT 시스템제어(2학년) 실습 및 팀 프로젝트 기록입니다. ESP32의 센서·액추에이터 제어에서 시작해 유·무선 통신, 클라우드 연동, MQTT 기반 모니터링과 최종 RFID 인증 시스템까지 학습했습니다.

## 대표 프로젝트 | RFID 기반 의료기기 사용 권한 및 출입 관리

**ESP32와 RFID를 활용한 의료기기 사용 권한 관리 교육용 모형**으로, 등록된 카드에 한해 사용을 허용하고 원격에서 사용 상태 및 접근 이력을 확인하도록 구성했습니다. 실제 의료기기나 출입문을 제어하는 시스템은 아닙니다.

| 구분 | 내용 |
| --- | --- |
| 개발 기간 | 2026년 12월 팀 설계 실습 |
| 핵심 기술 | ESP32, C++ (Arduino), MFRC522, SPI, MQTT, Mosquitto |
| 모니터링 | Node-RED Dashboard, InfluxDB, Grafana |
| 담당 역할 | Arduino 프로그램 작성·수정, RFID 인증, MQTT 연동, Node-RED 대시보드 구현 및 오류 해결 |

```mermaid
flowchart LR
    A["RFID 카드 · 종료 버튼"] --> B["ESP32"]
    B --> C["허용/거부 LED"]
    B <-->|"Wi-Fi · MQTT"| D["Mosquitto"]
    D <--> E["Node-RED"]
    E --> F["Dashboard"]
    E --> G["InfluxDB"]
    G --> H["Grafana"]
```

- [프로젝트 상세 설명 및 실행 방법](projects/medical-access/README.md)
- [ESP32 펌웨어](projects/medical-access/firmware/medical_access/medical_access.ino)
- [Node-RED 상태 처리 함수](projects/medical-access/node-red/status-function.js)
- [설계 검증 및 트러블슈팅](projects/medical-access/docs/verification.md)

## 실습 기록

| 실습 | 내용 | 자료 |
| --- | --- | --- |
| 1주차 | Arduino IDE, GPIO, LED, 버튼, 조도 센서, 시리얼 통신 | [기록](labs/README.md#1주차--esp32-개발-환경과-디지털-입출력) |
| 아날로그 출력 | PWM LED 밝기와 부저 제어 | [기존 코드](project_main.ino) |
| 6주차 | I²C, SPI, UART, LCD, 초음파, RFID | [기록](labs/README.md#6주차--유선통신) |
| 7주차 | Wi-Fi, Firebase Realtime Database, 원격 LED 제어 | [기록](labs/README.md#7주차--wi-fi--firebase) |
| 9–10장 | MQTT 발행·구독, Node-RED 대시보드, 자동·수동 제어, 히스테리시스 | [기록](labs/README.md#9-10장--mqtt와-node-red) |
| 시계열 모니터링 | InfluxDB, Grafana | [기록](labs/README.md#시계열-모니터링) |
| 15주차 | RFID 기반 의료기기 사용 권한 관리 | [프로젝트](projects/medical-access/README.md) |

## 저장소 구성

```text
IOT/
├── README.md
├── project_main.ino           # 기존 PWM/부저 실습 코드 (원본 유지)
├── labs/
│   └── README.md              # 실습 요약 및 수행 결과
└── projects/
    └── medical-access/
        ├── README.md          # 설계, 결선, 메시지 규격, 재현 방법
        ├── firmware/
        │   └── medical_access/
        │       ├── medical_access.ino
        │       └── config.example.h
        ├── node-red/
        │   ├── status-function.js
        │   └── README.md
        └── docs/
            └── verification.md
```

## 기록 범위 및 보안

최종 설계 펌웨어와 Node-RED 함수는 15주차 최종 결과보고서 부록에서 정리했습니다. 실습 원본 코드와 결과 사진이 확인되지 않은 항목은 보고서 내용 중심으로 기록했으며, 미수행·미검증 실험을 별도로 표시했습니다. InfluxDB/Grafana 최종 결과는 보고서 기록이며 실제 설정 파일은 포함되지 않습니다.

공개 저장소이므로 학번·팀원 정보·Wi-Fi 비밀번호·실제 브로커 주소·실제 RFID UID는 제외했습니다. 개인 환경 설정은 예제 파일을 복사해 별도로 작성합니다.
