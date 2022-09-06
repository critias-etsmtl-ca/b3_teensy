void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.print(analogRead(A3));
  Serial.print(",");
  Serial.print(analogRead(A0));
  Serial.print(",");
  Serial.print(400);
  Serial.print(",");
  Serial.println(150);
  delay(6);
}
