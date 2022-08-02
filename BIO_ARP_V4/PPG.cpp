#include "Arduino.h"
#include "PPG.h"

PPG::PPG(int PPGpin){
  _PPGpin = PPGpin;
}

PPG::PPG(){
  _PPGpin = A2;
}

int PPG::acquire(){
  int Signal = analogRead(_PPGpin);
  return Signal;
}

void PPG::setPPGpin(int PPGpin){
  _PPGpin = PPGpin;
}

int PPG::getPPGpin(){
  return _PPGpin;
}
