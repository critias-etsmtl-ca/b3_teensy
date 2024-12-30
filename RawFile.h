#ifndef RawFile_h
#define RawFile_h

#define SamplingRateOfStreaminandRecording 500   //Hz
#define SamplingRateOfWritingToTheTerminal 20  //Hz
#define Period_Of_Auto_Saving  300000  //ms

#include "PPG.h"
#include "Accel.h"
#include "ECG.h"
#include "Gauge.h"
#include "ComUART.h"

extern volatile bool Record;
extern volatile bool Start_Recording_Button_First_Clicked;
extern volatile bool Stop_Recording_Button_First_Clicked;

typedef struct
{
  int currentTime;
  int16_t earHB;
  int16_t heartHB;
  int16_t breath;
  int16_t therm;
  float accelx;
  float accely;
  float accelz;
} csvData;

class RawFile
{
public:
  RawFile();
  bool acquire(int currentTime);
  uint8_t Creat_The_File();
  void Streaming_And_Recording_If(int currentTime);
  void CleanbufferAndCloseFile();
  File frec;
  csvData csvData;

private:
  Gauge _Breathing; // Create Gauge object with the Gauge class
  PPG _SignalPPG;   // Create signalPPG object with the PPG class
  ECG _SignalECG;   // Create signalECG object with the ECG class
  Accel _Accel;     // Create accel object with the Accel class
  ComUART _ComUART1;
};

#endif