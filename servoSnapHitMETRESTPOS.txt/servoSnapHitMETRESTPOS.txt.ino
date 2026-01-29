#include <Servo.h>

Servo s;

int servoPin = 9;

int restPos = 20;
int hitPos  = 110;

void setup() {
  Serial.begin(115200);

  s.attach(servoPin);

  s.write(restPos);
  delay(300);
}

void snapHit() {
  s.write(hitPos);
  delay(70);      // tijd om daar te komen
  s.write(restPos);
  delay(40);
}

void loop() {
  
}
