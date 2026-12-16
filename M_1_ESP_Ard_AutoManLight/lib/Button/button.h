#pragma once
#include <Arduino.h>

struct Button
{
	uint8_t pin;
	unsigned long debounceDelay;
	int buttonState;
	int lastReading;
	unsigned long lastDebounceTime;
};

inline void initButton(Button *btn)
{
	pinMode(btn->pin, INPUT_PULLUP);
}

inline bool isButtonPressed(Button *btn)
{
	bool pressed = false;
	int reading = digitalRead(btn->pin);

	if (reading != btn->lastReading)
		btn->lastDebounceTime = millis();

	if ((millis() - btn->lastDebounceTime) > btn->debounceDelay)
	{
		if (reading != btn->buttonState)
		{
			btn->buttonState = reading;
			if (btn->buttonState == LOW)
				pressed = true;
		}
	}
	btn->lastReading = reading;
	return pressed;
}
