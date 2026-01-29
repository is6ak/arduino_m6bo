#include <Servo.h>

Servo s;

const int SERVO_PIN = 2;
const int LDR_PIN = A0;

const int HOLD_ANGLE = 60;
const int DROP_ANGLE = 20;

const int DROP_MS = 300;
const int RESET_MS = 200;

const int THRESHOLD = 600;

const unsigned long DEBOUNCE_MS = 300;
const unsigned long COOLDOWN_MS = 700;

unsigned long lastTriggerMs = 0;
bool armed = true;

void setup() {
  Serial.begin(115200);

  s.attach(SERVO_PIN);
  s.write(HOLD_ANGLE);
  delay(800);
}

void loop() {
  int ldrValue = analogRead(LDR_PIN);
  Serial.println(ldrValue);

  unsigned long now = millis();

  if (ldrValue > THRESHOLD) {
    armed = true;
  }

  if (armed && ldrValue <= THRESHOLD && (now - lastTriggerMs) >= DEBOUNCE_MS) {
    playNote();
    lastTriggerMs = now;
    armed = false;
  }

  if (!armed && (now - lastTriggerMs) >= COOLDOWN_MS && ldrValue > THRESHOLD) {
    armed = true;
  }

  delay(20);
}

void playNote() {
  s.write(DROP_ANGLE);
  delay(DROP_MS);

  s.write(HOLD_ANGLE);
  delay(RESET_MS);

  s.write(HOLD_ANGLE);
}
