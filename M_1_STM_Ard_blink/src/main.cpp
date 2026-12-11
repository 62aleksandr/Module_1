#include <Arduino.h>

// PA11 - D"-"; PA12 - D"+"; Native USB

#define LED_PIN PC13
#define BUTTON_PIN PA0 // макрос

void setup()
{
  pinMode(LED_PIN, OUTPUT_OPEN_DRAIN); // Налаштовуємо пін PC13 як вихід
  Serial.begin(115200);                // Ініціалізуємо віртуальний COM-порт
  delay(1000);
}

void loop()
{
  digitalWrite(LED_PIN, LOW); // LED_PIN ON
  Serial.println("LED ON");
  delay(500); // Очікуємо 0,5 секунди

  digitalWrite(LED_PIN, HIGH); // LED_PIN OFF
  Serial.println("LED OFF");
  delay(500); // Очікуємо 0,5 секунди
}