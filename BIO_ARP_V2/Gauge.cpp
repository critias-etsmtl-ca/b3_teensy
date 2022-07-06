#include "Arduino.h"
#include "Gauge.h"

Gauge::Gauge(int gaugepin){
  _gaugepin = gaugepin;
}

Gauge::Gauge(){
  _gaugepin = A17;
}

unsigned int Gauge::acquire(){
  unsigned int breath = analogRead(_gaugepin);
  return breath;
}

void Gauge::setgaugepin(int gaugepin){
  _gaugepin = gaugepin;
}

int Gauge::getgaugepin(){
  return _gaugepin;
}
