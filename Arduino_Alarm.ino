#include <TimerOne.h>

const int ledPin = 10;
const int buzzerPin = 9;

int alarmHour = -1;
int alarmMinute = -1;
bool alarmTriggered = false;

int currentHour = 0;
int currentMinute = 0;
int currentSecond = 0;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  digitalWrite(buzzerPin, LOW);

  Serial.begin(115200);
  Timer1.initialize(1000000);
  Timer1.attachInterrupt(timerTick);

  Serial.println("알람 시계 설정:");
  Serial.println("현재 시각: 00:00:00");
  Serial.println("알람을 설정하려면 다음 형식으로 입력하세요: HH:MM");
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.length() == 5 && input[2] == ':') {
      alarmHour = input.substring(0, 2).toInt();
      alarmMinute = input.substring(3, 5).toInt();

      if (alarmHour >= 0 && alarmHour <= 23 && alarmMinute >= 0 && alarmMinute <= 59) {
        Serial.print("알람이 설정되었습니다: ");
        Serial.print(alarmHour);
        Serial.print(":");
        if (alarmMinute < 10) Serial.print("0");
        Serial.println(alarmMinute);
        alarmTriggered = false;
      } else {
        Serial.println("유효하지 않은 시간입니다. 다시 입력해주세요.");
      }
    }
    else {
      Serial.println("잘못된 형식입니다. HH:MM 형식으로 입력하세요.");
    }
  }

  if (!alarmTriggered && currentHour == alarmHour && currentMinute == alarmMinute) {
    triggerAlarm();
  }
}

void timerTick() {
  currentSecond++;
  if (currentSecond == 60) {
    currentSecond = 0;
    currentMinute++;
    if (currentMinute == 60) {
      currentMinute = 0;
      currentHour++;
      if (currentHour == 24) {
        currentHour = 0;
      }
    }
  }
}
void triggerAlarm() {
  alarmTriggered = true;

  Serial.println("알람 시간 도달! 알람 작동 중...");
  Serial.println("보일러 온도 조절: 22°C 설정 완료");
  Serial.println("에어컨 온도 조절: 24°C 설정 완료.");

  for (int i = 0; i < 10; i++) {
    digitalWrite(ledPin, HIGH);
    digitalWrite(buzzerPin, HIGH);
    delay(200);
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);
    delay(200);
  }
  Serial.println("알람이 종료되었습니다.");
}