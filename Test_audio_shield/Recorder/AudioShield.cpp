#include <Bounce.h>
#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>
#include "AudioShield.h"

AudioShield::AudioShield(){
  // GUItool: begin automatically generated code
  AudioInputI2S            i2s2;           //xy=105,63
  AudioAnalyzePeak         peak1;          //xy=278,108
  AudioRecordQueue         queue1;         //xy=281,63
  AudioPlaySdRaw           playRaw1;       //xy=302,157
  AudioOutputI2S           i2s1;           //xy=470,120
  AudioConnection          patchCord1(i2s2, 0, queue1, 0);
  AudioConnection          patchCord2(i2s2, 0, peak1, 0);
  AudioConnection          patchCord3(playRaw1, 0, i2s1, 0);
  AudioConnection          patchCord4(playRaw1, 0, i2s1, 1);
  AudioControlSGTL5000     sgtl5000_1;     //xy=265,212
  // GUItool: end automatically generated code

  // Bounce objects to easily and reliably read the buttons
  Bounce buttonRecord = Bounce(0, 8);
  Bounce buttonStop =   Bounce(1, 8);  // 8 = 8 ms debounce time
  Bounce buttonPlay =   Bounce(2, 8);
  
  const int _myInput = AUDIO_INPUT_MIC;

  // Audio connections require memory, and the record queue
  // uses this memory to buffer incoming audio.
  AudioMemory(60);

  // Enable the audio shield, select input, and enable output
  sgtl5000_1.enable();
  sgtl5000_1.inputSelect(_myInput);
  sgtl5000_1.volume(0.6);
}

void AudioShield::startRecording(){
  
}

void AudioShield::continueRecording(){
  
}

void AudioShield::stopRecording(){
  
}

void AudioShield::startPlaying(){
  
}

void AudioShield::continuePlaying(){
  
}

void AudioShield::stopPlaying(){
  
}

void AudioShield::adjustMicLevel(){
  
}
