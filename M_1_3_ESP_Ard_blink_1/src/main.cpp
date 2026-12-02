#include <Arduino.h>

// Визначаємо цифровий пін, до якого підключимо зовнішній світлодіод.
// Суфікс _OUT одразу підказує, що цей пін працює на вихід.
#define LED_OUT 15 // макрос

void setup()
{
  Serial.begin(115200);
  // Налаштовуємо пін як вихід: OUTPUT - Open Drain
  pinMode(LED_OUT, OUTPUT_OPEN_DRAIN);
}

void loop()
{
  digitalWrite(LED_OUT, HIGH); // Вмикаємо світлодіод (подаємо 3.3 В)
  Serial.println("LED ON");
  delay(1000); // Чекаємо 1 секунду (1000 мілісекунд)

  digitalWrite(LED_OUT, LOW); // Вимикаємо світлодіод (подаємо 0 В)
  Serial.println("LED OFF");
  delay(1000); // Чекаємо 1 секунду
}
