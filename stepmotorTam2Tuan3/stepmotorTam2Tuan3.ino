//declare variables for the motor pins
int motorPin1 = 2;  // Blue
int motorPin2 = 4;  // Pink
int motorPin3 = 7;  // Yellow
int motorPin4 = 8;  // Orange

int motorSpeed = 2;  //variable to set stepper speed
int stepCount = 0;     // number of steps the motor has taken
int check = 0;

void setup() {
  pinMode(motorPin1, OUTPUT);  //declare the motor pins as outputs
  pinMode(motorPin2, OUTPUT);
  pinMode(motorPin3, OUTPUT);
  pinMode(motorPin4, OUTPUT);
  Serial.begin(115200);  // initialize the serial port:
}
void loop() {
  if (check == 1 ){
  stepCount = 0;
  }
  int ldr = analogRead(A5);
  //Serial.print("A0 :");
  //Serial.println(ldr);
while (ldr < 100){
  if (stepCount <=1580 ){
    Serial.print("steps:");
    Serial.println(stepCount);
    ldr = analogRead(A5);
    Serial.print("A5 :");
    Serial.println(ldr);
    revfullstep();
    stepCount++;
  }
  else{
    ldr = analogRead(A5);
    idle();
    stepCount = 0;
  }
}
while (ldr > 100){
  if (stepCount <= 480){
    ldr = analogRead(A5);
    Serial.print("steps:");
    Serial.println(stepCount);
    Serial.print(ldr);
    Serial.print("A5 :");
    Serial.println(ldr);
    fullstep();
    stepCount++;
    
   
  }
  else{
    ldr = analogRead(A5);
    idle();
}
check = 1;

  }
}

void idle() {
  digitalWrite(motorPin4, LOW);
  digitalWrite(motorPin3, LOW);
  digitalWrite(motorPin2, LOW);
  digitalWrite(motorPin1, LOW);
}

void revfullstep() {
  // Step 4
  digitalWrite(motorPin4, HIGH);
  digitalWrite(motorPin3, LOW);
  digitalWrite(motorPin2, LOW);
  digitalWrite(motorPin1, HIGH);
  delay(motorSpeed);

  // Step 3
  digitalWrite(motorPin4, LOW);
  digitalWrite(motorPin3, LOW);
  digitalWrite(motorPin2, HIGH);
  digitalWrite(motorPin1, HIGH);
  delay(motorSpeed);

  // 2
  digitalWrite(motorPin4, LOW);
  digitalWrite(motorPin3, HIGH);
  digitalWrite(motorPin2, HIGH);
  digitalWrite(motorPin1, LOW);
  delay(motorSpeed);

  // 1
  digitalWrite(motorPin4, HIGH);
  digitalWrite(motorPin3, HIGH);
  digitalWrite(motorPin2, LOW);
  digitalWrite(motorPin1, LOW);
  delay(motorSpeed);
}

void fullstep() {
// 1
digitalWrite(motorPin4, HIGH);
digitalWrite(motorPin3, HIGH);
digitalWrite(motorPin2, LOW);
digitalWrite(motorPin1, LOW);
delay(motorSpeed);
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
delay(motorSpeed);
// 4
digitalWrite(motorPin4, HIGH);
digitalWrite(motorPin3, LOW);
digitalWrite(motorPin2, LOW);
digitalWrite(motorPin1, HIGH);
delay(motorSpeed);
 }