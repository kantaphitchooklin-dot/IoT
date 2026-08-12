#include <IRremote.hpp>
#include <Arduino_LED_Matrix.h>

#define IR_RECEIVE_PIN 11
ArduinoLEDMatrix matrix;

// 7-segment display pins
#define digit1 10
#define digit2 9
#define digit3 6
#define digit4 5
#define segmentA A0
#define segmentB A1
#define segmentC A2
#define segmentD 2
#define segmentE 4
#define segmentF 7
#define segmentG 8
#define segmentDP 13

// 7-segment HEX pattern
byte digitsHex[16][7] = {
  { 1,1,1,1,1,1,0 },  // 0
  { 0,1,1,0,0,0,0 },  // 1
  { 1,1,0,1,1,0,1 },  // 2
  { 1,1,1,1,0,0,1 },  // 3
  { 0,1,1,0,0,1,1 },  // 4
  { 1,0,1,1,0,1,1 },  // 5
  { 1,0,1,1,1,1,1 },  // 6
  { 1,1,1,0,0,0,0 },  // 7
  { 1,1,1,1,1,1,1 },  // 8
  { 1,1,1,1,0,1,1 },  // 9
  { 1,1,1,0,1,1,1 },  // A
  { 0,0,1,1,1,1,1 },  // b
  { 1,0,0,1,1,1,0 },  // C
  { 0,1,1,1,1,0,1 },  // d
  { 1,0,0,1,1,1,1 },  // E
  { 1,0,0,0,1,1,1 }   // F
};

// Function: show a single digit
void showDigit(int digitPin, int hexValue, bool showDP) {
  digitalWrite(digit1, LOW);
  digitalWrite(digit2, LOW);
  digitalWrite(digit3, LOW);
  digitalWrite(digit4, LOW);
  digitalWrite(digitPin, HIGH);

  digitalWrite(segmentA, digitsHex[hexValue][0]);
  digitalWrite(segmentB, digitsHex[hexValue][1]);
  digitalWrite(segmentC, digitsHex[hexValue][2]);
  digitalWrite(segmentD, digitsHex[hexValue][3]);
  digitalWrite(segmentE, digitsHex[hexValue][4]);
  digitalWrite(segmentF, digitsHex[hexValue][5]);
  digitalWrite(segmentG, digitsHex[hexValue][6]);
  digitalWrite(segmentDP, showDP ? HIGH : LOW);
}

// Bitmaps for LED Matrix
const uint32_t ok_bitmap[8]      = { 0x3244a, 0x84b04a83, 0x24000000 };
const uint32_t left_bitmap[8]    = { 0x10020, 0x7f02001, 0x0 };
const uint32_t right_bitmap[8]   = { 0x800, 0x41fe0040, 0x8000000 };
const uint32_t forward_bitmap[8] = { 0x400e, 0x1500400, 0x40040000 };
const uint32_t reverse_bitmap[8] = { 0x4004, 0x401500, 0xe0040000 };
const uint32_t num0_bitmap[8]    = { 0x6009010, 0x81081080, 0x90060000 };
const uint32_t num1_bitmap[8]    = { 0x600a012, 0x200200, 0x20020000 };
const uint32_t num2_bitmap[8]    = { 0xe011011, 0x200400, 0x801f0000 };
const uint32_t num3_bitmap[8]    = { 0xe011001, 0x200101, 0x100e0000 };
const uint32_t num4_bitmap[8]    = { 0x3005009, 0x1f80100, 0x10010000 };
const uint32_t num5_bitmap[8]    = { 0x1f010010, 0x1f00100, 0x101f0000 };
const uint32_t num6_bitmap[8]    = { 0xe011010, 0x1f01101, 0x100e0000 };
const uint32_t num7_bitmap[8]    = { 0x1f800801, 0x200400, 0x80100000 };
const uint32_t num8_bitmap[8]    = { 0xe011011, 0xe01101, 0x100e0000 };
const uint32_t num9_bitmap[8]    = { 0xe011, 0x1100f00, 0x10010000 };

// Variables
unsigned long currentCode = 0;
const uint32_t* currentBitmap = nullptr;
byte hexDigits[4] = { 0, 0, 0, 0 };
unsigned long lastRefresh = 0;

void setup() {
  Serial.begin(115200);
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
  matrix.begin();

  pinMode(digit1, OUTPUT); pinMode(digit2, OUTPUT);
  pinMode(digit3, OUTPUT); pinMode(digit4, OUTPUT);
  pinMode(segmentA, OUTPUT); pinMode(segmentB, OUTPUT);
  pinMode(segmentC, OUTPUT); pinMode(segmentD, OUTPUT);
  pinMode(segmentE, OUTPUT); pinMode(segmentF, OUTPUT);
  pinMode(segmentG, OUTPUT); pinMode(segmentDP, OUTPUT);
}

void loop() {
  // รับ IR signal
  if (IrReceiver.decode()) {
    currentCode = IrReceiver.decodedIRData.decodedRawData;
    IrReceiver.resume();

    // Convert to 4-digit HEX
    unsigned long code = currentCode;
    for (int i = 0; i < 4; i++) {
      hexDigits[3 - i] = code & 0xF;
      code >>= 4;
    }

    // เลือกภาพที่จะแสดง
    switch (currentCode) {
      case 0xE51AFF00: currentBitmap = ok_bitmap; break;
      case 0xA55AFF00: currentBitmap = left_bitmap; break;
      case 0xE41BFF00: currentBitmap = right_bitmap; break;
      case 0xF906FF00: currentBitmap = forward_bitmap; break;
      case 0xE916FF00: currentBitmap = reverse_bitmap; break;
      case 0xF00FFF00: currentBitmap = num0_bitmap; break;
      case 0xAD52FF00: currentBitmap = num1_bitmap; break;
      case 0xAF50FF00: currentBitmap = num2_bitmap; break;
      case 0xEF10FF00: currentBitmap = num3_bitmap; break;
      case 0xA956FF00: currentBitmap = num4_bitmap; break;
      case 0xAB54FF00: currentBitmap = num5_bitmap; break;
      case 0xEB14FF00: currentBitmap = num6_bitmap; break;
      case 0xB14EFF00: currentBitmap = num7_bitmap; break;
      case 0xB34CFF00: currentBitmap = num8_bitmap; break;
      case 0xF30CFF00: currentBitmap = num9_bitmap; break;
    }

    Serial.print("IR Code: ");
    Serial.println(currentCode, HEX);
  }

  // แสดงเลขบน 7-segment ทุก 2ms (multiplex)
  if (millis() - lastRefresh > 2) {
    static byte digit = 0;
    byte digitPins[4] = { digit1, digit2, digit3, digit4 };
    showDigit(digitPins[digit], hexDigits[digit], false);
    digit = (digit + 1) % 4;
    lastRefresh = millis();
  }

  // แสดง bitmap บน LED Matrix
  if (currentBitmap != nullptr) {
    matrix.loadFrame(currentBitmap);
  } // <-- ปิด if

} // <-- ปิด void loop

