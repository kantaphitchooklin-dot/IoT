#include <IRremote.hpp>

#define IR_SEND_PIN A4
#define SWITCH1 3
#define SWITCH2 12
#define LED_RED 11
#define LED_GREEN 1

IRsend irsend;

void setup() {
  pinMode(SWITCH1, INPUT_PULLUP); // gnd digital --> //pull down กด --> high
  pinMode(SWITCH2, INPUT_PULLUP);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  // อ่านสวิตช์
  bool sw1 = digitalRead(SWITCH1) == LOW;
  bool sw2 = digitalRead(SWITCH2) == LOW;

  if (sw1) {
    irsend.sendNEC(0x6C, 8);
    digitalWrite(LED_RED, HIGH);
    digitalWrite(LED_GREEN, LOW);
    Serial.println("Sent 0x6C");
  }
  else if (sw2) {
    irsend.sendNEC(0x48, 8);
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_RED, LOW);
    Serial.println("Sent 0x48");
  }
  else {
    // ไม่มีสวิตช์ถูกกด
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_GREEN, LOW);
  }

  delay(200);
}