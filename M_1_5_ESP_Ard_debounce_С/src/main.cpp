#include "button.h"

#define BUTTON_16 16

Button button16 = {
    .pin = BUTTON_16,
    .debounceDelay = 50,
    .buttonState = HIGH,
    .lastReading = HIGH,
    .lastDebounceTime = 0};

int count = 0; // Лічильник

void update_print_count(int *counter, int max_count = 10)
{
  *counter = (*counter + 1) % max_count;

  Serial.print("Button Pressed! Count: ");
  Serial.println(*counter + 1);
}

void setup()
{
  Serial.begin(115200);
  initButton(&button16); // Передаем адрес структуры (&)
}

void loop()
{
  // Контроль натискання
  if (isButtonPressed(&button16))
  {
    update_print_count(&count);
  }
}