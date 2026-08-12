int irPin = A1;

void setup() {
  Serial.begin(115200);
  pinMode(irPin, INPUT);  // ไม่ใส่ก็ได้สำหรับ analogRead
}

void loop() {
  int irValue = analogRead(irPin);
  Serial.println(irValue);

  // แค่แสดงผล ไม่ต้อง digitalWrite ไปที่ irPin
  // ถ้าอยากทำอะไรเมื่อเจอวัตถุ ใช้ LED แยกต่างหาก
  delay(200);
}
