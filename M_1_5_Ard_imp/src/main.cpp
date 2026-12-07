#include <Arduino.h>

#define OUT_PIN 17

#define ON_MS 1
#define OFF_MS 3

void setup()
{
  pinMode(OUT_PIN, OUTPUT);
  digitalWrite(OUT_PIN, LOW);
}

void loop()
{
  digitalWrite(OUT_PIN, HIGH);
  delay(ON_MS);

  digitalWrite(OUT_PIN, LOW);
  delay(OFF_MS);
}