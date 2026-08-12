#include "Arduino_LED_Matrix.h"  // Include the LED_Matrix library
ArduinoLEDMatrix matrix;         // Create an instance of the ArduinoLEDMatrix class
// 4 digit 7 segment display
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

const uint32_t namethai[][4] = {
	{
		0x200300,
		0x10020,
		0x2002002,
		66
	},
	{
		0x800f00,
		0x70080,
		0x8008008,
		66
	},
	{
		0x2003e00,
		0x1c0220,
		0x22022022,
		66
	},
	{
		0x4007c00,
		0x390450,
		0x45045045,
		66
	},
	{
		0x800f800,
		0x7208a0,
		0x8a08b08a,
		66
	},
	{
		0x2003e000,
		0x1ca22a2,
		0x2a22d22a,
		66
	},
	{
		0x800f8000,
		0x7298a98,
		0xa98b58a9,
		66
	},
	{
		0xe0000,
		0xca62a52,
		0xa52d62a4,
		66
	},
	{
		0x80000,
		0x29ba95a,
		0x95b59a91,
		66
	},
	{
		0x100,
		0xa6da55a,
		0x55d65a45,
		66
	},
	{
		0x300700,
		0x9b49549,
		0x55596914,
		66
	},
	{
		0xe01f00,
		0x6d15515,
		0x5565b451,
		66
	},
	{
		0x3807c00,
		0xb455455,
		0x5596d145,
		66
	},
	{
		0xe01f000,
		0xd155165,
		0x555b5517,
		66
	},
	{
		0x3807c000,
		0x24554595,
		0x556d545d,
		66
	},
	{
		0xe00f0000,
		0x81571655,
		0x55b55175,
		66
	},
	{
		0x801c0202,
		0x355d5955,
		0x55d555d7,
		66
	}
};

void setup() {
	pinMode(segmentA, OUTPUT);
	pinMode(segmentB, OUTPUT);
	pinMode(segmentC, OUTPUT);
	pinMode(segmentD, OUTPUT);
	pinMode(segmentE, OUTPUT);
	pinMode(segmentF, OUTPUT);
	pinMode(segmentG, OUTPUT);
	pinMode(segmentDP, OUTPUT);
	//pinMode(12,INPUT_PULLUP);
	pinMode(digit1, OUTPUT);
	pinMode(digit2, OUTPUT);
	pinMode(digit3, OUTPUT);
	pinMode(digit4, OUTPUT);

	// เปลี่ยน delay ทุก frame เป็น 200ms
	for (int i = 0; i < sizeof(frames) / sizeof(frames[0]); i++) {
		((uint32_t*)frames[i])[3] = 600;
	}

	matrix.loadSequence(frames);
	matrix.begin();
	matrix.play(true);
}
void loop() {
	displayNumber();
}

void displayNumber() {
	for (int digit = 4; digit <= 9; digit++) {
		switch (digit) {
      case 4:
        digitalWrite(digit1, HIGH);
        break;
      case 5:
        digitalWrite(digit1, HIGH);
        break;
      case 6:
        digitalWrite(digit1, HIGH);
        break;
      case 7:
        digitalWrite(digit1, HIGH);
        break;
			case 8:
        digitalWrite(digit1, HIGH);
        break;
			case 9:
        digitalWrite(digit1, HIGH);
        break;
    }
    displaySegment(digit);  // แสดงผลบน 7-Segment ขนาด 1 หลัก
    delay(600);             // หน่วงเวลา 0.02 วินาที สับจาก digit 1-4 เร็วมากจนมองไม่เห็น
    digitalWrite(digit1, LOW);
    digitalWrite(digit2, LOW);
    digitalWrite(digit3, LOW);
    digitalWrite(digit4, LOW);
    //}
  }
}

void displaySegment(int numberToDisplay) {
	switch (numberToDisplay) {
		case 1:  // แสดงผลเลข 1
			digitalWrite(segmentA, LOW);
			digitalWrite(segmentB, HIGH);
			digitalWrite(segmentC, HIGH);
			digitalWrite(segmentD, LOW);
			digitalWrite(segmentE, LOW);
			digitalWrite(segmentF, LOW);
			digitalWrite(segmentG, LOW);

			break;

		case 2:  // แสดงผลเลข 2
			digitalWrite(segmentA, HIGH);
			digitalWrite(segmentB, HIGH);
			digitalWrite(segmentC, LOW);
			digitalWrite(segmentD, HIGH);
			digitalWrite(segmentE, HIGH);
			digitalWrite(segmentF, LOW);
			digitalWrite(segmentG, HIGH);
			break;

		case 3:  // แสดงผลเลข 3
			digitalWrite(segmentA, HIGH);
			digitalWrite(segmentB, HIGH);
			digitalWrite(segmentC, HIGH);
			digitalWrite(segmentD, HIGH);
			digitalWrite(segmentE, LOW);
			digitalWrite(segmentF, LOW);
			digitalWrite(segmentG, HIGH);
			break;
		case 4:  // แสดงผลเลข 3
			digitalWrite(segmentA, LOW);
			digitalWrite(segmentB, HIGH);
			digitalWrite(segmentC, HIGH);
			digitalWrite(segmentD, LOW);
			digitalWrite(segmentE, LOW);
			digitalWrite(segmentF, HIGH);
			digitalWrite(segmentG, HIGH);
			break;
		case 5:  // แสดงผลเลข 3
			digitalWrite(segmentA, HIGH);
			digitalWrite(segmentB, LOW);
			digitalWrite(segmentC, HIGH);
			digitalWrite(segmentD, HIGH);
			digitalWrite(segmentE, LOW);
			digitalWrite(segmentF, HIGH);
			digitalWrite(segmentG, HIGH);
			break;
		case 6:  // แสดงผลเลข 3
			digitalWrite(segmentA, HIGH);
			digitalWrite(segmentB, LOW);
			digitalWrite(segmentC, HIGH);
			digitalWrite(segmentD, HIGH);
			digitalWrite(segmentE, HIGH);
			digitalWrite(segmentF, HIGH);
			digitalWrite(segmentG, HIGH);
			break;
		case 7:  // แสดงผลเลข 3
			digitalWrite(segmentA, HIGH);
			digitalWrite(segmentB, HIGH);
			digitalWrite(segmentC, HIGH);
			digitalWrite(segmentD, LOW);
			digitalWrite(segmentE, LOW);
			digitalWrite(segmentF, LOW);
			digitalWrite(segmentG, LOW);
			break;

		case 8:  // แสดงผลเลข 3
			digitalWrite(segmentA, HIGH);
			digitalWrite(segmentB, HIGH);
			digitalWrite(segmentC, HIGH);
			digitalWrite(segmentD, HIGH);
			digitalWrite(segmentE, HIGH);
			digitalWrite(segmentF, HIGH);
			digitalWrite(segmentG, HIGH);
			break;
		case 9:  // แสดงผลเลข 3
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