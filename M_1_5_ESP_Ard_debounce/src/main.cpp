#include "button.h"

#define BUTTON_16 16

Button button16(BUTTON_16);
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
  button16.begin();
}

void loop()
{
  // Реагуємо на подію натискання
  if (button16.isPressed())
  {
    update_print_count(&count);
  }
}