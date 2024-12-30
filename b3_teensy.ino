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
#include "RawFile.h"


//Boutons physiques :
int stopPin = 3;
int recPin = 2;

// Bounce objects to easily and reliably read the buttons
Bounce buttonRecord = Bounce(recPin, 8);
Bounce buttonStop = Bounce(stopPin, 8);  // 8 = 8 ms debounce time

//Global objects :
AudioShield AudioMic;  // Créationde l'objet AudioMic de la classe AudioShield (avec les paramètre du constructeur)
RawFile RawFile;
//Time objects :
int lastLight = 0;    // Temps auquel la led à changer d'état pour la dernière fois
int currentTime = 0;  // Temps au début de chaque loop (main)
int startTime = 0;    // Temps de début de l'enregistrement sur carte SD


//Private local function
void blinkingLight();


//Others Global variables :
const int chipSelect = BUILTIN_SDCARD;  // Select the right chip number for SPI communication
int ledpin = 13;                        // Pin de la LED (13 pour celle intégrée à la TEENSY
int mode = 0;                           // Intialisation de l'état de la machine à états
bool buffer_flag = false;               // Booléen permettant de savoir quand les buffers audio sont remplis


/**
 * @brief Fonction de configuration exécutée une seule fois au démarrage du programme.
 *
 * La fonction `setup()` est appelée une seule fois au démarrage du programme Arduino.
 * Elle configure la communication série (UART) à une vitesse de 115200 bauds.
 * Elle configure les broches des boutons-poussoirs `recPin` et `stopPin` en tant que broches d'entrée avec résistance de rappel activée (INPUT_PULLUP).
 * Elle initialise la carte SD en utilisant `SD.begin(BUILTIN_SDCARD)`.
 * Si la carte SD n'est pas accessible, elle affiche "Unable to access the SD card" sur le moniteur série et attend pendant 500 ms avant de réessayer.
 */
void setup() {
  Serial.begin(115200);  // Set's up Serial Communication at certain speed.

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

/**
 * @brief Fonction principale qui s'exécute en boucle indéfiniment après la configuration.
 *
 * La fonction `loop()` est exécutée en boucle une fois que la fonction `setup()` a été exécutée au démarrage du programme.
 * Dans cette boucle, le code est exécuté en continu jusqu'à ce que l'alimentation soit coupée ou que le programme soit interrompu.
 * À chaque itération de la boucle :
 * - On met à jour la variable `currentTime` avec la valeur actuelle de millis() (temps écoulé depuis le démarrage du programme).
 * - On vérifie l'état du bouton `buttonRecord` en appelant la fonction `update()` pour savoir s'il a été pressé ou relâché.
 * - On vérifie l'état du bouton `buttonStop` de la même manière.
 * - On enregistre les données avec la fonction `RawFile.Recording(currentTime - startTime)`.
 * - On utilise une machine à états (switch-case) pour déterminer le comportement du programme en fonction du mode actuel.
 *   - Si le mode est 0 (mode sans écriture sur carte SD) et le bouton `buttonRecord` est appuyé, on passe au mode 1 (mode avec écriture sur carte SD) en appelant `RawFile.startRecording()`.
 *   - Si le mode est 0 et le bouton `buttonRecord` n'est pas appuyé, on continue le streaming des données sans enregistrement sur la carte SD en appelant `RawFile.continueJustStreaming()`.
 *   - Si le mode est 1 (mode avec écriture sur carte SD) et le bouton `buttonStop` est appuyé, on arrête l'enregistrement sur la carte SD en appelant `RawFile.stopRecording()`, on éteint la LED (`digitalWrite(ledpin, LOW)`), et on passe au mode 0 (mode sans écriture sur carte SD).
 *   - Si le mode est 1 et le bouton `buttonStop` n'est pas appuyé, on continue l'enregistrement sur la carte SD en appelant `RawFile.continueRecording()`, et on fait clignoter la LED en appelant `blinkingLight()` pour informer l'utilisateur que le système enregistre sur la carte SD.
 */
void loop() {
  // Dans tous les cas :
  currentTime = millis();  //On prend le temps de début de la boucle
  buttonRecord.update();   //On vérifie l'état du bouton record
  buttonStop.update();     //On vérifie l'état du bouton stop

  RawFile.Recording(currentTime - startTime);


  // Machine à états :
  switch (mode) {
    case 0:                              //Mode sans écriture sur carte SD
      if (buttonRecord.fallingEdge()) 
      {  // Si on appui sur le bouton Play :
        RawFile.startRecording();
        startTime = currentTime;  // Relevé du temps de commencement de l'enregistrement
        mode = 1;                 // On passe au mode 1 (mode AVEC écriture sur la carte SD)
      } 
      else 
      {                    // Sinon :
        RawFile.continueJustStreaming();
      }
      break;
    case 1:                            //Mode avec écriture sur carte SD
      if (buttonStop.fallingEdge()) 
      {  // Si on appui sur le bouton Stop :
        RawFile.stopRecording();
        digitalWrite(ledpin, LOW);  // On éteint la LED (qui clignotait si ce n'est pas le premier enregistrement depuis que la Teensy est allumée
        mode = 0;                   // On passe au mode 0 (mode SANS écriture sur la carte SD)
      } 
      else 
      {                      // Sinon :
        RawFile.continueRecording();
      }
      blinkingLight();  // On fait clignoter la LED pour informer l'utilisateur que le système enregistre sur la carte SD
      break;
  }
}

/**
 * @brief Fait clignoter la LED pendant l'enregistrement sur la carte SD.
 *
 * La fonction `blinkingLight()` est utilisée pour faire clignoter la LED pendant l'enregistrement sur la carte SD.
 * Elle vérifie si le temps écoulé depuis la dernière inversion de l'état de la LED (lastLight) est supérieur ou égal à 500 millisecondes (0,5 seconde).
 * Si c'est le cas, elle inverse l'état de la LED en utilisant `digitalWrite(ledpin, !digitalRead(ledpin))`, ce qui permet de faire clignoter la LED.
 * Elle met ensuite à jour le temps de la dernière inversion (lastLight) avec le temps actuel (currentTime) pour être utilisé lors de la prochaine itération.
 */
void blinkingLight() {
  if ((currentTime - lastLight) >= 500) {        // Fonction LED qui clignote pendant qu'on écrit sur la carte SD
    digitalWrite(ledpin, !digitalRead(ledpin));  // *************************************************************
    lastLight = currentTime;                     // *************************************************************
  }
}

