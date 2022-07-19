#include <SPI.h>
#include <SD.h>
#define FILE_BASE_NAME "Essai"

//Global objects :
  File myFile;                                       // Create File object with the File class

//Global time variables :
  unsigned long looptime = 0;
  unsigned long samplingtime = 25;
  unsigned long lastlooptime = 0;
  unsigned long lastsavetime = 0;
  unsigned long lastlight = 0;
  
//Global input variables :
  int switchpin = 36;
  const int chipSelect = BUILTIN_SDCARD;             // Select the right chip number for SPI communication
  int micpin = A2;
  
//Global output variables :
  int ledpin = 13;
  
//Other Global Variables:
  bool flag = 0;
  bool saveFlag = 0;
  const uint8_t BASE_NAME_SIZE = sizeof(FILE_BASE_NAME) - 1;
  char fileName[] = FILE_BASE_NAME "00.csv";

void setup() {
  Serial.begin(115202);
  digitalWrite(ledpin, LOW);    // Set the the LED on low state

}

void loop() {

/////////////////////////////////////////////////////////
  //Acquire the time when the new loop start :
  looptime = micros();
  unsigned int mic ;
  
  if((looptime - lastlooptime) >= samplingtime){

    //Acquire sensors's data :
    mic = analogRead(A2);

    //Write data on Serial Monitor (uncomment only 1 line at the same time) :
    Serial.print(0);
    Serial.print(",");
    Serial.print(1000);
    Serial.print(",");
    Serial.print(mic);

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
          myFile.println(mic);
          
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
