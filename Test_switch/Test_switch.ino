void setup() {
  Serial.begin(9600);
  pinMode(36, INPUT);
  pinMode(13, OUTPUT);
}

void loop() {
  if(digitalRead(36) == 1){digitalWrite(13,HIGH);Serial.println("ON");}
  if(digitalRead(36) == 0){digitalWrite(13,LOW);Serial.println("OFF");}
}
