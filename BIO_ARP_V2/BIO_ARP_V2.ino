#include <SPI.h>
#include <SD.h>
#include "Accel.h"
#include "ECG.h"
#include "Gauge.h"
#include "Mic.h"
#include "PPG.h"

//Global objects :
  File myFile;                                       // Create File object with the File class
  Gauge breathing;                                   // Create Gauge object with the Gauge class

//Global variables :
  unsigned long samplingtime = 4;
  unsigned long lastlooptime = 0;
  unsigned long savingtime = 1000;
  unsigned long lastsavetime = 0;
  unsigned long lastlight = 0;
  int switchpin = 36;
  int ledpin = 13;
  const int chipSelect = BUILTIN_SDCARD;             // Select the right chip number for SPI communication

void setup() {
  Serial.begin(9600);         // Set's up Serial Communication at certain speed.

  pinMode(switchpin, INPUT);
  pinMode(ledpin, OUTPUT);
  digitalWrite(ledpin, LOW);

  while(!SD.begin(chipSelect)){Serial.println("Wait for SD initialization");}
  while(digitalRead(switchpin) != 1){Serial.println("Wait for switch before starting");}
  myFile = SD.open("essai.txt", FILE_WRITE);
}

void loop() {
  
  //Acquire the time when the new loop start :
  unsigned long looptime = millis();

  //Acquire sensors's datas :
  if((looptime - lastlooptime) >= samplingtime){
    lastlooptime = looptime;
    unsigned int breath = breathing.acquire();
    Serial.println(breath);
    if(myFile){
      myFile.println(breath);
    }
  }

  if(digitalRead(switchpin) == 0){
    digitalWrite(ledpin, HIGH);
    myFile.close();
    digitalWrite(ledpin, LOW);
    return;
  }

  if((looptime - lastlight) >= 500){
    digitalWrite(ledpin, !digitalRead(ledpin));
    lastlight = looptime;
  }
}
