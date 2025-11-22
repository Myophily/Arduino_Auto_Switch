#include <Wire.h>
#include <RTClib.h>
#include <Servo.h>

// RTC 모듈과 서보모터 객체 생성
RTC_DS3231 rtc;
Servo myServo;

// 원하는 시간을 설정하세요 (24시간 기준)
const int ALARM_HOUR = 5; 
const int ALARM_MINUTE = 30; 

// 서보모터 각도 설정
const int ANGLE_OFF = 0; // 스위치가 꺼져 있을 때의 각도
const int ANGLE_ON = 60; // 스위치를 켤 때의 각도

// 해당 분에 동작을 완료했는지 확인하는 변수
bool actionDone = false;

void setup() {
  Serial.begin(9600);
  myServo.attach(9); // 서보모터를 9번 핀에 연결

  if (!rtc.begin()) {
    Serial.println("RTC를 찾을 수 없습니다!");
    while (1);
  }

  // 다음 라인을 주석 해제하면 컴파일 시간으로 RTC 시간이 설정됩니다.
  // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

  myServo.write(ANGLE_OFF);
  Serial.println("자동 전등 스위치 준비 완료.");
  Serial.print("알람 시간: ");
  Serial.print(ALARM_HOUR);
  Serial.print("시 ");
  Serial.print(ALARM_MINUTE);
  Serial.println("분");
  Serial.println("-------------------");
}

void loop() {
  DateTime now = rtc.now();

  // --- 현재 시간 출력 ---
  Serial.print("현재 시간: ");
  Serial.print(now.year(), DEC);
  Serial.print('/');
  Serial.print(now.month(), DEC);
  Serial.print('/');
  Serial.print(now.day(), DEC);
  Serial.print(" ");
  Serial.print(now.hour(), DEC);
  Serial.print(':');
  if (now.minute() < 10) {
    Serial.print('0');
  }
  Serial.print(now.minute(), DEC);
  Serial.print(':');
  if (now.second() < 10) {
    Serial.print('0');
  }
  Serial.println(now.second(), DEC);


  // --- 1. 알람 시간이 되었고, 아직 동작을 안 했을 때 ---
  if (now.hour() == ALARM_HOUR && now.minute() == ALARM_MINUTE && !actionDone) {
    Serial.println("알람! 스위치를 켰다가 돌아옵니다.");
    
    // 0도에서 60도까지 5도씩 이동
    for (int angle = ANGLE_OFF; angle <= ANGLE_ON; angle += 5) {
      myServo.write(angle);
      delay(30);
    }

    // 60도에서 0도까지 5도씩 이동
    for (int angle = ANGLE_ON; angle >= ANGLE_OFF; angle -= 5) {
      myServo.write(angle);
      delay(30);
    }
    
    actionDone = true;        // 동작 완료 상태로 변경 (해당 분에 중복 실행 방지)
  }

  // --- 2. 알람 시간이 지나면 다음 날을 위해 상태를 리셋 ---
  if (now.minute() != ALARM_MINUTE) {
      actionDone = false;
  }
  
  delay(1000); // 1초마다 시간 체크
}
