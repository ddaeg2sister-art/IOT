# IoT 시스템제어 실습 기록

1·6·7주차 및 10장 실험보고서와 15주차 최종 결과보고서를 바탕으로 정리한 학습 기록입니다. 사진으로만 남은 코드와 원본 설정은 복원하지 않았습니다. 실제 결과가 확인되지 않은 부분은 구분하여 작성했습니다.

## 1주차 — ESP32 개발 환경과 디지털 입출력

- Arduino IDE 및 ESP32 개발 환경 구성, GitHub를 활용한 변경 이력 관리
- LED 1초 간격 점멸 및 두 LED 교대 점등
- `millis()`로 경과 시간을 확인하여 LED를 비블로킹 방식으로 제어
- 버튼 입력에 따른 LED 출력 및 조도 센서 입력 기반 자동 제어

핵심: `pinMode()`, `digitalWrite()`, `digitalRead()`, `analogRead()`, `millis()`. `delay()`는 실행 흐름을 차단하지만, `millis()`를 이용하면 다른 작업도 반복 처리할 수 있다.

## 아날로그 출력과 PWM

[기존 Arduino 코드](../project_main.ino)는 시리얼 모니터에서 LED 밝기(0~255)와 부저 상태(0/1)를 받아 제어한다.

| 항목 | 설정 |
| --- | --- |
| LED | GPIO26 |
| 부저 | GPIO25 |
| PWM | 5 kHz, 8-bit |
| 시리얼 | 115200 bps |

시리얼 입력 예시: `128 1` → LED 밝기 값 128, 부저 ON. 밝기는 `constrain()`으로 범위를 제한한다. 이 코드는 LEDC API의 `ledcAttach()`, `ledcWrite()`를 사용하므로 Arduino-ESP32 3.x 계열에 맞춘 코드이다. Arduino IDE에서 파일 저장 시 스케치 폴더명과 .ino 파일명을 일치시킨다.

## 6주차 — 유선통신

| 실험 | 기능 | 결과 기록 |
| --- | --- | --- |
| 1 | I²C LCD 기본 문자열 출력 | 정상 표시 |
| 2 | HC-SR04 초음파 거리 측정 | 시리얼 출력 확인 |
| 3 | 초음파 + I²C LCD | 거리 표시 확인 |
| 4 | SPI RC522 RFID UID 인식 | 태그 정보 출력 |
| 5 | RFID + I²C LCD | 등록 카드 허용/거부 표시 |
| 6 | ESP32 두 대의 UART2 통신 | 송신 확인, 수신 화면 증빙 미확보 |

- I²C: SDA/SCL, 주소로 장치 구분. LCD 단독 실습은 SDA 25 / SCL 26, 주소 `0x27`.
- SPI: SCK/MOSI/MISO/SS. RFID 단독 실습은 SS 25 / RST 33 / SCK 26 / MOSI 27 / MISO 14.
- UART: TX↔RX 교차 연결, 공통 GND, 같은 baud rate. 실험 6: RX 16 / TX 17, 9600 bps, 8N1.
- HC-SR04: TRIG 25 / ECHO 26, 거리(cm) = Echo 시간(µs) × 0.034 / 2. 5V 모듈의 Echo를 ESP32에 연결할 때는 적절한 레벨 변환·분압을 적용한다.
- 모듈을 동시에 연결하는 실험에서는 핀이 달라지므로 각 실습 설정을 별도 확인한다.

실험 7(UART LED 제어)과 추가 실험 1~3은 당시 보고서에서 미수행으로 기록되어 있다.

## 7주차 — Wi-Fi / Firebase

ESP32의 Wi-Fi 연결과 Firebase Realtime Database를 이용한 양방향 센서·제어 실습.

| 기능 | 데이터 경로 | 하드웨어 |
| --- | --- | --- |
| 조도 수집 | `/sensor/light` | LDR, GPIO34 |
| 원격 LED 제어 | `/device/led` | GPIO2 |
| 온도 수집 | `/sensor/temperature` | DHT11, GPIO15 |
| 습도 수집 | `/sensor/humidity` | DHT11, GPIO15 |

- 이메일/비밀번호 Authentication 및 데이터베이스 보안 규칙 설정
- 센서값 업로드 및 LED 명령 Polling
- `millis()`를 사용해 센서 업로드와 제어 주기를 분리하고 `app.loop()`를 계속 호출
- 인증과 데이터 경로가 정확해야 권한 오류 없이 동작하며, 인증 정보는 저장소에 포함하지 않는다.

보고서 기준 기본 실습 1~4를 중심으로 정리했다. 확장 과제의 최종 결과 자료는 확인되지 않았다. 실습 당시의 설정 및 코드 스크린샷 대신 작동 원리와 데이터 경로를 보존했다.

## 9-10장 — MQTT와 Node-RED

Mosquitto 브로커를 이용한 ESP32 센서 발행·구독과 Node-RED Dashboard 2.0 연동.

| Topic 예시 | 방향 | 데이터 |
| --- | --- | --- |
| `iotclass/team5/sensor` | ESP32 → Node-RED | JSON 온도·습도·조도 |
| `iotclass/team5/led` | Node-RED → ESP32 | LED 명령 |
| `iotclass/team5/status` | ESP32 → Node-RED | online/offline 상태 |

실습 1~5에서는 게이지, 추세 그래프, 장치 접속 상태, 수동 LED 스위치, 임계값 슬라이더, 자동 제어, 화면 알림 및 히스테리시스 흐름을 구성했다.

- QoS는 메시지 전달 수준을 설정하며, Retain은 해당 토픽의 마지막 retained 메시지를 새 구독자에게 제공한다.
- LWT를 이용해 비정상 연결 종료 시 offline을 알리는 구조를 학습했다.
- 자동 모드에서 임계값 이상이면 LED ON, 복귀 기준 이하이면 OFF, 두 기준 사이면 기존 상태 유지.
- 28°C 켜짐 / 26°C 꺼짐의 히스테리시스 예시에서는 27.7°C로 내려가도 이전 경보 상태를 유지한다.
- 알림은 상태가 바뀔 때만 전달하여 반복 팝업을 줄인다.
- 수동 모드에서는 수동 스위치가 LED 명령을 담당하도록 구성하고, 경보 판단은 유지한다.

**미완료:** Telegram 연동과 교실 공용 브로커 실험은 연결 문제로 최종 결과가 확인되지 않았다. 히스테리시스의 팝업 횟수 비교는 교안의 예상 동작이며 실측 수치가 아니다.

## 시계열 모니터링

Node-RED에서 접근·센서 이벤트를 수신하고 InfluxDB에 시계열 데이터로 저장한 뒤 Grafana로 조회·시각화하는 구조를 다루었다. 최종 설계 보고서에는 접근 이력의 InfluxDB 저장 및 Grafana 시각화 동작을 확인한 것으로 기록되어 있다. 세부 데이터베이스 설정과 원본 대시보드 내보내기 파일은 확보하지 못했다.

## 실습에서 설계로

GPIO 입력/출력 → SPI RFID → Wi-Fi/MQTT → Node-RED Dashboard → 시계열 저장을 결합해 [최종 프로젝트](../projects/medical-access/README.md)를 진행했다.
