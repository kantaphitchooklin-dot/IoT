int irSensor = A1;     // ขารับสัญญาณจาก PT334
int uvLedPin = 8;      // ขาควบคุม UV LED

void setup() {
  Serial.begin(115200);
  pinMode(irSensor, INPUT);
  pinMode(uvLedPin, OUTPUT);
}

void loop() {
  int sensorValue = analogRead(irSensor);
  Serial.print("IR Sensor: ");
  Serial.println(sensorValue);

  // ถ้ามีธนบัตรเข้าใกล้ (สะท้อนแสงอินฟราเรด) → ค่าสูง
  if (sensorValue > 800) {
    digitalWrite(uvLedPin, HIGH);  // เปิด UV LED
  } else {
    digitalWrite(uvLedPin, LOW);   // ปิด UV LED
  }

  delay(200);
}