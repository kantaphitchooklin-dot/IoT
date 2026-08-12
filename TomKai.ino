#include <MAX6675.h>

// =======================
// ESP32 Pin
// =======================
const uint8_t CS_PIN  = 35;
const uint8_t SO_PIN  = 26;
const uint8_t SCK_PIN = 32;

// MAX6675 Object
MAX6675 thermocouple(CS_PIN, SO_PIN, SCK_PIN);

void setup()
{
  Serial.begin(115200);

  delay(500);

  Serial.println("MAX6675 Temperature");
}

void loop()
{
  // อ่านข้อมูลจาก MAX6675
  int status = thermocouple.read();

  if (status == STATUS_OK)
  {
    float temp = thermocouple.getTemperature();

    Serial.print("Temperature : ");
    Serial.print(temp, 2);
    Serial.println(" °C");
  }
  else
  {
    Serial.print("Read Error : ");
    Serial.println(status);
  }

  // MAX6675 ใช้เวลาประมาณ 220 ms ต่อการแปลงค่า
  delay(250);
}