

int previousTime = 0;
int samplingTime = 60;
void setup() {
  Serial.begin(115202);
}

void loop() {
  int currentTime = micros();
  if((currentTime - previousTime) >= samplingTime){
    unsigned int mic = analogRead(A0);
    Serial.println(mic);
    previousTime = currentTime;
  }
}
