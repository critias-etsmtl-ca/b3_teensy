#include <SPI.h>
#include <SD.h>
#include "Accel.h"
#include "ECG.h"
#include "Gauge.h"
#include "Mic.h"
#include "PPG.h"

#define FILE_BASE_NAME "Essai"

//Global objects :
  File myFile;                                       // Create File object with the File class
  Gauge breathing;                                   // Create Gauge object with the Gauge class
  PPG signalPPG;                                     // Create signalPPG object with the PPG class
  ECG signalECG;                                     // Create signalECG object with the ECG class
  
//Global time variables :
  unsigned long looptime = 0;
  unsigned long samplingtime = 4;
  unsigned long lastlooptime = 0;
  unsigned long lastsavetime = 0;
  unsigned long lastlight = 0;
  
//Global acquisition variables :
  unsigned int breath = 0;
  int earHB = 0;
  int heartHB = 0;
  
//Global input variables :
  int switchpin = 36;
  const int chipSelect = BUILTIN_SDCARD;             // Select the right chip number for SPI communication
//Global output variables :
  int ledpin = 13;
  
//Other Global Variables:
  bool flag = 0;
  bool saveFlag = 0;
  const uint8_t BASE_NAME_SIZE = sizeof(FILE_BASE_NAME) - 1;
  char fileName[] = FILE_BASE_NAME "00.csv";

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

    //Acquire sensors's data :
    breath = breathing.acquire();
    earHB = signalPPG.acquire();
    heartHB = signalECG.acquire();

    int ppgRe = earHB;
    int ecgRe = (heartHB - 450) * 2;
    unsigned int breathRe = ((breath - 750) * 5) + 300;

    //Write data on Serial Monitor (uncomment only 1 line at the same time) :
    Serial.print(0);
    Serial.print(",");
    Serial.print(1000);
    Serial.print(",");
    Serial.print(breath);
    Serial.print(",");
    Serial.print(ppgRe);
    Serial.print(",");
    Serial.println(heartHB);

    lastlooptime = looptime;
    saveFlag = 1;
  }

  /////////////////////////////////////////////////////////
  //SD card managment :
  
  if (flag == 0){
    
    if(digitalRead(switchpin) == 0){
      digitalWrite(ledpin, HIGH);
      
      //Wait to establish a connection witch SD card :
      while(!SD.begin(chipSelect)){Serial.println("Wait for SD initialization");}

      while (SD.exists(fileName)) {
        if (fileName[BASE_NAME_SIZE + 1] != '9') {
         fileName[BASE_NAME_SIZE + 1]++;
        } else if (fileName[BASE_NAME_SIZE] != '9') {
          fileName[BASE_NAME_SIZE + 1] = '0';
          fileName[BASE_NAME_SIZE]++;
        } else {
          Serial.println(F("Can't create file name"));
          return;
        }
      }
      
      myFile = SD.open(fileName, FILE_WRITE);
      flag = 1;
      digitalWrite(switchpin, LOW);
    }
  }

  if (flag == 1){

    //Write datas on SD card :
    if(digitalRead(switchpin) == 0){
      if(myFile){
        if(saveFlag == 1){
          myFile.print(looptime);
          myFile.print(",");
          myFile.print(breath);
          myFile.print(",");
          myFile.print(heartHB);
          myFile.print(",");
          myFile.println(earHB);
          
          //LED blinking program :
          if((looptime - lastlight) >= 500){
            digitalWrite(ledpin, !digitalRead(ledpin));
            lastlight = looptime;
          }

          saveFlag = 0;
        }
      }
    }
    
    //Closing SD file when user move the switch :
    if(digitalRead(switchpin) == 1){
      digitalWrite(ledpin, HIGH);
      myFile.println("");
      myFile.close();
      digitalWrite(ledpin, LOW);
      flag = 0;
      return;
    }
  }
}
