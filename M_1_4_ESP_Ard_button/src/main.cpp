#include <Arduino.h>

// Визначаємо цифровий пін, до якого підключимо зовнішній світлодіод.
// Суфікс _OUT одразу підказує, що цей пін працює на вихід.
#define GPIO_IN_15 15 // макрос
#define GPIO_IN_16 16 // макрос
#define GPIO_IN_17 17 // макрос

void setup()
{
  // Ініціалізація послідовного інтерфейсу для відладки
  Serial.begin(115200);
  delay(1000); // Очікування стабілізації Serial

  Serial.printf("Total Heap: %.2f KB\n", ESP.getHeapSize() / 1024.0);
  Serial.printf("Free Heap:  %.2f KB\n", ESP.getFreeHeap() / 1024.0);
  Serial.printf("Total PSRAM: %.2f MB\n", ESP.getPsramSize() / (1024.0 * 1024.0));
  Serial.printf("Free PSRAM:  %.2f MB\n", ESP.getFreePsram() / (1024.0 * 1024.0));
  Serial.printf("Flash Size:  %.2f MB\n", ESP.getFlashChipSize() / (1024.0 * 1024.0));

  // Налаштовуємо пін як вихід: OUTPUT-Push-Pull
  // pinMode(GPIO_OUT, OUTPUT);
  pinMode(GPIO_IN_15, INPUT);          // Встановити пін як цифровий вхід
  pinMode(GPIO_IN_16, INPUT_PULLUP);   // Вхід з внутрішнім pull-up резистором
  pinMode(GPIO_IN_17, INPUT_PULLDOWN); // Вхід з внутрішнім pull-down резистором
}

void loop()
{
  // digitalWrite(LED_OUT, HIGH); // Вмикаємо світлодіод (подаємо 3.3 В)
  // Serial.println("LED ON");
  // delay(1000); // Чекаємо 1 секунду (1000 мілісекунд)

  // digitalWrite(LED_OUT, LOW); // Вимикаємо світлодіод (подаємо 0 В)
  // Serial.println("LED OFF");
  // delay(1000); // Чекаємо 1 секунду
}
