#include <PulseSensorPlayground.h>

void setup() {
  Serial.begin(9600);
}

void loop() {
  unsigned int ppg = digitalRead(A0);
  Serial.println(ppg);
  delay(4);
}
