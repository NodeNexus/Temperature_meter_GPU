/*
 * LM35 temperature meter and fan controller
 * Shows the temperature of a GPU heatsink, or anything else, and speeds up a
 * 4-pin PC fan as it warms.
 */
#include <LiquidCrystal.h>

const byte SENSOR_PIN = A0;
const byte FAN_PIN = 9;               // the fan's PWM wire. Timer 1 makes the 25 kHz it expects.
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);  // RS, EN, D4, D5, D6, D7. Pins 0 and 1 stay free for USB.

const float FAN_START_C = 35, FAN_FULL_C = 60;
const float FAN_STOP_C = 32;          // lower than the start, so the fan does not stutter
const byte MIN_FAN_PCT = 30;
const unsigned int PWM_TOP = 320;     // 16 MHz / (2 x 320) = 25 kHz

bool fanRunning = false;

void setFan(byte percent) {
  OCR1A = (unsigned long)PWM_TOP * percent / 100;
}

// The 1.1 V reference gives steps of about 0.1 C. With the 5 V default they are 0.5 C.
float readCelsius() {
  unsigned long total = 0;
  for (byte i = 0; i < 32; i++) total += analogRead(SENSOR_PIN);
  return total / 32.0 * 1.1 / 1023.0 * 100.0;
}

byte fanPercent(float celsius) {
  if (celsius >= FAN_START_C) fanRunning = true;
  if (celsius <= FAN_STOP_C) fanRunning = false;
  if (!fanRunning) return 0;
  const float amount = constrain((celsius - FAN_START_C) / (FAN_FULL_C - FAN_START_C), 0.0, 1.0);
  return MIN_FAN_PCT + (byte)(amount * (100 - MIN_FAN_PCT));
}

void printLine(byte row, const char *text) {
  char line[17];
  snprintf(line, sizeof(line), "%-16s", text);
  lcd.setCursor(0, row);
  lcd.print(line);
}

void setup() {
  Serial.begin(9600);
  analogReference(INTERNAL);
  lcd.begin(16, 2);
  pinMode(FAN_PIN, OUTPUT);
  TCCR1A = _BV(COM1A1) | _BV(WGM11);
  TCCR1B = _BV(WGM13) | _BV(CS10);  // phase-correct PWM, counting to ICR1, no prescaler
  ICR1 = PWM_TOP;
  setFan(100);
  for (byte i = 0; i < 10; i++) analogRead(SENSOR_PIN);  // let the reference settle
}

void loop() {
  const float celsius = readCelsius();
  char number[8], text[17];
  dtostrf(celsius, 0, 1, number);

  if (celsius < 1 || celsius > 107) {  // outside what a connected LM35 gives here
    setFan(100);                       // cooling too much is the safe mistake
    printLine(0, "Check the LM35");
    printLine(1, "Fan 100%");
    Serial.println(F("Sensor reading out of range. Fan at 100%."));
  } else {
    const byte fan = fanPercent(celsius);
    setFan(fan);
    snprintf(text, sizeof(text), "%s%cC", number, 223);
    printLine(0, text);
    snprintf(text, sizeof(text), "Fan %u%%", fan);
    printLine(1, text);
    Serial.print(number);
    Serial.print(F(" C, fan "));
    Serial.println(fan);
  }
  delay(1000);
}
