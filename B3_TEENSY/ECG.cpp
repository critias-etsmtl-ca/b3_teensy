#include "Arduino.h"
#include "ECG.h"

ECG::ECG(int LOp, int LOm, int SDN, int ecgpin){
  pinMode(LOp, INPUT);                                  // Setup for leads off detection LO +
  pinMode(LOm, INPUT);                                  // Setup for leads off detection LO -
  pinMode(SDN, OUTPUT);
  digitalWrite(SDN, HIGH);
  _ecgpin = ecgpin;
  _LOp = LOp;
  _LOm = LOm;
  _SDN = SDN;
}

ECG::ECG(){
  _ecgpin = A16;
  _LOp = 25;
  _LOm = 24;
  _SDN = 30;
  pinMode(_LOp, INPUT);                                  // Setup for leads off detection LO +
  pinMode(_LOm, INPUT);                                  // Setup for leads off detection LO -
  pinMode(_SDN, OUTPUT);
  digitalWrite(_SDN, HIGH);
}

int16_t ECG::acquire(){
  int16_t beatvalue=0;
  if((digitalRead(_LOp) == 1)||(digitalRead(_LOm) == 1)){ 
    //Serial.println("ECG error");
  }
  else{
    beatvalue = analogRead(_ecgpin);
    //Serial.print("fin ECG     : ");
    //Serial.println(micros());
  }
  return beatvalue;
}

void ECG::setecgpin(int ecgpin){
  _ecgpin = ecgpin;
}

void ECG::setLOp(int LOp){
  _LOp = LOp;
}

void ECG::setLOm(int LOm){
  _LOm = LOm;
}

void ECG::setSDN(int SDN){
  _SDN = SDN;
}

int ECG::getecgpin(){
  return _ecgpin;
}

int ECG::getLOp(){
  return _LOp;
}

int ECG::getLOm(){
  return _LOm;
}

int ECG::getSDN(){
  return _SDN;
}
