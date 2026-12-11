#include <Arduino.h>

// Класичний захист від брязкоту --
#define BUTTON_IN 16
int count = 0;

int buttonState = HIGH;                 // Стан кнопки
int lastReading = HIGH;                 // Попереднє зчитане значення кнопки
unsigned long lastDebounceTime = 0;     // Час початку відліку антибрязкоту
const unsigned long debounceDelay = 50; // Час стабілізації (50 мс)

void setup()
{
  Serial.begin(115200);
  delay(1000);
  Serial.println("Button Pressed! 10 раз...");

  pinMode(BUTTON_IN, INPUT_PULLUP);
}

void loop()
{
  // 1. Зчитуємо поточний стан кнопки
  int reading = digitalRead(BUTTON_IN);

  // 2. Якщо сигнал змінився — скидаємо таймер
  if (reading != lastReading)
  {
    lastDebounceTime = millis();
  }

  // 3. Перевіряємо, чи пройшов час антибрязкоту
  if ((millis() - lastDebounceTime) > debounceDelay)
  {

    // 4. Якщо стан кнопки стабільний — оновлюємо стан
    if (reading != buttonState)
    {
      buttonState = reading;

      // 5. Якщо кнопка натиснута (LOW) — збільшуємо лічильник
      if (buttonState == LOW)
      {
        count++;
        count = (count % 10);

        Serial.print("Button Pressed! Count: ");
        Serial.println(count + 1);
      }
    }
  }
  // 6. Зберігаємо поточне зчитане
  lastReading = reading;
}
