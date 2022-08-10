#include "Arduino.h"
#include "Accel.h"

Accel::Accel(int accelpin){
  _accelpin = accelpin;
}

Accel::Accel(){
  _accelpin = A15;
}

unsigned int Accel::acquire(){
  unsigned int breath = analogRead(_accelpin);
  return breath;
}

void Accel::setaccelpin(int accelpin){
  _accelpin = accelpin;
}

int Accel::getaccelpin(){
  return _accelpin;
}
