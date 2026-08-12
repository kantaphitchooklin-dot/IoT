#include <IRremote.hpp>

#define IR_SEND_PIN 3        // IR LED ส่งออกที่ D3
#define LED_PIN LED_BUILTIN  // ไฟสถานะ

// ขาปุ่ม 4 ตัว
const int switchPins[4] = {A0, A1, A2, A3};

// Address = รหัสนักศึกษา 1718 (เลขฐานสิบ)
uint16_t sAddress[4] = {1718, 1718, 1718, 1718};
uint16_t sCommand[4] = {1, 2, 3, 4}; // Command 4 ปุ่ม
uint8_t sRepeats = 0;

// เก็บสถานะก่อนหน้า
bool lastState[4] = {HIGH, HIGH, HIGH, HIGH};

void setup() {
  pinMode(LED_PIN, OUTPUT);
  for (int i = 0; i < 4; i++) {
    pinMode(switchPins[i], INPUT_PULLUP);
  }

  Serial.begin(9600);
  IrSender.begin(IR_SEND_PIN);
}

void loop() {
  for (int i = 0; i < 4; i++) {
    bool currentState = digitalRead(switchPins[i]);

    if (currentState == LOW && lastState[i] == HIGH) {
      digitalWrite(LED_PIN, HIGH);

      Serial.print("Send IR: Address=");
      Serial.print(sAddress[i]);  // แสดงเลขฐานสิบ
      Serial.print(" Command=");
      Serial.println(sCommand[i]);

      IrSender.sendNEC(sAddress[i], sCommand[i], sRepeats);
      delay(200);  // ป้องกันการเด้งของปุ่ม
    }

    lastState[i] = currentState;
  }

  digitalWrite(LED_PIN, LOW);
}