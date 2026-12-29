# RFID 기반 의료기기 사용 권한 및 출입 관리 시스템

의료기기 사용 권한을 RFID로 구분하고, ESP32에서 사용 상태를 처리해 MQTT와 대시보드로 모니터링하는 **교육용 팀 프로젝트**이다. 실제 의료기기나 출입문에 연결하지 않고 LED로 인증 결과를 표현한다.

## 주요 기능

- 등록 RFID 카드 확인 및 미등록 카드 차단
- 초록/빨간 LED를 통한 사용·차단 상태 표시
- 종료 버튼 입력 시 사용 시간(초) 계산
- MQTT 기반 인증 이벤트, 상태 및 관리자 명령 송수신
- Node-RED를 이용한 현재 사용자·기기 상태 확인
- InfluxDB 접근 이력 저장 및 Grafana 시각화(최종 보고서 기준)

## 아키텍처

```mermaid
flowchart TD
    RFID["RFID 태그"] --> ESP["ESP32"]
    BTN["종료 버튼"] --> ESP
    ESP --> LED["녹색 / 적색 LED"]
    ESP <-->|"MQTT · Wi-Fi"| MQ["Mosquitto"]
    MQ <--> NR["Node-RED"]
    NR --> UI["사용자 · 기기 상태"]
    NR --> DB["InfluxDB"]
    DB --> G["Grafana"]
```

## 하드웨어 구성

ESP32, RC522 모듈, RFID 태그 2개, LED 2개, 220Ω 저항 2개, 버튼 1개, 브레드보드와 점퍼선.

| 장치 | 신호 | ESP32 |
| --- | --- | --- |
| RC522 | SDA(SS) | GPIO5 |
| RC522 | SCK | GPIO18 |
| RC522 | MOSI | GPIO23 |
| RC522 | MISO | GPIO19 |
| RC522 | RST | GPIO22 |
| RC522 | VCC / GND | 3.3V / GND |
| RC522 | IRQ | 미연결 |
| 초록 LED | 출력 | GPIO16 → 220Ω → LED → GND |
| 빨강 LED | 출력 | GPIO17 → 220Ω → LED → GND |
| 종료 버튼 | 입력 | GPIO4 → 버튼 → GND (`INPUT_PULLUP`) |

## 동작 흐름

1. ESP32 초기화, RFID SPI 버스 및 LED/버튼 설정, Wi-Fi·MQTT 연결.
2. RFID 카드 UID를 읽어 대문자 16진수 문자열로 변환.
3. 등록 카드이며 사용 중이 아니고 관리자 차단이 해제된 상태이면 사용 시작.
4. 인증 결과 및 상태를 JSON으로 발행. 사용 중에는 초록 LED가 켜지고, 거부 이벤트 발생 시 빨간 LED가 짧게 점등한다.
5. 종료 버튼의 HIGH→LOW 변화를 감지해 `millis()`의 차이로 사용 시간을 계산하고 사용 상태를 종료.
6. 관리자 `LOCK` 명령은 신규 사용만 제한한다. 기존 사용을 강제로 종료하지 않는다.

## MQTT 메시지 규격

| 토픽 | 방향 | 내용 |
| --- | --- | --- |
| `medical/device01/auth` | ESP32 → Broker | 카드 인증 이벤트 |
| `medical/device01/status` | ESP32 → Broker | 연결, 종료, 관리자 상태 |
| `medical/device01/control` | Broker → ESP32 | `LOCK`, `UNLOCK` |

예시 JSON (가상 UID):

```json
{
  "device": "device01",
  "uid": "A1B2C3D4",
  "user": "User A",
  "result": "success",
  "status": "in_use",
  "locked": false,
  "duration": 0
}
```

`result`: success(허용), failure(미등록), blocked(관리자 제한), busy(이미 사용 중), end(사용 종료), connected(연결), locked/unlocked(관리자 명령 결과).
`status`: idle(대기), in_use(사용 중), locked(차단).
`duration`: 사용 종료 시 사용 시간(초).

## 실행 방법

1. Arduino IDE에서 ESP32 보드를 설정한다.
2. 라이브러리 관리자에서 PubSubClient, ArduinoJson(7.x), MFRC522를 설치한다. WiFi/SPI는 ESP32 코어를 사용한다.
3. `firmware/medical_access/config.example.h`를 같은 폴더에 `config.h`로 복사하고 Wi-Fi 접속 정보, 로컬 MQTT 브로커 호스트, 실습용 등록 태그 UID를 입력한다.
4. 위 결선표대로 연결하고 [medical_access.ino](firmware/medical_access/medical_access.ino)를 Arduino IDE에서 열어 업로드한다.
5. 실습용 PC에서 Mosquitto를 실행한다. ESP32와 PC가 같은 네트워크에서 통신 가능한지 확인한다. MQTT 포트는 1883이다.
6. [Node-RED 구성 안내](node-red/README.md)에 따라 MQTT 입출력과 상태 위젯을 연결한다.
7. 시리얼 모니터를 115200 bps로 열어 메시지와 동작을 확인하고 [검증 목록](docs/verification.md)으로 테스트한다.

## 구현 범위 및 한계

최종 결과보고서의 ESP32 소스와 Node-RED 상태 함수는 공개용 설정으로 분리하여 정리했다. 보고서에 구현 완료로 기록된 InfluxDB/Grafana의 실제 최종 설정과 화면 파일은 포함하지 않았다. 하드웨어 재시험 및 새 빌드는 이번 저장소 정리 작업에서 수행하지 않았다.

카드 UID 비교는 위조·복제 방지 인증이 아니며 이 펌웨어는 통신 장애 시 상태 이벤트 누락 가능성, 평문 MQTT, 단순 단일 사용자 관리 등의 제약이 있다. 실제 의료기기·출입통제에는 사용할 수 없다. TLS, 브로커 인증, 안전한 권한 검증, 장애 처리 및 신뢰성 시험은 후속 과제이다.
