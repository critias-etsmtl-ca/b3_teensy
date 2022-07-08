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
//Global time variables :
  unsigned long looptime = 0;
  unsigned long samplingtime = 4;
  unsigned long lastlooptime = 0;
  unsigned long lastsavetime = 0;
  unsigned long lastlight = 0;
//Global acquisition variables :
  unsigned int breath = 0;
  int earHB = 0;
//Global input variables :
  int switchpin = 36;
  const int chipSelect = BUILTIN_SDCARD;             // Select the right chip number for SPI communication
//Global output variables :
  int ledpin = 13;
//Global flag :
  bool flag = 0;

void setup() {
  Serial.begin(9600);           // Set's up Serial Communication at certain speed.

  pinMode(switchpin, INPUT);    // Set the button pin
  pinMode(ledpin, OUTPUT);      // Set the onboard LED pin
  digitalWrite(ledpin, LOW);    // Set the the LED on low state
}

void loop() {
  /////////////////////////////////////////////////////////
  //Acquire the time when the new loop start :
  looptime = millis();

  if((looptime - lastlooptime) >= samplingtime){

    //Acquire sensors's datas :
    lastlooptime = looptime;
    breath = breathing.acquire();
    earHB = signalPPG.acquire();

    //Write data on Serial Monitor (uncomment only 1 line at the same time) :
    Serial.print(breath);
    Serial.print(",");
    Serial.println(earHB);
  }

  /////////////////////////////////////////////////////////
  //SD card managment :
  
  if (flag == 0){
    
    if(digitalRead(switchpin) == 1){
      digitalWrite(ledpin, HIGH);
      
      //Wait to establish a connection witch SD card :
      while(!SD.begin(chipSelect)){Serial.println("Wait for SD initialization");}
      
      myFile = SD.open("essai.txt", FILE_WRITE);
      flag = 1;
      digitalWrite(switchpin, LOW);
    }
  }

  if (flag == 1){

    //Write datas on SD card :
    if(digitalRead(switchpin) == 1){
      if(myFile){
        myFile.print(looptime);
        myFile.print(",");
        myFile.print(breath);
        myFile.print(",");
        myFile.println(earHB);
        
        //LED blinking program :
        if((looptime - lastlight) >= 500){
          digitalWrite(ledpin, !digitalRead(ledpin));
          lastlight = looptime;
        }
      }
    }
    
    //Closing SD file when user move the switch :
    if(digitalRead(switchpin) == 0){
      digitalWrite(ledpin, HIGH);
      myFile.println("");
      myFile.close();
      digitalWrite(ledpin, LOW);
      flag = 0;
      return;
    }
  }
}
