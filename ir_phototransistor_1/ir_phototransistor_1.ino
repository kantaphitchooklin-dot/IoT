// 4 digit 7 segment display 
int led1=11;
int segmentA = A0;
int segmentB = A1;
int segmentC = A2;
int segmentD = 2;
int segmentE = 4;
int segmentF = 7;
int segmentG = 8;
int segmentDP = 13;
int digit1 = 5;
int digit2 = 6;
int digit3 = 9;
int digit4 = 10;
int digit = 0;
int range = A3;
 
void setup()  
{                 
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
  pinMode(led1,OUTPUT);
  Serial.begin(115200);
} 
 
void loop()  
{     
    range = analogRead(A3);
    //Serial.print("A4 = ");
    //Serial.println(range);
    digitalWrite(digit4,HIGH);
    displayNumber(); 
} 
 
void displayNumber()  
{
  if (range <= 600){  
      {  
        displaySegment(digit);    // แสดงผลบน 7-Segment ขนาด 1 หลัก             
        delay(500);     // หน่วงเวลา 0.5 วินาที 
        digit++;
        Serial.println(digit);
        if(digit >= 6){ //   = O
          bool state = true;
          displaySegment(digit); //  O
          for(int i = 0; i<6;i++){
            digitalWrite(led1, state);
            delay(500);
            state = !state;
          }
          digit = 0;
          displaySegment(0);    // แสดงผลบน 7-Segment ขนาด 1 หลัก     
        }
        else{
          digitalWrite(led1,LOW);
        }
      }
  } 
  else{
        displaySegment(digit);    // แสดงผลบน 7-Segment ขนาด 1 หลัก             
       
  }
  }
    
 
void displaySegment(int numberToDisplay)  
{ 
  switch (numberToDisplay) 
    { 
    case 0:      // แสดงผลเลข 0 
      digitalWrite(segmentA, HIGH); 
      digitalWrite(segmentB, HIGH); 
      digitalWrite(segmentC, HIGH); 
      digitalWrite(segmentD, HIGH); 
      digitalWrite(segmentE, HIGH); 
      digitalWrite(segmentF, HIGH); 
      digitalWrite(segmentG, LOW); 
      break; 

    case 1:      // แสดงผลเลข 1 
      digitalWrite(segmentA, LOW); 
      digitalWrite(segmentB, HIGH); 
      digitalWrite(segmentC, HIGH); 
      digitalWrite(segmentD, LOW); 
      digitalWrite(segmentE, LOW); 
      digitalWrite(segmentF, LOW); 
      digitalWrite(segmentG, LOW); 
      break; 
   
    case 2:      // แสดงผลเลข 2 
      digitalWrite(segmentA, HIGH); 
      digitalWrite(segmentB, HIGH); 
      digitalWrite(segmentC, LOW); 
      digitalWrite(segmentD, HIGH); 
      digitalWrite(segmentE, HIGH); 
      digitalWrite(segmentF, LOW); 
      digitalWrite(segmentG, HIGH); 
      break; 
   
    case 3:      // แสดงผลเลข 3 
      digitalWrite(segmentA, HIGH); 
      digitalWrite(segmentB, HIGH); 
      digitalWrite(segmentC, HIGH); 
      digitalWrite(segmentD, HIGH); 
      digitalWrite(segmentE, LOW); 
      digitalWrite(segmentF, LOW); 
      digitalWrite(segmentG, HIGH); 
      break;

    case 4:      // แสดงผลเลข 4 
      digitalWrite(segmentA, LOW); 
      digitalWrite(segmentB, HIGH); 
      digitalWrite(segmentC, HIGH); 
      digitalWrite(segmentD, LOW); 
      digitalWrite(segmentE, LOW); 
      digitalWrite(segmentF, HIGH); 
      digitalWrite(segmentG, HIGH); 
      break; 

    case 5:      // แสดงผลเลข 5 
      digitalWrite(segmentA, HIGH); 
      digitalWrite(segmentB, LOW); 
      digitalWrite(segmentC, HIGH); 
      digitalWrite(segmentD, HIGH); 
      digitalWrite(segmentE, LOW); 
      digitalWrite(segmentF, HIGH); 
      digitalWrite(segmentG, HIGH); 
      break;

    case 6:      // แสดงผลเลข 6 
      digitalWrite(segmentA, HIGH); 
      digitalWrite(segmentB, LOW); 
      digitalWrite(segmentC, HIGH); 
      digitalWrite(segmentD, HIGH); 
      digitalWrite(segmentE, HIGH); 
      digitalWrite(segmentF, HIGH); 
      digitalWrite(segmentG, HIGH); 
      break; 

    case 7:      // แสดงผลเลข 7 
      digitalWrite(segmentA, HIGH); 
      digitalWrite(segmentB, HIGH); 
      digitalWrite(segmentC, HIGH); 
      digitalWrite(segmentD, LOW); 
      digitalWrite(segmentE, LOW); 
      digitalWrite(segmentF, LOW); 
      digitalWrite(segmentG, LOW); 
      break; 

    case 8:      // แสดงผลเลข 8 
      digitalWrite(segmentA, HIGH); 
      digitalWrite(segmentB, HIGH); 
      digitalWrite(segmentC, HIGH); 
      digitalWrite(segmentD, HIGH); 
      digitalWrite(segmentE, HIGH); 
      digitalWrite(segmentF, HIGH); 
      digitalWrite(segmentG, HIGH); 
      break;

    case 9:      // แสดงผลเลข 9 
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