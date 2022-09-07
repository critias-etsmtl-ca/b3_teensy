#include <Bounce.h>
#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>
#include "AudioShield.h"
#include "PPG.h"
#include "Accel.h"
#include "ECG.h"
#include "Gauge.h"
#include "Sensors.h"

// Bounce objects to easily and reliably read the buttons
Bounce buttonRecord = Bounce(2, 8);
Bounce buttonStop =   Bounce(3, 8);  // 8 = 8 ms debounce time

//Global objects :
const int chipSelect = BUILTIN_SDCARD;             // Select the right chip number for SPI communication
int ledpin = 13;
AudioShield AudioMic;
Sensors Sensors;
int mode = 0;
bool buffer_flag = false;

//Time objects :
int lastLight = 0;
int currentTime = 0;
int startTime = 0;

void setup() {
  Serial.begin(9600);           // Set's up Serial Communication at certain speed.
  
  // Configure the pushbutton pins
  pinMode(2, INPUT_PULLUP);
  pinMode(3, INPUT_PULLUP);

  // Initialize the SD card
  if (!(SD.begin(BUILTIN_SDCARD))) {
    // stop here if no SD card, but print a message
    while (1) {
      Serial.println("Unable to access the SD card");
      delay(500);
    }
  }
  //Serial.println("Setup Done");
}

void loop() {
// Dans tous les cas :
  currentTime = millis();                     //On prend le temps de début de la boucle
  buttonRecord.update();                      //On vérifie l'état du bouton record
  buttonStop.update();                        //On vérifie l'état du bouton stop

  buffer_flag = AudioMic.acquire();      // Acquisition de l'audio
  if(buffer_flag == true){                     // Si les buffers audio sont remplis :
    Sensors.acquire(currentTime - startTime); // Acquisition des capteurs
  }

// Actions sur transitions :
  if((mode == 0)&&(buttonRecord.fallingEdge())){
    AudioMic.startRecording();
    Sensors.startRecording();
    startTime = currentTime;
  }
  if((mode == 1)&&(buttonStop.fallingEdge())){
    AudioMic.stopRecording();
    Sensors.stopRecording();
    digitalWrite(ledpin, LOW);
  }

// Machine à états :
  switch (mode){
    case 0 : //Mode sans écriture sur carte SD
      if (buttonRecord.fallingEdge()){    // Si on appui sur le bouton Play, on passe au mode 1 (mode AVEC écriture sur la carte SD)
        mode = 1;
      }
      else{
        AudioMic.continueJustStreaming();    // La fonction d'acquisition de l'audio NE PEUT PAS écrire les données sur la carte SD
        Sensors.continueJustStreaming();     // La fonction d'acquisition des capteurs NE PEUT PAS écrire les données sur la carte SD
      }
      break;
    case 1 : //Mode avec écriture sur carte SD
      if (buttonStop.fallingEdge()){      // Si on appui sur le bouton Stop, on passe au mode 0 (mode SANS écriture sur la carte SD)
        mode = 0;
      }
      else{
        AudioMic.continueRecording();     // La fonction d'acquisition de l'audio PEUT écrire les données sur la carte SD
        Sensors.continueRecording();      // La fonction d'acquisition des capteurs PEUT écrire les données sur la carte SD
      }
      blinkingLight();
      break;
  }
}

void blinkingLight(){
  if((currentTime - lastLight) >= 500){       // Fonction LED qui clignote pendant qu'on écrit sur la carte SD
        digitalWrite(ledpin, !digitalRead(ledpin)); // *************************************************************
        lastLight = currentTime;                    // *************************************************************
      }
}
