#include "Arduino_LED_Matrix.h"

ArduinoLEDMatrix matrix;

void setup() {
  matrix.begin();
}

const uint32_t smile[] = {
  0x402801ff,
  0xfb9d8019,
  0x09891462,
};
const uint32_t bored[] = {
  0x402801B9,
  0xD9098018,
  0x61891492,
};

void loop() {
  matrix.loadFrame(smile);
  delay(500);
  matrix.loadFrame(bored);
  delay(500);
}
