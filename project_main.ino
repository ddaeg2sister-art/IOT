#define LED_PIN 26
#define BUZZER_PIN 25

#define PWM_FREQ 5000
#define PWM_RESOLUTION 8

void setup() {
  Serial.begin(115200);

  // LED PWM 설정
  ledcAttach(LED_PIN, PWM_FREQ, PWM_RESOLUTION);

  // 부저 출력 설정
  pinMode(BUZZER_PIN, OUTPUT);

  ledcWrite(LED_PIN, 0);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("LED 밝기(0~255)와 부저 상태(0/1)를 입력하세요.");
  Serial.println("예: 128 1");
}

void loop() {

  if (Serial.available() > 0) {

    // 첫 번째 숫자 = LED 밝기
    int brightness = Serial.parseInt();

    // 두 번째 숫자 = 부저 상태
    int buzzerState = Serial.parseInt();

    // LED 밝기 범위 제한
    brightness = constrain(brightness, 0, 255);

    // LED 밝기 제어
    ledcWrite(LED_PIN, brightness);

    // 부저 제어
    if (buzzerState == 1) {
      digitalWrite(BUZZER_PIN, HIGH);
    }
    else {
      digitalWrite(BUZZER_PIN, LOW);
    }

    // 현재 상태 출력
    Serial.print("LED Brightness: ");
    Serial.print(brightness);

    Serial.print(" | Buzzer: ");

    if (buzzerState == 1) {
      Serial.println("ON");
    }
    else {
      Serial.println("OFF");
    }

    // 남은 문자 제거
    while (Serial.available() > 0) {
      Serial.read();
    }
  }
}