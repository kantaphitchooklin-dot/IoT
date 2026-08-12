#include "PinDefinitionsAndMore.h"
#include <IRremote.hpp> // Include the library
uint16_t sAddress = 0x01A2;
uint16_t sCommand = 0x0CB34;
uint8_t sRepeats= 0;
void setup()
{ pinMode(LED_BUILTIN, OUTPUT); // LED pin Serial.begin(9600); IrSender.begin(); // Start with IR_SEND_PIN disableLEDFeedback(); // Disable feedback LED at default feedback LED pin
}
void loop() {
if (Serial.read() != -1)
{
Serial.println();
Serial.print("Send IR signals at pin ");
Serial.println(IR_SEND_PIN);
Serial.print("Send Protocol=NEC : address=");
Serial.print(sAddress, HEX);
Serial.print(", command=");
Serial.print(sCommand, HEX);
Serial.print(", repeats=");
Serial.println(sRepeats);
IrSender.sendNEC(sAddress, sCommand, sRepeats);
delay(100);
}
}