#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define RGB_LED_PIN 48

Adafruit_NeoPixel led(1, RGB_LED_PIN, NEO_GRB + NEO_KHZ800);

void setup()
{
  Serial.begin(115200);
  delay(1000); // пауза, чтобы успел открыться монитор порта по USB

  Serial.printf("Total Heap: %d\n", ESP.getHeapSize());
  Serial.printf("Free Heap: %d\n", ESP.getFreeHeap());
  Serial.printf("Total PSRAM: %d\n", ESP.getPsramSize());
  Serial.printf("Free PSRAM: %d\n", ESP.getFreePsram());
  Serial.printf("Flash Size: %d\n", ESP.getFlashChipSize());

  led.begin();
  led.setBrightness(30);
}

void loop()
{
  // Red ON
  led.setPixelColor(0, led.Color(255, 0, 0));
  led.show();
  Serial.println("RED ON");
  delay(2000);

  // Red OFF
  led.clear();
  led.show();
  Serial.println("RED OFF");

  // Green ON
  led.setPixelColor(0, led.Color(0, 255, 0));
  led.show();
  Serial.println("GREEN ON");
  delay(2000);

  // Green OFF
  led.clear();
  led.show();
  Serial.println("GREEN OFF");

  // Blue ON
  led.setPixelColor(0, led.Color(0, 0, 255));
  led.show();
  Serial.println("BLUE ON");
  delay(2000);

  // Blue OFF
  led.clear();
  led.show();
  Serial.println("BLUE OFF");
}