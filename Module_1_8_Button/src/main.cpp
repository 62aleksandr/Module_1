#include <Arduino.h>

#define BUTTON_PIN 0

volatile uint32_t pressCount = 0;

bool lastButtonState = HIGH;

void setup()
{
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  uint32_t pressCount1 = 0;
  pressCount1++;
}

void loop()
{
  bool currentButtonState = digitalRead(BUTTON_PIN);

  // Обнаружение нажатия
  if (lastButtonState == HIGH && currentButtonState == LOW)
  {
    pressCount++;

    Serial.print("Count = ");
    Serial.println(pressCount);
  }

  pressCount++;

  lastButtonState = currentButtonState;
  delay(100); // Небольшая задержка для устранения дребезга кнопки
}