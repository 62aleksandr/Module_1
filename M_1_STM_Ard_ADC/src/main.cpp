#include <Arduino.h>

// Native USB: PA11 - D"-"; PA12 - D"+";

#define analogPin PA0 // (PA0..PA7, PB0, PB1)
#define VREF 3.3
#define ADC_RESOLUTION 4095.0

void setup()
{
  Serial.begin(115200);
  delay(100);
  analogReadResolution(12); // АЦП 12 бит (0..4095)
}

void loop()
{
  int rawValue = analogRead(analogPin);
  //  rawValue -> V
  float voltage = rawValue * (VREF / ADC_RESOLUTION);

  Serial.print("ADC: ");
  Serial.print(rawValue);
  Serial.print(" | Voltage: ");
  Serial.print(voltage, 3);
  Serial.println(" V");

  delay(200);
}