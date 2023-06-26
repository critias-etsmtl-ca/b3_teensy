#include <Bounce.h>
#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>
#include "AudioShield.h"
#include "RawFile.h"


extern RawFile RawFile;


// GUItool: begin automatically generated code
AudioInputI2S i2s2;       //xy=105,63
AudioAnalyzePeak peak1;   //xy=278,108
AudioRecordQueue queue1;  //xy=281,63
AudioPlaySdRaw playRaw1;  //xy=302,157
AudioOutputI2S i2s1;      //xy=470,120
AudioConnection patchCord1(i2s2, 0, queue1, 0);
AudioConnection patchCord2(i2s2, 0, peak1, 0);
AudioConnection patchCord3(playRaw1, 0, i2s1, 0);
AudioConnection patchCord4(playRaw1, 0, i2s1, 1);
AudioControlSGTL5000 sgtl5000_1;  //xy=265,212
// GUItool: end automatically generated code

AudioShield::AudioShield() {
  const int _myInput = AUDIO_INPUT_MIC;
  // Audio connections require memory, and the record queue uses this memory to buffer incoming audio.
  AudioMemory(60);
  // Enable the audio shield, select input, and enable output
  sgtl5000_1.enable();
  sgtl5000_1.inputSelect(_myInput);
  sgtl5000_1.micGain(40);
  sgtl5000_1.volume(0.4);
  queue1.begin();
  Serial.println("queue 1 begin");
}


bool AudioShield::acquire() {

  if (queue1.available() >= 2) {                                                                 // Quand tous les buffers sont pleins                                                       // MEMOIRE TAMPON
    memcpy(audio_buffer, queue1.readBuffer(), SIZE_HALF_BUFFER_AUDIO);                           // COPIE LA 1ERE MOITIE DE READ BUFFER DANS LA MEMOIRE TAMPON
    queue1.freeBuffer();                                                                         // ON EFFACE CE QUI A ETE LU
    memcpy(audio_buffer + SIZE_HALF_BUFFER_AUDIO, queue1.readBuffer(), SIZE_HALF_BUFFER_AUDIO);  // COPIE LA 2EME MOITIE DE READ BUFFER DANS LA MEMOIRE TAMPON
    queue1.freeBuffer();                                                                         // ON EFFACE CE QUI RESTE

    return true;
  } 
 return false;
}

void AudioShield::cleaningBuffer() {
  while (queue1.available() > 0) {
    RawFile.frec.write((byte*)queue1.readBuffer(), SIZE_HALF_BUFFER_AUDIO);
    queue1.freeBuffer();
  }
}

void AudioShield::adjustMicLevel(float level) {
  sgtl5000_1.volume(level);
}

int AudioShield::getAvailableQueue() {
  return queue1.available();
}
