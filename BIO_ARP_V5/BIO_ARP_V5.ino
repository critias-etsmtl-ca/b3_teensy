// Record sound as raw data to a SD card, and play it back.

// Three pushbuttons need to be connected:
//   Record Button: pin 0 to GND
//   Stop Button:   pin 1 to GND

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

//Time objects :
int loopTime = 0;
int lastAcqTime = 0;
int startTime = 0;
int lastLight = 0;

// Remember which mode we're doing
// 0=stopped, 1=recording, 2=playing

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
}

void loop() {
  loopTime = micros();                      //On prend le temps de début de la boucle
  
  buttonRecord.update();                    //On vérifie l'état du bouton record
  buttonStop.update();                      //On vérifie l'état du bouton stop
 
  if (buttonRecord.fallingEdge()) {         //Si on appui sur le bouton record
    Serial.println("Record Button Press");
    if (AudioMic.getMode() == 0) {          //Si on est en mode "attente"
      AudioMic.startRecording();            //On initialise le fichier audio de la carte SD
      Sensors.startRecording();             //On initialise le fichier capteurs de la carte SD
      startTime = millis();
    }
  }
  if (buttonStop.fallingEdge()) {           //Si on appui sur le bouton stop
    Serial.println("Stop Button Press");
    if (AudioMic.getMode() == 1) {          //Si on est en mode "record"
      AudioMic.stopRecording();             //On ferme le fichier audio de la carte SD
      Sensors.stopRecording();              //On ferme le fichier capteurs de la carte SD
    }
  }
  if (AudioMic.getMode() == 1) {                          //Si on est en mode "record"
    int currentTime = millis() - startTime;
    bool flag = AudioMic.continueRecording(currentTime);  //On fait l'acquisition et l'écriture des données microphone et capteurs
    if(flag == true){                                     //Si le buffer du microphone est plein est que l'audio a été enregistré :
      Sensors.acquire(currentTime);                       //On fait l'acquisition des capteurs
      Sensors.continueRecording();                        //On écrit les données acquises sur la carte SD
    }
    //LED blinking program :
    if((loopTime - lastLight) >= 500000){
      digitalWrite(ledpin, !digitalRead(ledpin));
      lastLight = loopTime;
    }
  }
  
  if(AudioMic.getMode() == 0){              //Si on est en mode "attente"
    digitalWrite(ledpin, LOW);              //Eteint la LED
    Sensors.setRecordFlag(false);           //On désactive l'écriture des capteurs (normalement c'est déjà fait mais on est jamais trop prudent)
    if ((loopTime - lastAcqTime) >= 5800){
      Sensors.acquire(0);                   //On fait l'acquisition des capteurs et on l'affiche sur le moniteur série
      lastAcqTime = loopTime;
    }
  }
}
