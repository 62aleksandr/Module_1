#include <Arduino.h>

// Native USB: PA11 - D"-"; PA12 - D"+";

#define LED_PIN PC13
#define BUTTON_PIN PA0

bool lastButtonState = HIGH; // Попередній стан кнопки
bool buttonState = HIGH;     // Поточний стан кнопки

void setup()
{
  pinMode(LED_PIN, OUTPUT_OPEN_DRAIN);
  digitalWrite(LED_PIN, HIGH); // Одразу вимикаємо світлодіод при старті

  pinMode(BUTTON_PIN, INPUT_PULLUP); // Вмикаємо внутрішню підтяжку до 3.3В (важливо для кнопки KEY на PA0)

  Serial.begin(115200);
  delay(1000);
}

void loop()
{
  buttonState = digitalRead(BUTTON_PIN);

  // Момент натискання кнопки (перехід з HIGH в LOW)
  if (lastButtonState == HIGH && buttonState == LOW)
  {
    digitalWrite(LED_PIN, LOW); // Вмикаємо світлодіод
    Serial.println("LED ON");
  }
  // Момент відпускання кнопки (перехід з LOW в HIGH)
  else if (lastButtonState == LOW && buttonState == HIGH)
  {
    digitalWrite(LED_PIN, HIGH); // Вимикаємо світлодіод
    Serial.println("LED OFF");
  }

  lastButtonState = buttonState; // Зберігаємо поточний стан для наступного циклу
  delay(50);                     // Невелика затримка від брязкоту контактів (50 мс замість 500 мс)
}