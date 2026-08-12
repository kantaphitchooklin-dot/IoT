int Led1 = 9, Led2 = 10, Led3 = 11, Led4 = 12, Led5 = 13;

void setup() {
  pinMode(Led1, OUTPUT);
  pinMode(Led2, OUTPUT);
  pinMode(Led3, OUTPUT);
  pinMode(Led4, OUTPUT);
  pinMode(Led5, OUTPUT);
}

void loop() {
  for (int i = 9; i <= 14; i++) {
    digitalWrite(i, HIGH);
    digitalWrite(i-1, LOW);
    delay(100);
  }
  for (int i = 12; i >= 10; i--) {
    digitalWrite(i, HIGH);
    digitalWrite(i+1, LOW);
    delay(100);
  }
}