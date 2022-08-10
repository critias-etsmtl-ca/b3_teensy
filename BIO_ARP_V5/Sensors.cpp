#include "Arduino.h"
#include "Sensors.h"
#include "PPG.h"
#include "Accel.h"
#include "ECG.h"
#include "Gauge.h"
#include <SPI.h>
#include <SD.h>

#define FILE_BASE_NAME "Sensor"

//Global input variables :
const int chipSelect = BUILTIN_SDCARD;             // Select the right chip number for SPI communication

//Other Global Variables :
const uint8_t BASE_NAME_SIZE = sizeof(FILE_BASE_NAME) - 1;
char fileName[] = FILE_BASE_NAME "00.csv";
  
Sensors::Sensors(){
  _record = false;
  _breath = 0;
  _earHB = 0;
  _heartHB = 0;
  _accel = "";
}

void Sensors::startRecording(){
  while (SD.exists(fileName)) {
    if (fileName[BASE_NAME_SIZE + 1] != '9') {
     fileName[BASE_NAME_SIZE + 1]++;
    } 
    else if (fileName[BASE_NAME_SIZE] != '9') {
      fileName[BASE_NAME_SIZE + 1] = '0';
      fileName[BASE_NAME_SIZE]++;
    } 
    else {
      Serial.println(F("Can't create file name"));
      return;
    }
  }
  MyFile = SD.open(fileName, FILE_WRITE);
}

void Sensors::continueRecording(){
  if(_record == false){
    _record = true;
  }
}

void Sensors::stopRecording(){
  _record = false;
  MyFile.close();
}

void Sensors::acquire(int currentTime){
  //Acquire sensors's data :
  _breath   = _Breathing.acquire();
  _earHB    = _SignalPPG.acquire();
  _heartHB  = _SignalECG.acquire();
  _accel    = _Accel.acquire();

  //Write data on Serial Monitor (uncomment only 1 line at the same time) :
  Serial.print(0);
  Serial.print(",");
  Serial.print(1000);
  Serial.print(",");
  Serial.print(_earHB);
  Serial.print(",");
  Serial.print(_heartHB);
  Serial.print(",");
  Serial.print(_breath);
  Serial.print(",");
  Serial.println(_accel);
    
  //Record data if _record is true :
  if(_record == true){
    if(MyFile){
      MyFile.print(currentTime);
      MyFile.print(",");
      MyFile.print(_earHB);
      MyFile.print(",");
      MyFile.print(_heartHB);
      MyFile.print(",");
      MyFile.print(_breath);
      MyFile.print(",");
      MyFile.println(_accel);
    }
  }
}

void Sensors::setRecordFlag(bool record){
  _record = record;
}
