//#include <math.h>

#define THERMISTOR A5
#define R0 10000     // ความต้านทานที่ T0
#define B 3435      // B-constant ของเทอร์มิสเตอร์
#define R1 10000    // ความต้านทานที่ใช้ต่อเป็นวงจรแบ่งแรงดัน

// 7-Segment pins
int segmentA = A0;
int segmentB = A1;
int segmentC = A2;
int segmentD = 2;
int segmentE = 4;
int segmentF = 7;
int segmentG = 8;
int segmentDP = 13;

// 4-Digit pins (common cathode)
int digit1 = 10;
int digit2 = 9;
int digit3 = 6;
int digit4 = 5;

void setup() {
  Serial.begin(115200);

  // ตั้งค่า segment เป็น OUTPUT
  pinMode(segmentA, OUTPUT);
  pinMode(segmentB, OUTPUT);
  pinMode(segmentC, OUTPUT);
  pinMode(segmentD, OUTPUT);
  pinMode(segmentE, OUTPUT);
  pinMode(segmentF, OUTPUT);
  pinMode(segmentG, OUTPUT);
  pinMode(segmentDP, OUTPUT);

  // ตั้งค่า digit เป็น OUTPUT
  pinMode(digit1, OUTPUT);
  pinMode(digit2, OUTPUT);
  pinMode(digit3, OUTPUT);
  pinMode(digit4, OUTPUT);
  //T0 = T0 + 273.15;
}

void loop() {
  int analogValue = analogRead(THERMISTOR);

  // แปลงค่า ADC เป็นแรงต้าน
  float R = R1 * (float)analogValue / (1023 - analogValue);
  //float Vout = analogValue * (5.0 / 1023.0);
  //float R = R1 * (5.0 / Vout - 1);

  // แปลงเป็นอุณหภูมิ Kelvin ด้วยสูตร Steinhart-Hart แบบง่าย
  float T = 1 / ( (1/(25.0 + 273.15)) + (1.0/B) * log(R/R0) );
  float temperature = T - 273.15; // °C

  Serial.print("Temperature (C): ");
  Serial.println(temperature, 2);

  displayTemperature(temperature); // แสดงบน 7-segment
  delay(5);
}

// ฟังก์ชันแสดงเลขบน 7-segment 0-9
void displaySegment(int number) {
  digitalWrite(segmentA, number==0||number==2||number==3||number==5||number==6||number==7||number==8||number==9);
  digitalWrite(segmentB, number==0||number==1||number==2||number==3||number==4||number==7||number==8||number==9);
  digitalWrite(segmentC, number==0||number==1||number==3||number==4||number==5||number==6||number==7||number==8||number==9);
  digitalWrite(segmentD, number==0||number==2||number==3||number==5||number==6||number==8||number==9);
  digitalWrite(segmentE, number==0||number==2||number==6||number==8);
  digitalWrite(segmentF, number==0||number==4||number==5||number==6||number==8||number==9);
  digitalWrite(segmentG, number==2||number==3||number==4||number==5||number==6||number==8||number==9);
}

// ฟังก์ชันแสดงอุณหภูมิบน 4-digit 7-segment (ทศนิยม 2 ตำแหน่ง)
void displayTemperature(float temp) {
  int tempInt = (int)(temp * 100); // แปลงเป็น integer เช่น 25.34 → 2534
  int digits[4];

  digits[0] = tempInt / 1000;         // หลักพัน
  digits[1] = (tempInt / 100) % 10;   // หลักร้อย
  digits[2] = (tempInt / 10) % 10;    // หลักสิบ
  digits[3] = tempInt % 10;           // หลักหน่วย

  // multiplexing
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

      // เปิดจุดทศนิยมหลัง digit2
      if (d == 1) digitalWrite(segmentDP,HIGH); else digitalWrite(segmentDP,LOW);

      delay(4);
      // ปิดทุก digit ก่อนไป digit ถัดไป
      digitalWrite(digit1,LOW);
      digitalWrite(digit2,LOW);
      digitalWrite(digit3,LOW);
      digitalWrite(digit4,LOW);
    }
  }
}
