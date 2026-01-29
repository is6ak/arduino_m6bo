void setup() {
  Serial.begin(115200);
}

void loop() {
  int ldrValue = analogRead(A0);
  Serial.println(ldrValue);
  delay(200);
}
