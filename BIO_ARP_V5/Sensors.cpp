#include "Arduino.h"
#include "ComUART.h"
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
  _therm = 0;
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
  MyFile.println("Time(ms),PPG,ECG,Gauge,Thermistor,Xaccel,Yaccel,Zaccel");
}

void Sensors::continueRecording(){
  if(_record == false){
    _record = true;
  }
}
void Sensors::continueJustStreaming(){
  if(_record == true){
    _record = false;
  }
}

void Sensors::stopRecording(){
  _record = false;
  MyFile.close();
}

void Sensors::acquire(int currentTime){
  //Acquire sensors's data :

  char FileBuffer[500];

  _breath   = _Breathing.acquire();
  _earHB    = _SignalPPG.acquire();
  _heartHB  = _SignalECG.acquire();
  _therm    = (int16_t)(analogRead(A3) * 2 - 200);
  _Accel.acquire();
  _accelx = (int16_t)(_Accel.xvar * 25 + 500);
  _accely = (int16_t)(_Accel.yvar * 25 + 500);
  _accelz = (int16_t)(_Accel.zvar * 25 + 500);

  //Send sensor's data through UART1 :
  _ComUART1.mainUART(_earHB, _heartHB, _breath, _accelx, _accely, _accelz, _therm);
  
  //Write data on Serial Monitor (uncomment only 1 line at the same time) :
  /*
  Serial.print(0);
  Serial.print(",");
  Serial.print(1000);
  Serial.print(",");
  Serial.print(_earHB);
  Serial.print(",");
  Serial.print(_heartHB - 400);
  Serial.print(",");
  Serial.print(_breath);
  Serial.print(",");
  Serial.print(_therm); // Thermistance : j'ai pas eu le temps de créer la classe
  Serial.print(",");
  Serial.print(_Accel.xvar * 25 + 500);
  Serial.print(",");
  Serial.print(_Accel.yvar * 25 + 500);
  Serial.print(",");
  Serial.println(_Accel.zvar * 25 + 500);*/
    
  //Record data if _record is true :
  sprintf(FileBuffer,"%d,%d,%d,%d,%d,%f,%f,%f",
             currentTime,_earHB,_heartHB,_breath,_therm,_Accel.xvar,_Accel.yvar,_Accel.zvar);

  if(_record == true){
    if(MyFile){
/* 
      MyFile.println(FileBuffer);    
            
      MyFile.print(currentTime);
      MyFile.print(",");
      MyFile.print(_earHB);
      MyFile.print(",");
      MyFile.print(_heartHB);
      MyFile.print(",");
      MyFile.print(_breath);
      MyFile.print(",");
      MyFile.print(_therm);
      MyFile.print(",");
      MyFile.print(_Accel.xvar);
      MyFile.print(",");
      MyFile.print(_Accel.yvar);
      MyFile.print(",");
      MyFile.println(_Accel.zvar);*/
    }
  }
}

void Sensors::setRecordFlag(bool record){
  _record = record;
}
