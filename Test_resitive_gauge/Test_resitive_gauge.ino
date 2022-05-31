int pinGauge = A17 ;
int valGauge = 0 ;

void setup() {
  Serial.begin(115200);

}

void loop() {
  valGauge=analogRead(pinGauge);
  valGauge=valGauge*100/1024;
  Serial.println(valGauge);
}
