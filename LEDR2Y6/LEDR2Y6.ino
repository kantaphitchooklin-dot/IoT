#define led1 13
#define led2 12
#define button 11

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(button, INPUT_PULLUP);  // กดปุ่ม = LOW, ไม่กด = HIGH
}

void loop() {
  // อ่านค่าปุ่ม
  int btn = digitalRead(button);

  if (btn == LOW) {
    // ถ้ากดปุ่ม → LED1 ติดค้าง
    digitalWrite(led1, HIGH);
  } 
   else{
  digitalWrite(led1,1);
  digitalWrite(led2,1);
  delay(1000);
  digitalWrite(led1,0);//1 cycle 1 sec
  delay(1000);
  digitalWrite(led1,1);
  digitalWrite(led2,0);//1cycle 2sec
  delay(1000);
  //digitalWrite(led2,0);// 1 cycle 3 sec
  digitalWrite(led1,0);
  delay(1000);
  digitalWrite(led1,1);
  digitalWrite(led2,1);
  delay(1000);
  digitalWrite(led1,0);
  delay(1000);
  digitalWrite(led1,1);
  digitalWrite(led2,0);//1cycle 2sec
  delay(1000);
  digitalWrite(led1,0);//1 cycle 1 sec
  delay(1000);
  }
}
