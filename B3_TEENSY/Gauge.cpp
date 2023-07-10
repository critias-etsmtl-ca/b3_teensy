#include "Arduino.h"
#include "Gauge.h"

Gauge::Gauge(int gaugepin){
  _gaugepin = gaugepin;
}

Gauge::Gauge(){
  _gaugepin = A17;
}

int16_t Gauge::acquire(){
  int16_t breath = analogRead(_gaugepin);
  //Serial.print("fin gauge   : ");
  //Serial.println(micros());
  return breath;
}

void Gauge::setgaugepin(int gaugepin){
  _gaugepin = gaugepin;
}

int Gauge::getgaugepin(){
  return _gaugepin;
}
