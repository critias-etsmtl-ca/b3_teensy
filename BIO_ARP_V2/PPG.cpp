#include "Arduino.h"
#include "PPG.h"

PPG::PPG(int ppgpin){
  _ppgpin = ppgpin;
}

PPG::PPG(){
  _ppgpin = A1;
}

unsigned int PPG::acquire(){
  unsigned int heartsignal = analogRead(_ppgpin);
  return heartsignal;
}

void PPG::setppgpin(int ppgpin){
  _ppgpin = ppgpin;
}

int PPG::getppgpin(){
  return _ppgpin;
}
