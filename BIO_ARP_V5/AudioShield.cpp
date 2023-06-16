#include <Bounce.h>
#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>
#include "AudioShield.h"
#include "Sensors.h"

#define FILE_BASE_NAME "ALL_DATA"
#define SIZE_BUFFER 192
#define SIZE_HALF_BUFFER SIZE_BUFFER/2
//Other Global Variables :
const uint8_t BASE_NAME_SIZE = sizeof(FILE_BASE_NAME) - 1;
char fileName1[] = FILE_BASE_NAME "00.raw";

extern Sensors Sensors;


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

AudioShield::AudioShield(){
  const int _myInput = AUDIO_INPUT_MIC;
  record_flag = false;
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

void AudioShield::startRecording(){
  Serial.println("startRecording");
  
  while (SD.exists(fileName1)) {
    if (fileName1[BASE_NAME_SIZE + 1] != '9') {
     fileName1[BASE_NAME_SIZE + 1]++;
    } 
    else if (fileName1[BASE_NAME_SIZE] != '9') {
      fileName1[BASE_NAME_SIZE + 1] = '0';
      fileName1[BASE_NAME_SIZE]++;
    } 
    else {
      Serial.println(F("Can't create file name"));
      return;
    }
  }
  
  frec = SD.open(fileName1, FILE_WRITE);
  
}

bool AudioShield::acquire(int currentTime){

  if (queue1.available() >= 2) {                  // Quand tous les buffers sont pleins
    byte buffer[SIZE_BUFFER];                             // MEMOIRE TAMPON
    memcpy(buffer, queue1.readBuffer(), SIZE_HALF_BUFFER);     // COPIE LA 1ERE MOITIE DE READ BUFFER DANS LA MEMOIRE TAMPON
    queue1.freeBuffer();                          // ON EFFACE CE QUI A ETE LU
    memcpy(buffer+SIZE_HALF_BUFFER, queue1.readBuffer(), SIZE_HALF_BUFFER); // COPIE LA 2EME MOITIE DE READ BUFFER DANS LA MEMOIRE TAMPON
    queue1.freeBuffer();                          // ON EFFACE CE QUI RESTE
    
    Sensors.acquire(currentTime);

    if(record_flag = true){
      frec.write(buffer, sizeof(buffer));

      frec.write(&currentTime, sizeof(currentTime));
      frec.write(&Sensors._earHB, sizeof(Sensors._earHB));
      frec.write(&Sensors._heartHB, sizeof(Sensors._heartHB));
      frec.write(&Sensors._breath, sizeof(Sensors._breath));
      frec.write(&Sensors._therm, sizeof(Sensors._therm));
      frec.write(&Sensors._accelx, sizeof(Sensors._accelx));
      frec.write(&Sensors._accely, sizeof(Sensors._accely));
      frec.write(&Sensors._accelz, sizeof(Sensors._accelz));

    }
    return true;  
  }
  else{return false;}
}

void AudioShield::continueRecording(){
  if(record_flag == false){
    record_flag = true;
  }
}

void AudioShield::continueJustStreaming(){
  if(record_flag == true){
    record_flag = false;
  }
}

void AudioShield::stopRecording(){
  Serial.println("stopRecording");
  //queue1.end();
  while (queue1.available() > 0) {
    frec.write((byte*)queue1.readBuffer(), SIZE_HALF_BUFFER);
    queue1.freeBuffer();
  }
  frec.close();
}

void AudioShield::setRecordFlag(bool flag){
  record_flag = flag;
}

void AudioShield::adjustMicLevel(float level){
  sgtl5000_1.volume(level);
}
