int ledR = 9;
int ledG = 10;
int ledB = 11;

void setup() {
  pinMode(ledR, OUTPUT);
  pinMode(ledG, OUTPUT);
  pinMode(ledB, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  int light = analogRead(A0);  // อ่านค่า LDR
  Serial.println(light);

  if (light < 150) {  // มืดมาก
    // สีแดง
    digitalWrite(ledR, HIGH);
    digitalWrite(ledG, LOW);
    digitalWrite(ledB, LOW);
  }
  else if (light < 300) {
    // สีเขียว
    digitalWrite(ledR, LOW);
    digitalWrite(ledG, HIGH);
    digitalWrite(ledB, LOW);
  }
  else if (light < 450) {
    // สีน้ำเงิน
    digitalWrite(ledR, LOW);
    digitalWrite(ledG, LOW);
    digitalWrite(ledB, HIGH);
  }
  else if (light < 550) {
    // สีเหลือง (แดง + เขียว)
    digitalWrite(ledR, HIGH);
    digitalWrite(ledG, HIGH);
    digitalWrite(ledB, LOW);
  }
  else if (light < 700) {
    // สีฟ้า (เขียว + น้ำเงิน)
    digitalWrite(ledR, LOW);
    digitalWrite(ledG, HIGH);
    digitalWrite(ledB, HIGH);
  }
  else if (light < 850) {
    // สีม่วง (แดง + น้ำเงิน)
    digitalWrite(ledR, HIGH);
    digitalWrite(ledG, LOW);
    digitalWrite(ledB, HIGH);
  }
  else {
    // สีขาว (RGB ทั้งหมด)
    digitalWrite(ledR, HIGH);
    digitalWrite(ledG, HIGH);
    digitalWrite(ledB, HIGH);
  }      

  delay(100);  // รอครึ่งวินาที
}