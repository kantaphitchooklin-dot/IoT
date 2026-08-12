int led9  = 9;
int led10 = 10;
int led11 = 11;

void setup() {
  pinMode(led9 ,OUTPUT);
  pinMode(led10 ,OUTPUT);
  pinMode(led11 ,OUTPUT);
  Serial.begin(115200);
}

void loop() 
{  
  int Temp = analogRead(A0);
  Serial.println(Temp);

  if (Temp < 200)
  {
    digitalWrite(led9, LOW);
    digitalWrite(led10 ,LOW);
    digitalWrite(led11 ,HIGH);
    delay(100);
  }
  else
  if (Temp < 300) 
    {
    digitalWrite(led9, LOW);
    digitalWrite(led10 ,HIGH);
    digitalWrite(led11 ,LOW);
    delay(100);
  }
  else
  if (Temp < 450)
  {
    digitalWrite(led9, HIGH);
    digitalWrite(led10 ,LOW);
    digitalWrite(led11 ,LOW);
    delay(100);
  }
  else
  if (Temp < 600)
  {
    digitalWrite(led9, HIGH);
    digitalWrite(led10 ,HIGH);
    digitalWrite(led11 ,LOW);
    delay(100);
  }
  else
  if (Temp < 750)
  {
    digitalWrite(led9, HIGH);
    digitalWrite(led10 ,LOW);
    digitalWrite(led11 ,HIGH);
    delay(100);
  }
  else
  if (Temp < 800)
  {
    digitalWrite(led9, LOW);
    digitalWrite(led10 ,HIGH);
    digitalWrite(led11 ,HIGH);
    delay(100);
  }
  else{
    digitalWrite(led9, HIGH);
    digitalWrite(led10 ,HIGH);
    digitalWrite(led11 ,HIGH);
    delay(100);
  }
}
