#include "button.h"

// Призначення  пінів ESP32-S3
const int PIN_ADC = 4;        // АЦП (фоторезистор) -> GPIO 4
const int PIN_RELAY = 10;     // OUT вихід реле -> GPIO 10
const int PIN_LED_MODE = 11;  // OUT індикація AUTO/MAN -> GPIO 11
const int PIN_BTN_RELAY = 12; // IN кнопка 2 ON/OFF -> GPIO 12
const int PIN_BTN_MODE = 13;  // IN кнопка 1 MODE -> GPIO 13

Button btnRelay = {
    .pin = PIN_BTN_RELAY,
    .debounceDelay = 50,
    .buttonState = HIGH,
    .lastReading = HIGH,
    .lastDebounceTime = 0};

Button btnMode = {
    .pin = PIN_BTN_MODE,
    .debounceDelay = 50,
    .buttonState = HIGH,
    .lastReading = HIGH,
    .lastDebounceTime = 0};

// Пороги спрацьовування у «сирих» одиницях АЦП (діапазон 0..4095)
const int THRESHOLD_ON_RAW = 3000;  // Поріг увімкнення (темно)
const int THRESHOLD_OFF_RAW = 3100; // Поріг вимкнення (світло)

// Стан пристрою (AUTO/MANUAL)
typedef enum
{
  STATE_AUTO = 0,
  STATE_MANUAL

} SystemState_t;

// Події системи (кнопки, датчик освітленості)
typedef enum
{
  EVENT_NONE = 0,
  EVENT_BTN_MODE,
  EVENT_BTN_RELAY,
  EVENT_SENSOR_DARK,
  EVENT_SENSOR_BRIGHT

} SystemEvent_t;

SystemState_t currentState = STATE_AUTO;
bool isRelayOn = false;

// Керування реле
void setRelay(bool state)
{
  isRelayOn = state;
  digitalWrite(PIN_RELAY, isRelayOn ? HIGH : LOW);
}

// Керування станом (AUTO/MANUAL)
void setMode(SystemState_t newState)
{
  currentState = newState;
  digitalWrite(PIN_LED_MODE, (currentState == STATE_MANUAL) ? HIGH : LOW);
}

// 1. Генератор подій (кнопки, датчик освітленості)
SystemEvent_t getEvent()
{
  if (isButtonPressed(&btnRelay))
  {
    return EVENT_BTN_RELAY;
  }
  if (isButtonPressed(&btnMode))
  {
    return EVENT_BTN_MODE;
  }

  // Опитування датчика освітленості (фоторезистор)
  static unsigned long lastSensorTime = 0;
  if (millis() - lastSensorTime >= 200)
  {
    lastSensorTime = millis();
    int raw = analogRead(PIN_ADC);

    if (raw <= THRESHOLD_ON_RAW)
      return EVENT_SENSOR_DARK;
    if (raw >= THRESHOLD_OFF_RAW)
      return EVENT_SENSOR_BRIGHT;
  }

  return EVENT_NONE;
}

// 2. FSM (Finite State Machine) - обробка подій та керування станами
void handleFSM(SystemEvent_t event)
{
  if (event == EVENT_NONE)
    return;

  switch (currentState)
  {
  case STATE_AUTO:
    if (event == EVENT_SENSOR_DARK && !isRelayOn)
    {
      setRelay(true);
    }
    else if (event == EVENT_SENSOR_BRIGHT && isRelayOn)
    {
      setRelay(false);
    }
    else if (event == EVENT_BTN_MODE)
    {
      setMode(STATE_MANUAL);
    }
    break;

  case STATE_MANUAL:
    if (event == EVENT_BTN_RELAY)
    {
      setRelay(!isRelayOn);
    }
    else if (event == EVENT_BTN_MODE)
    {
      setMode(STATE_AUTO);
    }
    break;
  }
}

void setup()
{
  pinMode(PIN_BTN_MODE, INPUT_PULLUP);
  pinMode(PIN_BTN_RELAY, INPUT_PULLUP);

  pinMode(PIN_RELAY, OUTPUT);
  pinMode(PIN_LED_MODE, OUTPUT);

  // Встановлення роздільної здатності 12 біт
  analogReadResolution(12);

  // Початковий стан при подачі живлення
  setRelay(false);
  setMode(STATE_AUTO);
}

void loop()
{
  SystemEvent_t event = getEvent();
  handleFSM(event);
}
