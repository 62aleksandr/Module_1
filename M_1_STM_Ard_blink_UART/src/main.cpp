#include <Arduino.h>

// PA9 (TX на BlackPill) → RX на USB-TTL
// PA10 (RX на BlackPill) → TX на USB-TTL
// GND (на BlackPill) → GND на USB-TTL

#define LED_PIN PC13

void setup()
{
  pinMode(LED_PIN, OUTPUT_OPEN_DRAIN);
  Serial.begin(115200);
  // Serial.setRx(PA10);
  // Serial.setTx(PA9);
  delay(1000);
}

void loop()
{
  digitalWrite(LED_PIN, LOW);
  Serial.println("LED ON");
  delay(500);

  digitalWrite(LED_PIN, HIGH);
  Serial.println("LED OFF");
  delay(500);
}