#include <SPI.h>
#include <SD.h>
#include "Accel.h"
#include "ECG.h"
#include "Gauge.h"
#include "Mic.h"
#include "PPG.h"

#define FILE_BASE_NAME "Data"

//Global objects :
  File myFile;                                       // Create File object with the File class
  Gauge breathing;                                   // Create Gauge object with the Gauge class
  PPG signalPPG;                                     // Create signalPPG object with the PPG class

//Global variables :
  unsigned long samplingtime = 4;
  unsigned long lastlooptime = 0;
  unsigned long savingtime = 1000;
  unsigned long lastsavetime = 0;
  unsigned long lastlight = 0;
  int switchpin = 36;
  int ledpin = 13;
  const int chipSelect = BUILTIN_SDCARD;             // Select the right chip number for SPI communication
  bool flag = 0;

void setup() {
  Serial.begin(9600);         // Set's up Serial Communication at certain speed.

  pinMode(switchpin, INPUT);
  pinMode(ledpin, OUTPUT);
  digitalWrite(ledpin, LOW);

  //Wait to establish a connection witch SD card :
  while(!SD.begin(chipSelect)){Serial.println("Wait for SD initialization");}

  //Wait that user move the switch before open SD file and start the man program :
  while(digitalRead(switchpin) != 1){Serial.println("Wait for switch before starting");}
  myFile = SD.open("essai.txt", FILE_WRITE);
}

void loop() {
  
  //Acquire the time when the new loop start :
  unsigned long looptime = millis();

  
  if((looptime - lastlooptime) >= samplingtime){

    //Acquire sensors's datas :
    lastlooptime = looptime;
    unsigned int breath = breathing.acquire();
    int earHB = signalPPG.acquire();

    //Write data on Serial Monitor (uncomment only 1 line at the same time) :
    Serial.print(breath);
    Serial.print(",");
    Serial.println(earHB);

    //Write datas on SD card :
    if(myFile){
      myFile.print(looptime);
      myFile.print(",");
      myFile.print(breath);
      myFile.print(",");
      myFile.println(earHB);
    }
  }

  if (flag == 0){
    if(digitalRead(switchpin) == 1){
      my file = 
    }
  }

  //Closing SD file when user move the switch :
  if(digitalRead(switchpin) == 0){
    digitalWrite(ledpin, HIGH);
    myFile.close();
    digitalWrite(ledpin, LOW);
    return;
  }

  //LED blinking program :
  if((looptime - lastlight) >= 500){
    digitalWrite(ledpin, !digitalRead(ledpin));
    lastlight = looptime;
  }
}
