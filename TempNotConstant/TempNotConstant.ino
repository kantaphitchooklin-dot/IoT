#define THERMISTOR A1
#define R0 10000
#define B 3435
#define R1 10000

const float T0_K = 25 + 273.15;
const uint8_t NUM_SAMPLES = 10;

void setup() {
  Serial.begin(115200);
}

void loop() {


  float adcSum = 0;
  for (uint8_t i = 0; i < NUM_SAMPLES; i++) {
    adcSum += analogRead(THERMISTOR);
    delay(10);
  }
  float adcAvg = adcSum / NUM_SAMPLES;

  float R = R1 * adcAvg / (1023 - adcAvg);

  float invT = (1.0 / T0_K) + (1.0 / B) * log(R / R0);
  float tempK = 1.0 / invT;
  float tempC = tempK - 273.15;

  Serial.print("ADC avg : "); Serial.println(adcAvg, 0);
  Serial.print("R (ohm) : "); Serial.println(R, 1);
  Serial.print("Temp (°C) : "); Serial.println(tempC, 2);
  Serial.println();
  delay(500);

}
