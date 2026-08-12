int segmentA = A0;
int segmentB = A1;
int segmentC = A2;
int segmentD = 2;
int segmentE = 4;
int segmentF = 7;
int segmentG = 8;
int segmentDP = 13;
int switchpin = 12;
int digit1 = 10;
int digit2 = 9;
int digit3 = 6;
int digit4 = 5;

void setup() {
  Serial.begin(115200);
  pinMode(segmentA, OUTPUT);
  pinMode(segmentB, OUTPUT);
  pinMode(segmentC, OUTPUT);
  pinMode(segmentD, OUTPUT);
  pinMode(segmentE, OUTPUT);
  pinMode(segmentF, OUTPUT);
  pinMode(segmentG, OUTPUT);
  pinMode(segmentDP, OUTPUT);

  pinMode(digit1, OUTPUT);
  pinMode(digit2, OUTPUT);
  pinMode(digit3, OUTPUT);
  pinMode(digit4, OUTPUT);

  pinMode(switchpin, INPUT_PULLUP);
  

}

void loop() {
  int sensorValue = analogRead(A3);             // อ่านค่า ADC 0–1023
  float voltage = sensorValue * (10.0 / 1023.0); // แปลงเป็น 0–10 V
  Serial.print("Voltage :");
  Serial.println(voltage);
  displayVoltage(voltage);

}

void displaySegment(int numberToDisplay) { //ตัวเเปรพารามิเตอร์ เลขที่จะให้เเสดง(0-9)
  switch (numberToDisplay) {
    case 0:
      digitalWrite(segmentA, HIGH);
      digitalWrite(segmentB, HIGH);
      digitalWrite(segmentC, HIGH);
      digitalWrite(segmentD, HIGH);
      digitalWrite(segmentE, HIGH);
      digitalWrite(segmentF, HIGH);
      digitalWrite(segmentG, LOW);
      break;
    case 1:
      digitalWrite(segmentA, LOW);
      digitalWrite(segmentB, HIGH);
      digitalWrite(segmentC, HIGH);
      digitalWrite(segmentD, LOW);
      digitalWrite(segmentE, LOW);
      digitalWrite(segmentF, LOW);
      digitalWrite(segmentG, LOW);
      break;
    case 2:
      digitalWrite(segmentA, HIGH);
      digitalWrite(segmentB, HIGH);
      digitalWrite(segmentC, LOW);
      digitalWrite(segmentD, HIGH);
      digitalWrite(segmentE, HIGH);
      digitalWrite(segmentF, LOW);
      digitalWrite(segmentG, HIGH);
      break;
    case 3:
      digitalWrite(segmentA, HIGH);
      digitalWrite(segmentB, HIGH);
      digitalWrite(segmentC, HIGH);
      digitalWrite(segmentD, HIGH);
      digitalWrite(segmentE, LOW);
      digitalWrite(segmentF, LOW);
      digitalWrite(segmentG, HIGH);
      break;
    case 4:
      digitalWrite(segmentA, LOW);
      digitalWrite(segmentB, HIGH);
      digitalWrite(segmentC, HIGH);
      digitalWrite(segmentD, LOW);
      digitalWrite(segmentE, LOW);
      digitalWrite(segmentF, HIGH);
      digitalWrite(segmentG, HIGH);
      break;
    case 5:
      digitalWrite(segmentA, HIGH);
      digitalWrite(segmentB, LOW);
      digitalWrite(segmentC, HIGH);
      digitalWrite(segmentD, HIGH);
      digitalWrite(segmentE, LOW);
      digitalWrite(segmentF, HIGH);
      digitalWrite(segmentG, HIGH);
      break;
    case 6:
      digitalWrite(segmentA, HIGH);
      digitalWrite(segmentB, LOW);
      digitalWrite(segmentC, HIGH);
      digitalWrite(segmentD, HIGH);
      digitalWrite(segmentE, HIGH);
      digitalWrite(segmentF, HIGH);
      digitalWrite(segmentG, HIGH);
      break;
    case 7:
      digitalWrite(segmentA, HIGH);
      digitalWrite(segmentB, HIGH);
      digitalWrite(segmentC, HIGH);
      digitalWrite(segmentD, LOW);
      digitalWrite(segmentE, LOW);
      digitalWrite(segmentF, LOW);
      digitalWrite(segmentG, LOW);
      break;
    case 8:
      digitalWrite(segmentA, HIGH);
      digitalWrite(segmentB, HIGH);
      digitalWrite(segmentC, HIGH);
      digitalWrite(segmentD, HIGH);
      digitalWrite(segmentE, HIGH);
      digitalWrite(segmentF, HIGH);
      digitalWrite(segmentG, HIGH);
      break;
    case 9:
      digitalWrite(segmentA, HIGH);
      digitalWrite(segmentB, HIGH);
      digitalWrite(segmentC, HIGH);
      digitalWrite(segmentD, HIGH);
      digitalWrite(segmentE, LOW);
      digitalWrite(segmentF, HIGH);
      digitalWrite(segmentG, HIGH);
      break;
  }
}

// แสดงค่าแรงดันบน 4-digit 7-segment พร้อมทศนิยม 2 ตำแหน่ง
void displayVoltage(float voltage) {  //รับพารามิเตอร์ voltage เป็นชนิด float (เก็บทศนิยมได้)
  int intVoltage = (int)(voltage * 100); // แปลงเป็น integer เช่น 5.12V → 512
  int digits[4]; //อาร์เรย์ digits  4 ช่อง (เก็บแต่ละหลักของตัวเลขที่จะไปแสดงบน 4-digit 7-segment)
  
  digits[0] = intVoltage / 1000;         // หลักพัน
  digits[1] = (intVoltage / 100) % 10;   // หลักร้อย
  digits[2] = (intVoltage / 10) % 10;    // หลักสิบ
  digits[3] = intVoltage % 10;           // หลักหน่วย

  // multiplexing ให้แต่ละ digit แสดงหลายครั้งเพื่อให้ค้างสายตา
  for (int i = 0; i < 50; i++) {
    for (int d = 0; d < 4; d++) {
      displaySegment(digits[d]);

      // เปิด digit ตามลำดับ
      switch(d) {
        case 0: digitalWrite(digit1,HIGH); break;
        case 1: digitalWrite(digit2,HIGH); break;
        case 2: digitalWrite(digit3,HIGH); break;
        case 3: digitalWrite(digit4,HIGH); break;
      }
      //delay(500);
      // เปิดจุดทศนิยมหลัง digit2 (ระหว่างหลักร้อยและหลักสิบ)
      if (d == 1) digitalWrite(segmentDP,HIGH); 
        else digitalWrite(segmentDP,LOW);

      delay(3); // หน่วงเวลา multiplexing
      // ปิดทุก digit ก่อนไป digit ถัดไป
      digitalWrite(digit1,LOW);
      digitalWrite(digit2,LOW);
      digitalWrite(digit3,LOW);
      digitalWrite(digit4,LOW);
    }
  }
}
