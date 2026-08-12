#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);  // I2C address 0x27, 16 column and 2 rows

#include "DHT.h"
#define DHTPIN 2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

int buzzerPin = 6;

void setup() {
  lcd.init();  // initialize the lcd
  lcd.backlight();
  Serial.begin(9600);
  Serial.println(F("DHTxx test!"));
  dht.begin();
}
void loop() {
  float h = dht.readHumidity();     //อ่านค่าความชื ้นมาเก็บในตัวแปร h
  float t = dht.readTemperature();  //อ่านค่าอุณหภูมิมาเก็บในตัวแปร t

  lcd.clear();  // clear display
  lcd.setCursor(0, 0);
  lcd.print("Temp = ");
  lcd.print(t);
  lcd.print(" C");

  lcd.setCursor(0, 1);
  lcd.print("Humid = ");
  lcd.print(h);
  lcd.print(" %");
  delay(2000);

  if (t >50 || h > 80) {

    tone(buzzerPin, 1000);  // ส่งเสียง 1 kHz
    delay(1000);            // รอ 1 วินาที
    noTone(buzzerPin);      // หยุดเสียง
    delay(1000);            // รอ 1 วินาที
    lcd.clear();
    lcd.setCursor(2, 0);
    lcd.print(" TEMP ALERT !!");
    delay(2000);
  }

  delay(2000);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Kantaphit");
  lcd.setCursor(0, 1);
  lcd.print("68010070");
  delay(2000);
}