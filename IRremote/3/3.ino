#include <IRremote.hpp>
#define IR_RECEIVE_PIN 11  // IR receiver pin 11

void setup() {
  Serial.begin(115200);                                     // Message will be sent to PC
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);  // Start the receiver
}

void loop() {
  if (IrReceiver.decode())  // Received IR signal
  {
    switch (IrReceiver.decodedIRData.protocol) {
      case NEC: Serial.print("NEC: "); break;
      case SONY: Serial.print("SONY: "); break;
      case SHARP: Serial.print("SHARP: "); break;
      case PANASONIC: Serial.print("PANASONIC: "); break;
      case JVC: Serial.print("JVC: "); break;
      case RC5: Serial.print("Philips RC5: "); break;
      case RC6: Serial.print("Philips RC6: "); break;
      case DENON: Serial.print("DENON: "); break;
      case SAMSUNG: Serial.print("SAMSUNG: "); break;
      case LG: Serial.print("LG: "); break;
      case UNKNOWN: Serial.print("UNKNOWN: "); break;
    }

    switch (IrReceiver.decodedIRData.decodedRawData)  // Remote IR codes
    {
      case 0xE51AFF00: Serial.print("OK "); break;
      case 0xA55AFF00: Serial.print("LEFT "); break;
      case 0xE41BFF00: Serial.print("RIGHT "); break;
      case 0xF906FF00: Serial.print("FORWARD "); break;
      case 0xE916FF00: Serial.print("REVERSE "); break;
      case 0xAD52FF00: Serial.print("1 "); break;
      case 0xAF50FF00: Serial.print("2 "); break;
      case 0xEF10FF00: Serial.print("3 "); break;
      case 0xA956FF00: Serial.print("4 "); break;
      case 0xAB54FF00: Serial.print("5 "); break;
      case 0xEB14FF00: Serial.print("6 "); break;
      case 0xB14EFF00: Serial.print("7 "); break;
      case 0xB34CFF00: Serial.print("8 "); break;
      case 0xF30CFF00: Serial.print("9 "); break;
      case 0xF00FFF00: Serial.print("0 "); break;
      case 0xBA45FF00: Serial.print("MENU "); break;
      case 0xFA05FF00: Serial.print("EXIT "); break;
      case 0xA659FF00: Serial.print("STANDBY ");break;
      case 0xF807FF00: Serial.print("REPEAT ");break;

      default: Serial.print("other button ");
    }

    Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX);  // Print raw data
    IrReceiver.resume();                                           // Enable receiving of the next value
  }
}