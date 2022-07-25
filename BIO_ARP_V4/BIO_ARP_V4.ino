// Record sound as raw data to a SD card, and play it back.

// Three pushbuttons need to be connected:
//   Record Button: pin 0 to GND
//   Stop Button:   pin 1 to GND
//   Play Button:   pin 2 to GND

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
Bounce buttonRecord = Bounce(0, 8);
Bounce buttonStop =   Bounce(1, 8);  // 8 = 8 ms debounce time
Bounce buttonPlay =   Bounce(2, 8);

const int chipSelect = BUILTIN_SDCARD;             // Select the right chip number for SPI communication

AudioShield AudioMic;
Sensors Sensors;

// Remember which mode we're doing
// 0=stopped, 1=recording, 2=playing

void setup() {
  Serial.begin(9600);           // Set's up Serial Communication at certain speed.
  
  // Configure the pushbutton pins
  pinMode(0, INPUT_PULLUP);
  pinMode(1, INPUT_PULLUP);
  pinMode(2, INPUT_PULLUP);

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
  // First, read the buttons
  buttonRecord.update();
  buttonStop.update();
  buttonPlay.update();
  
  // Respond to button presses
  if (buttonRecord.fallingEdge()) {
    Serial.println("Record Button Press");
    if (AudioMic.getMode() == 2) {
      AudioMic.stopPlaying();
    }
    if (AudioMic.getMode() == 0) {
      AudioMic.startRecording();
      Sensors.startRecording();
    }
  }
  if (buttonStop.fallingEdge()) {
    Serial.println("Stop Button Press");
    if (AudioMic.getMode() == 1) {
      AudioMic.stopRecording();
      Sensors.stopRecording();
    }
    if (AudioMic.getMode() == 2) {
      AudioMic.stopPlaying();
    }
  }
  if (buttonPlay.fallingEdge()) {
    Serial.println("Play Button Press");
    if (AudioMic.getMode() == 1) {
      AudioMic.stopRecording();
      Sensors.stopRecording();
    }
    if (AudioMic.getMode() == 0) AudioMic.startPlaying();
  }

  // If we're playing or recording, carry on...
  if (AudioMic.getMode() == 1) {
    AudioMic.continueRecording();
    Sensors.continueRecording();
  }
  if (AudioMic.getMode() == 2) {
    AudioMic.continuePlaying();
  }
}
