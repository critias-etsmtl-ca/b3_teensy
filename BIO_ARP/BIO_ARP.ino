#include "ECG.h"
#include "Gauge.h"

//Global variable:
ECG heartbeat;
Gauge breathing;
unsigned long samplingtime = 4;
unsigned long lastlooptime = 0;
unsigned long savingtime = 1000;
unsigned long lastsavetime = 0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  unsigned long looptime = millis();
  
  if((looptime - lastlooptime) >= samplingtime){
    lastlooptime = looptime;
    unsigned int hb = heartbeat.acquire();
    Serial.println(hb); //Serial.print(";");
    unsigned int breath = breathing.acquire();
    //Serial.println(breath);
  }
  
  if((looptime - lastsavetime) >= savingtime){
    lastsavetime = looptime;
  }
}
