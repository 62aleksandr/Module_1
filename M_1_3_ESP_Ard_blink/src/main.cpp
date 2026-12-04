#include <Arduino.h>

// Визначаємо цифровий пін, до якого підключимо зовнішній світлодіод.
// Суфікс _OUT одразу підказує, що цей пін працює на вихід.
#define LED_OUT 15 // макрос

void setup()
{
  Serial.begin(115200);
  delay(1000); // пауза, чтобы успел открыться монитор порта по USB

  Serial.printf("Total Heap: %.2f KB\n", ESP.getHeapSize() / 1024.0);
  Serial.printf("Free Heap:  %.2f KB\n", ESP.getFreeHeap() / 1024.0);
  Serial.printf("Total PSRAM: %.2f MB\n", ESP.getPsramSize() / (1024.0 * 1024.0));
  Serial.printf("Free PSRAM:  %.2f MB\n", ESP.getFreePsram() / (1024.0 * 1024.0));
  Serial.printf("Flash Size:  %.2f MB\n", ESP.getFlashChipSize() / (1024.0 * 1024.0));

  // Налаштовуємо пін як вихід: OUTPUT-Push-Pull
  pinMode(LED_OUT, OUTPUT);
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
