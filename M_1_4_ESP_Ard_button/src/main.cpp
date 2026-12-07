#include <Arduino.h>

#define GPIO_IN_15 15 // макрос
#define GPIO_IN_16 16 // макрос
#define GPIO_IN_17 17 // макрос

bool buttonState;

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
  // Зчитування стану GPIO_IN_15
  buttonState = digitalRead(GPIO_IN_15);
  printf("GPIO_IN_15: %s\n", buttonState ? "HIGH" : "LOW");

  // Зчитування стану GPIO_IN_16
  buttonState = digitalRead(GPIO_IN_16);
  printf("GPIO_IN_16: %s\n", buttonState ? "HIGH" : "LOW");

  // Зчитування стану GPIO_IN_17
  buttonState = digitalRead(GPIO_IN_17);
  printf("GPIO_IN_17: %s\n", buttonState ? "HIGH" : "LOW");

  delay(2000); // Затримка 1 секунда
}
