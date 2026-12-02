#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define RGB_LED_PIN 48

Adafruit_NeoPixel led(1, RGB_LED_PIN, NEO_GRB + NEO_KHZ800);

void setup()
{
  // initialize the NeoPixel library
  led.begin();
  // Set the brightness to a lower value (0-255)
  led.setBrightness(30);
  // Set the color of the first pixel to red (RGB: 255, 0, 0)
  led.setPixelColor(0, led.Color(255, 0, 0));
  // Update the LED to show the new color
  led.show();
}

void loop()
{
}
