#include <driver/i2s.h>

// Определение пинов для ESP32-S3
#define I2S_SCK 12
#define I2S_WS 13
#define I2S_SD 11

// Настройки аудио
#define SAMPLE_RATE 16000 // Частота дискретизации (16 кГц оптимально для голоса)
#define SAMPLE_BITS 32    // INMP441 выдает данные в формате 32-бит (фактически 24-бит с заполнением)

void setup()
{
  Serial.begin(115200);
  while (!Serial)
    ; // Ожидание включения монитора порта

  Serial.println("Инициализация I2S...");

  // Настройка конфигурации I2S под новый драйвер Arduino Core 3.x
  I2S.setPins(I2S_SCK, I2S_WS, -1, I2S_SD, -1); // SCK, WS, text_out, data_in, mclk

  // Запуск I2S в режиме чтения стандартного формата (PHILIPS/стандартный I2S)
  if (!I2S.begin(I2S_MODE_STD, SAMPLE_RATE, SAMPLE_BITS, I2S_SLOT_LEFT, I2S_DATA_BIT_WIDTH_32BIT))
  {
    Serial.println("Ошибка: не удалось запустить I2S!");
    while (1)
      ; // Стоп-экран при ошибке
  }

  Serial.println("I2S успешно запущен. Чтение данных...");
}

void loop()
{
  // Буфер для чтения сэмплов (32-битные значения для INMP441)
  int32_t sample = 0;

  // Читаем один сэмпл (размер в байтах: 4 байта = 32 бита)
  size_t bytesRead = I2S.readBytes((char *)&sample, sizeof(sample));

  if (bytesRead > 0)
  {
    // Сдвигаем данные, так как INMP441 выдает 24-битное аудио внутри 32-битного контейнера
    sample >>= 14;

    // Выводим значение в плоттер для визуализации звуковой волны
    Serial.println(sample);
  }
}