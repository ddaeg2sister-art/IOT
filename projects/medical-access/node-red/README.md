# Node-RED 구성

최종 결과보고서의 상태 처리 함수는 [status-function.js](status-function.js)에 보관했다. 전체 원본 플로우 JSON은 확보되지 않아 아래 방법으로 다시 구성할 수 있다.

## 대시보드

1. Node-RED 및 Dashboard 2.0을 설치하고 Page / Group을 생성한다.
2. MQTT broker를 실습용 Mosquitto 호스트 및 1883 포트로 설정한다.
3. 두 MQTT in 노드를 각각 `medical/device01/auth`, `medical/device01/status`에 연결한다.
4. JSON 노드를 통해 객체로 변환한 뒤 function 노드(출력 2개)에 `status-function.js` 내용을 붙여넣는다.
5. 출력 1을 '현재 사용자' ui-text 위젯에, 출력 2를 '기기 상태' ui-text 위젯에 연결한다. MQTT in이 이미 JSON 객체를 반환한다면 JSON 변환을 중복하지 않아도 된다.

```mermaid
flowchart LR
    A["mqtt in: auth / status"] --> B["json"]
    B --> C["function (출력 2개)"]
    C --> D["현재 사용자"]
    C --> E["기기 상태"]
```

## 관리자 제어

- `LOCK`과 `UNLOCK`을 문자열 payload로 보내는 inject 노드(또는 대시보드 버튼)를 구성한다.
- 두 노드의 출력을 `medical/device01/control` 토픽의 MQTT out으로 연결한다.
- LOCK은 새 인증 요청만 차단한다. 사용 중이었다면 종료 전까지 기존 사용 상태를 유지한다.

## 이력 저장 및 조회

보고서에 기록된 전체 흐름: MQTT 이벤트 → JSON 파싱 → Node-RED → InfluxDB → Grafana.

재구성 시 저장용 플로우는 대시보드 함수 앞에서 분기해 원본 이벤트를 받도록 한다. 예를 들어 이벤트의 device/result/status/duration 필드를 저장하고, 접근 주기 및 사용 시간을 Grafana에서 조회할 수 있다. 실제 RFID UID나 개인정보 저장은 피한다.

원본 InfluxDB 설정 및 Grafana 대시보드 JSON은 현재 포함되어 있지 않다. 위 단계는 복구용 구성 안내이며 기존 설정을 그대로 내보낸 파일이 아니다.
