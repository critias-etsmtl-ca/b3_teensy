#include <SPI.h>
#include <SD.h>
#include "gauge.h"
#include "heartbeat.h"

// Variables globales :
int startPin = 34;
int stopPin = 33;
int pinGauge = A17;
int LOp = 25;
int LOm = 24;
int SDN = 30;
int heartbeatPin = A16;

void setup() {
  Serial.begin(9600);
  pinMode(stopPin, INPUT_PULLUP);
  pinMode(startPin, INPUT_PULLUP);
  pinMode(LOp, INPUT);                                  // Setup for leads off detection LO +
  pinMode(LOm, INPUT);                                  // Setup for leads off detection LO -
  pinMode(SDN, OUTPUT);                                 // Setup for /SDN pin
  digitalWrite(SDN, HIGH);
}

void loop() {
  while(digitalRead(startPin) != 0){1;}
  //open sd file
  while(digitalRead(stopPin) != 0){
    unsigned int breath = acqBreath(pinGauge);
    unsigned int beatvalue = acHB(LOp, LOm, heartbeatPin);
  //write datas on sd file
  }
  //close sd file
}
