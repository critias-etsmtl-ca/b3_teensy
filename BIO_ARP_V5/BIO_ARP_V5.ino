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

//Boutons physiques :
int stopPin = 3;
int recPin = 2;

// Bounce objects to easily and reliably read the buttons
Bounce buttonRecord = Bounce(recPin, 8);
Bounce buttonStop =   Bounce(stopPin, 8);  // 8 = 8 ms debounce time

//Global objects :
AudioShield AudioMic;                   // Créationde l'objet AudioMic de la classe AudioShield (avec les paramètre du constructeur)
Sensors Sensors;                        // Créationde l'objet Sensors de la classe Sensors (avec les paramètre du constructeur)

//Time objects :
int lastLight = 0;    // Temps auquel la led à changer d'état pour la dernière fois
int currentTime = 0;  // Temps au début de chaque loop (main)
int startTime = 0;    // Temps de début de l'enregistrement sur carte SD

//Others Global variables :
const int chipSelect = BUILTIN_SDCARD;  // Select the right chip number for SPI communication
int ledpin = 13;                        // Pin de la LED (13 pour celle intégrée à la TEENSY
int mode = 0;                           // Intialisation de l'état de la machine à états
bool buffer_flag = false;               // Booléen permettant de savoir quand les buffers audio sont remplis

void setup() {
  Serial.begin(9600);           // Set's up Serial Communication at certain speed.
  
  // Configure the pushbutton pins
  pinMode(recPin, INPUT_PULLUP);
  pinMode(stopPin, INPUT_PULLUP);

  // Initialize the SD card
  while (!(SD.begin(BUILTIN_SDCARD))) {
    // stop here if no SD card, but print a message
      Serial.println("Unable to access the SD card");
      delay(500);
  }
  //Serial.println("Setup Done");
}

void loop() {
// Dans tous les cas :
  currentTime = millis();                     //On prend le temps de début de la boucle
  buttonRecord.update();                      //On vérifie l'état du bouton record
  buttonStop.update();                        //On vérifie l'état du bouton stop

  buffer_flag = AudioMic.acquire(currentTime - startTime);           // Acquisition de l'audio
  if(buffer_flag == true){                    // Si les buffers audio sont remplis :
 //   Sensors.acquire(currentTime - startTime);   // Acquisition des capteurs
  }

// Actions sur transitions :
  if((mode == 0)&&(buttonRecord.fallingEdge())){  // Transition état 0 vers état 1
    AudioMic.startRecording();                      // Création du fichier AUDIO dans la carte SD
  //  Sensors.startRecording();                       // Création du fichier SENSOR dans la carte SD
    startTime = currentTime;                        // Relevé du temps de commencement de l'enregistrement
  }
  if((mode == 1)&&(buttonStop.fallingEdge())){    // Transition état 1 vers état 0
    AudioMic.stopRecording();                       // Fermeture du fichier AUDIO dans la carte SD
  //  Sensors.stopRecording();                        // Fermeture du fichier SENSOR dans la carte SD
    digitalWrite(ledpin, LOW);                      // On éteint la LED (qui clignotait si ce n'est pas le premier enregistrement depuis que la Teensy est allumée
  }

// Machine à états :
  switch (mode){
    case 0 : //Mode sans écriture sur carte SD
      if (buttonRecord.fallingEdge()){    // Si on appui sur le bouton Play :
        mode = 1;                           // On passe au mode 1 (mode AVEC écriture sur la carte SD)
      }
      else{                               // Sinon :
        AudioMic.continueJustStreaming();   // La fonction d'acquisition de l'audio NE PEUT PAS écrire les données sur la carte SD
     //   Sensors.continueJustStreaming();    // La fonction d'acquisition des capteurs NE PEUT PAS écrire les données sur la carte SD
      }
      break;
    case 1 : //Mode avec écriture sur carte SD
      if (buttonStop.fallingEdge()){      // Si on appui sur le bouton Stop :
        mode = 0;                           // On passe au mode 0 (mode SANS écriture sur la carte SD)
      }
      else{                               // Sinon :
        AudioMic.continueRecording();       // La fonction d'acquisition de l'audio PEUT écrire les données sur la carte SD
    //    Sensors.continueRecording();        // La fonction d'acquisition des capteurs PEUT écrire les données sur la carte SD
      }
      blinkingLight();                    // On fait clignoter la LED pour informer l'utilisateur que le système enregistre sur la carte SD
      break;
  }
}

void blinkingLight(){
  if((currentTime - lastLight) >= 500){             // Fonction LED qui clignote pendant qu'on écrit sur la carte SD
        digitalWrite(ledpin, !digitalRead(ledpin)); // *************************************************************
        lastLight = currentTime;                    // *************************************************************
      }
}
