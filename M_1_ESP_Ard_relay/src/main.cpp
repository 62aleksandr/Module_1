#include <Arduino.h>

#define BUTTON_PIN 0
#define RELAY_16 16

bool relayState = false;
bool lastButtonState = HIGH; // Попередній стан кнопки
bool buttonState;            // Поточний стан кнопки

void setup()
{
  Serial.begin(115200);
  delay(1000);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(RELAY_16, OUTPUT);
  digitalWrite(RELAY_16, LOW); // Реле вимкнене (активний LOW)
}

void loop()
{
  buttonState = digitalRead(BUTTON_PIN);

  // Реагуємо ТІЛЬКИ на момент натискання (перехід з HIGH в LOW)
  if (lastButtonState == HIGH && buttonState == LOW)
  {
    relayState = !relayState; // Змінюємо стан на протилежний

    // Якщо relayState == true, подаємо LOW (вмикаємо), інакше HIGH (вимикаємо)
    digitalWrite(RELAY_16, relayState ? HIGH : LOW);

    Serial.println(relayState ? "Реле УВІМКНЕНО" : "Реле ВИМКНЕНО");
    delay(50); // Простий антидребезг при натисканні
  }

  lastButtonState = buttonState;
}