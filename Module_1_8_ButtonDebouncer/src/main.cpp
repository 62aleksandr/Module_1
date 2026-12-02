#include <Arduino.h>

// #define BUTTON_PIN 16
#define BUTTON_PIN 0

// Лічильник натискань кнопки
uint32_t pressCount = 0;
// Поточний стабільний стан кнопки
bool stableState = HIGH;
// Попереднє миттєве значення кнопки
bool lastReading = HIGH;
// Час останньої зміни стану
unsigned long t0 = 0;

// Час антидребезгу (мс)
const uint32_t FILTER_TIME = 30;

bool debounceButton();

void setup()
{
  Serial.begin(115200);

  // Кнопка підключена до GND
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop()
{
  if (debounceButton())
  {
    pressCount++;

    Serial.print("Count = ");
    Serial.println(pressCount);
  }
}

bool debounceButton()
{
  bool currentReading = digitalRead(BUTTON_PIN);
  if (currentReading != lastReading)
  {
    t0 = millis();
  }
  if ((millis() - t0) > FILTER_TIME)
  {
    if (currentReading != stableState)
    {
      stableState = currentReading;
      lastReading = currentReading;

      if (stableState == LOW)
      {
        return true; // кнопка нажата
      }
    }
  }

  lastReading = currentReading;

  return false;
}
