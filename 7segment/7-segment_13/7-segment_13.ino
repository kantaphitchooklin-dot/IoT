void setup() {
  Serial.begin(115200); // เริ่ม Serial ที่ 115200 bps
}

void loop() {
  int sensorValue = analogRead(A3);             // อ่านค่า ADC 0–1023
  float voltage = sensorValue * (10.0 / 1023.0); // แปลงเป็น 0–10V
  Serial.println(voltage, 2);                  // แสดงทศนิยม 2 ตำแหน่ง
  delay(200);                                  // หน่วงเวลาเล็กน้อย
}
