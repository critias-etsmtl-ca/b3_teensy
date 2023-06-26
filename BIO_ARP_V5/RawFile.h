#ifndef RawFile_h
#define RawFile_h

#include "PPG.h"
#include "Accel.h"
#include "ECG.h"
#include "Gauge.h"
#include "ComUART.h"

typedef struct {
    int currentTime;
    int16_t earHB;
    int16_t heartHB;
    int16_t breath;
    int16_t therm;
    float accelx;
    float accely;
    float accelz;
} csvData;



class RawFile{
  public:
    RawFile();
    bool acquire(int currentTime);
    void startRecording();
    void Recording(int currentTime);
    void continueRecording();  
    void continueJustStreaming();
    void stopRecording();
    void setRecordFlag(bool flag);
    File frec;
    csvData csvData;  
  private:
    bool record_flag;  
    Gauge        _Breathing;                                     // Create Gauge object with the Gauge class
    PPG          _SignalPPG;                                     // Create signalPPG object with the PPG class
    ECG          _SignalECG;                                     // Create signalECG object with the ECG class
    Accel        _Accel;                                         // Create accel object with the Accel class
    ComUART      _ComUART1;
   
};






#endif