#include "Arduino.h"
#include "Sensors.h"
#include "PPG.h"
#include "Accel.h"
#include "ECG.h"
#include "Gauge.h"
#include <SPI.h>
#include <SD.h>

#define FILE_BASE_NAME "Essai"

//Global acquisition variables :
unsigned int breath = 0;
int earHB = 0;
int heartHB = 0;

//Global input variables :
const int chipSelect = BUILTIN_SDCARD;             // Select the right chip number for SPI communication

//Other Global Variables :
const uint8_t BASE_NAME_SIZE = sizeof(FILE_BASE_NAME) - 1;
char fileName[] = FILE_BASE_NAME "00.csv";
  
Sensors::Sensors(){
  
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
  
}

void Sensors::stopRecording(){
  MyFile.close();
}

void Sensors::plot(){
  
}

void Sensors::acquire(){
  
}
