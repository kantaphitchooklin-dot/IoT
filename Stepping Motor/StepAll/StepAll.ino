nt motorPin1 = A5;   // Blue     
int motorPin2 = 3;    // Pink    
int motorPin3 = 11;   // Yellow 
int motorPin4 = 12;   // Orange 

int switchPin = A3;    // ขาที่ต่อสวิตช์
int motorSpeed = 50; 
int stepCount = 0;

void setup() {   
  pinMode(motorPin1, OUTPUT);  
  pinMode(motorPin2, OUTPUT); 
  pinMode(motorPin3, OUTPUT); 
  pinMode(motorPin4, OUTPUT); 
  pinMode(switchPin, INPUT_PULLUP);  // กด = LOW, ปล่อย = HIGH
  Serial.begin(115200);  
} 
 
void loop() { 
  int swState = digitalRead(switchPin);

  if (swState == LOW) {
    // กดสวิตช์ → หมุนตามเข็ม
    halfstepCW();
  } else {
    // ปล่อยสวิตช์ → หมุนทวนเข็ม
    halfstepCCW();
  }
  Serial.print("steps:" ); 
  Serial.println(stepCount); 
  stepCount++; 
}

// ---------------- หมุนตามเข็ม ----------------
void halfstepCW() {
  digitalWrite(motorPin4, HIGH); digitalWrite(motorPin3, LOW);  digitalWrite(motorPin2, LOW);  digitalWrite(motorPin1, LOW);  delay(motorSpeed);
  digitalWrite(motorPin4, HIGH); digitalWrite(motorPin3, HIGH); digitalWrite(motorPin2, LOW);  digitalWrite(motorPin1, LOW);  delay(motorSpeed);
  digitalWrite(motorPin4, LOW);  digitalWrite(motorPin3, HIGH); digitalWrite(motorPin2, LOW);  digitalWrite(motorPin1, LOW);  delay(motorSpeed);
  digitalWrite(motorPin4, LOW);  digitalWrite(motorPin3, HIGH); digitalWrite(motorPin2, HIGH); digitalWrite(motorPin1, LOW);  delay(motorSpeed);
  digitalWrite(motorPin4, LOW);  digitalWrite(motorPin3, LOW);  digitalWrite(motorPin2, HIGH); digitalWrite(motorPin1, LOW);  delay(motorSpeed);
  digitalWrite(motorPin4, LOW);  digitalWrite(motorPin3, LOW);  digitalWrite(motorPin2, HIGH); digitalWrite(motorPin1, HIGH); delay(motorSpeed);
  digitalWrite(motorPin4, LOW);  digitalWrite(motorPin3, LOW);  digitalWrite(motorPin2, LOW);  digitalWrite(motorPin1, HIGH); delay(motorSpeed);
  digitalWrite(motorPin4, HIGH); digitalWrite(motorPin3, LOW);  digitalWrite(motorPin2, LOW);  digitalWrite(motorPin1, HIGH); delay(motorSpeed);
}

// ---------------- หมุนทวนเข็ม ----------------
void halfstepCCW() {
  digitalWrite(motorPin4, HIGH); digitalWrite(motorPin3, LOW);  digitalWrite(motorPin2, LOW);  digitalWrite(motorPin1, HIGH); delay(motorSpeed);
  digitalWrite(motorPin4, LOW);  digitalWrite(motorPin3, LOW);  digitalWrite(motorPin2, LOW);  digitalWrite(motorPin1, HIGH); delay(motorSpeed);
  digitalWrite(motorPin4, LOW);  digitalWrite(motorPin3, LOW);  digitalWrite(motorPin2, HIGH); digitalWrite(motorPin1, HIGH); delay(motorSpeed);
  digitalWrite(motorPin4, LOW);  digitalWrite(motorPin3, LOW);  digitalWrite(motorPin2, HIGH); digitalWrite(motorPin1, LOW);  delay(motorSpeed);
  digitalWrite(motorPin4, LOW);  digitalWrite(motorPin3, HIGH); digitalWrite(motorPin2, HIGH); digitalWrite(motorPin1, LOW);  delay(motorSpeed);
  digitalWrite(motorPin4, LOW);  digitalWrite(motorPin3, HIGH); digitalWrite(motorPin2, LOW);  digitalWrite(motorPin1, LOW);  delay(motorSpeed);
  digitalWrite(motorPin4, HIGH); digitalWrite(motorPin3, HIGH); digitalWrite(motorPin2, LOW);  digitalWrite(motorPin1, LOW);  delay(motorSpeed);
  digitalWrite(motorPin4, HIGH); digitalWrite(motorPin3, LOW);  digitalWrite(motorPin2, LOW);  digitalWrite(motorPin1, LOW);  delay(motorSpeed);
}

/*void fullstep()
{
// 1
digitalWrite(motorPin4, HIGH);
digitalWrite(motorPin3, HIGH);
digitalWrite(motorPin2, LOW);
digitalWrite(motorPin1, LOW);
delay (motorSpeed);
// 2
digitalWrite(motorPin4, LOW);
digitalWrite(motorPin3, HIGH);
digitalWrite(motorPin2, HIGH);
digitalWrite(motorPin1, LOW);
delay(motorSpeed);
// 3
digitalWrite(motorPin4, LOW);
digitalWrite(motorPin3, LOW);
digitalWrite(motorPin2, HIGH);
digitalWrite(motorPin1, HIGH);
delay (motorSpeed);
// 4
digitalWrite(motorPin4, HIGH);
digitalWrite(motorPin3, LOW);
digitalWrite(motorPin2, LOW);
digitalWrite(motorPin1, HIGH);
delay(motorSpeed);*/

void wavedrive()
{
// 1
digitalWrite(motorPin4, HIGH);
digitalWrite(motorPin3, LOW);
digitalWrite(motorPin2, LOW);
digitalWrite(motorPin1, LOW);
delay(motorSpeed);
// 2
digitalWrite(motorPin4, LOW);
digitalWrite(motorPin3, HIGH);
digitalWrite(motorPin2, LOW);
digitalWrite(motorPin1, LOW);
delay(motorSpeed);
// 3
digitalWrite(motorPin4, LOW);
digitalWrite(motorPin3, LOW);
digitalWrite(motorPin2, HIGH);
digitalWrite(motorPin1, LOW);
delay(motorSpeed);
// 4
digitalWrite(motorPin4, LOW);
digitalWrite(motorPin3, LOW);
digitalWrite(motorPin2, LOW);
digitalWrite(motorPin1, HIGH);
delay(motorSpeed);*/