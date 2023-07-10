#include "Arduino.h"
#include "PPG.h"

PPG::PPG(int PPGpin){
  _PPGpin = PPGpin;
}

PPG::PPG(){
  _PPGpin = A2;
}

int16_t PPG::acquire(){
  int16_t Signal = analogRead(_PPGpin);
  //Serial.print("fin PPG     : ");
  //Serial.println(micros());
  return Signal;
}

void PPG::setPPGpin(int PPGpin){
  _PPGpin = PPGpin;
}

int PPG::getPPGpin(){
  return _PPGpin;
}
