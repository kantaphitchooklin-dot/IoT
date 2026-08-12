int analogPin = A1;
float Vcc = 5.0;
float Rref = 20000.0; // 10kΩ reference resistor

void setup() {
  Serial.begin(9600);
}

void loop() {
  int adcValue = analogRead(analogPin);
  //float Vout = (adcValue * Vcc) / 1023.0;

  // คำนวณค่า Rx
  float Rx = Rref * (adcValue / (1023.0 - adcValue));

  Serial.print("Measured Resistance: ");
  Serial.print(Rx);
  Serial.println(" Ohm");

  delay(1000);
}
