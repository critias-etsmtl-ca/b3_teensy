#include <SD.h>
#include "AudioShield.h"
#include "RawFile.h"


#define FILE_BASE_NAME "ALL_DATA"

#define SIZE_BUFFER SIZE_BUFFER_AUDIO + 24

const int chipSelect = BUILTIN_SDCARD;
const uint8_t BASE_NAME_SIZE = sizeof(FILE_BASE_NAME) - 1;
char fileName1[] = FILE_BASE_NAME "00.raw";

//extern Sensors Sensors;
extern AudioShield AudioMic;

void RawFile::startRecording() {
  Serial.println("startRecording");

  while (SD.exists(fileName1)) {
    if (fileName1[BASE_NAME_SIZE + 1] != '9') {
      fileName1[BASE_NAME_SIZE + 1]++;
    } else if (fileName1[BASE_NAME_SIZE] != '9') {
      fileName1[BASE_NAME_SIZE + 1] = '0';
      fileName1[BASE_NAME_SIZE]++;
    } else {
      Serial.println(("Can't create file name"));
      return;
    }
  }

  frec = SD.open(fileName1, FILE_WRITE);
}


RawFile::RawFile() {
  record_flag = false;
}

bool RawFile::acquire(int currentTime) {
  if (AudioMic.acquire()) {

    csvData.currentTime = currentTime;
    csvData.earHB = _SignalPPG.acquire();
    csvData.heartHB = _SignalECG.acquire();
    csvData.breath = _Breathing.acquire();
    csvData.therm = (int16_t)(analogRead(A3) * 2 - 200);
    _Accel.acquire();
    csvData.accelx = _Accel.xvar;
    csvData.accely = _Accel.yvar;
    csvData.accelz = _Accel.zvar;

    _ComUART1.mainUART(csvData.earHB, csvData.heartHB / 3, csvData.breath * 100, csvData.therm / 2, csvData.accelx * 15, csvData.accely * 15, csvData.accelz * 15);

    return true;
  }
  return false;
}

void RawFile::Recording(int currentTime) {

  if (RawFile::acquire(currentTime)) {
    if (record_flag) {
      byte buffer[SIZE_BUFFER];
      byte* ptr = buffer;

      memcpy(ptr, AudioMic.audio_buffer, sizeof(AudioMic.audio_buffer));
      ptr += sizeof(AudioMic.audio_buffer);
      memcpy(ptr, &csvData, sizeof(csvData));

      //static long int frec_write_cpt = 0;
      //frec_write_cpt++;
      //if (frec_write_cpt == 2) {
      //  frec.write(AudioMic.audio_buffer, sizeof(AudioMic.audio_buffer));
      //  frec_write_cpt=0;
      //}

    //  static int y = 0;
    //  y++;
    //  if (y == 10) {
    //    frec.write(AudioMic.audio_buffer, sizeof(AudioMic.audio_buffer));
    //    y = 0;
    //  }

     // frec.write(AudioMic.audio_buffer, sizeof(AudioMic.audio_buffer)); 
     // frec.write(&csvData.currentTime, sizeof(csvData.currentTime));
     // frec.write(&csvData.earHB, sizeof(csvData.earHB));
     // frec.write(&csvData.heartHB, sizeof(csvData.heartHB));
     // frec.write(&csvData.breath, sizeof(csvData.breath));
     // frec.write(&csvData.therm, sizeof(csvData.therm));
     // frec.write(&csvData.accelx, sizeof(csvData.accelx));
     // frec.write(&csvData.accely, sizeof(csvData.accely));
     // frec.write(&csvData.accelz, sizeof(csvData.accelz));

      frec.write(buffer, sizeof(buffer));
      
      //static long int tx = 0;
      //char FileBuffer[50];
      //// Faire la meme chose pour l'ecriture SD static int tx = 0;
      //  tx ++;
      //  if (tx == 20) {
      //    sprintf(FileBuffer, "%d,%d,%d,%d,%d,%f,%f,%f",
      //            csvData.currentTime,
      //            csvData.earHB,
      //            csvData.heartHB,
      //            csvData.breath,
      //            csvData.therm,
      //            csvData.accelx,
      //            csvData.accely,
      //            csvData.accelz);
      //    Serial.println(FileBuffer);
      //    tx = 0;
      //  }
    }
  }
}


void RawFile::continueRecording() {
  if (record_flag == false) {
    record_flag = true;
  }
}

void RawFile::continueJustStreaming() {
  if (record_flag == true) {
    record_flag = false;
  }
}


void RawFile::stopRecording() {
  AudioMic.cleaningBuffer();
  record_flag = false;
  frec.close();
  Serial.println("Stop Recording");
}


void RawFile::setRecordFlag(bool flag) {
  record_flag = flag;
}