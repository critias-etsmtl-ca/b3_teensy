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
#include "DFRobot_MAX30102.h"

//hardware objects :
DFRobot_MAX30102 particleSensor;
AudioShield AudioMic;  

//Software Object
RawFile RawFile;

//Time objects :
unsigned long lastLight = 0;    // LED Periode
unsigned long currentTime = 0;  // Streaming Periode variable
unsigned long startTime = 0;    // Streaming Periode variable

//Pins Definition :
const int chipSelect = BUILTIN_SDCARD;  // for internal SD Card
int ledpin = 13;  
int stopPin = 3;
int recPin = 2;

//Machine State Variables :
volatile bool Record = 0;
volatile bool Start_Recording_Button_First_Clicked=1;
volatile bool Stop_Recording_Button_First_Clicked=1;

//ISR Params
const unsigned long debounceDelay = 10;
volatile unsigned long lastRecInterruptTime = 0;
volatile unsigned long lastStopInterruptTime = 0;

/**
 * @brief Initializes the system and its components.
 * 
 * The `setup` function is called once when the microcontroller boots up or resets.
 * It performs the following operations:
 * - Initializes serial communication at a baud rate of 115200.
 * - Configures the `recPin` and `stopPin` as input pins with internal pull-up resistors.
 * - Sets up external interrupts on the `recPin` and `stopPin` for handling play and stop buttons.
 * - (Optional) Configures and initializes the MAX30102 sensor, if included in the platform.
 * 
 * @note The MAX30102 setup can be commented out if the sensor is not used.
 */
void setup() 
{
  
  Serial.begin(115200);  // Set's up Serial Communication at certain speed.

  // Configure the pushbutton pins
  pinMode(recPin, INPUT_PULLUP);
  pinMode(stopPin, INPUT_PULLUP);

  // Configure two Pins as an external interrupts (Button Play and Stop)
  attachInterrupt(digitalPinToInterrupt(recPin), recISR, FALLING);
  attachInterrupt(digitalPinToInterrupt(stopPin), stopISR, FALLING);

//Note: Comment this part of code if you are not using the MAX30102 in the platform.--------------------------------------------
/*
  // Setup the MAX30102
  while (!particleSensor.begin()) {
    Serial.println("MAX30102 was not found");
    delay(1000);
  } */
  // Configure the MAX30102 
//  particleSensor.sensorConfiguration(/*ledBrightness=*/0xFF, /*sampleAverage=*/SAMPLEAVG_1, \
//                                  /*ledMode=*/MODE_REDONLY, /*sampleRate=*/SAMPLERATE_800, \
//                                  /*pulseWidth=*/PULSEWIDTH_411, /*adcRange=*/ADCRANGE_16384);
  
  //-----------------------------------------------------------------------------------------------------------------------------
}


/**
 * @brief Main loop for the application.
 * 
 * The `loop` function runs continuously after the `setup` function has completed. 
 * It handles the streaming and recording state, manages file operations on the SD card, 
 * and provides user feedback through LED indicators.
 * 
 * It performs the following actions:
 * - Updates the `currentTime` with the elapsed time since the last reset.
 * - Calls the method to handle streaming and recording based on the elapsed time.
 * - Checks if the recording should start when the record button is clicked for the first time:
 *   - Initializes the SD card and verifies accessibility.
 *   - Creates a new file for recording if the SD card is accessible.
 * - Checks if the recording should stop when the stop button is clicked:
 *   - Cleans the buffer and closes the file.
 * - Blinks an LED to indicate that recording is in progress.
 */
void loop() 
{
  currentTime = millis(); 

  //Stream Or RecordAndStream State
  RawFile.Streaming_And_Recording_If(currentTime - startTime);

  if(Record&&Start_Recording_Button_First_Clicked)
  {
    if (!(SD.begin(BUILTIN_SDCARD))) 
    {
      Serial.println("Unable to access the SD card");
      Record=0;
      return;
    }
    //Create_File State
    if(!RawFile.Creat_The_File())
    {  
      Record=0;
      return;
    }

    Start_Recording_Button_First_Clicked=0;
    Stop_Recording_Button_First_Clicked=1;
    startTime = currentTime;
  }

  if(!Record&&Stop_Recording_Button_First_Clicked)
  {
    //CleanBufferAndCloseFile State
    RawFile.CleanbufferAndCloseFile();
    Stop_Recording_Button_First_Clicked=0;
    Start_Recording_Button_First_Clicked=1;
    digitalWrite(ledpin, LOW);
  }
  if(Record)
  {
    blinkingLight();  // On fait clignoter la LED pour informer l'utilisateur que le système enregistre sur la carte SD
  }

}

/**
 * @brief Toggles the LED state to create a blinking effect.
 * 
 * This function is responsible for blinking an LED at a regular interval 
 * while recording data to the SD card. It checks if 500 milliseconds have 
 * elapsed since the last toggle and, if so, changes the LED state.
 * 
 * The LED is turned on or off to provide visual feedback to the user that 
 * the system is actively recording data.
 */
void blinkingLight() 
{
  if ((currentTime - lastLight) >= 500) 
  {
    digitalWrite(ledpin, !digitalRead(ledpin));
    lastLight = currentTime;
  }
}

/**
 * @brief Interrupt Service Routine for the record button.
 * 
 * This function is called when the record button is pressed. It checks 
 * for debounce to prevent multiple triggers within a short time. If the 
 * button press is valid, it sets the recording state to active and 
 * updates the last interrupt time.
 */
void recISR() {
  unsigned long currentTime = millis();
  if (currentTime - lastRecInterruptTime > debounceDelay) {
    // Execute only if the last interrupt was more than debounceDelay ago
    Serial.println("Record button pressed!");
    Record=1;
    lastRecInterruptTime = currentTime;
  }
}

/**
 * @brief Interrupt Service Routine for the stop button.
 * 
 * This function is called when the stop button is pressed. It checks 
 * for debounce to prevent multiple triggers within a short time. If the 
 * button press is valid, it sets the recording state to inactive and 
 * updates the last interrupt time.
 */
void stopISR() {
  unsigned long currentTime = millis();
  if (currentTime - lastStopInterruptTime > debounceDelay) {
    // Execute only if the last interrupt was more than debounceDelay ago
    Serial.println("Stop button pressed!");
    Record=0;
    lastStopInterruptTime = currentTime;
  }
}