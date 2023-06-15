#ifndef Sensors_h
#define Sensors_h

#include "Arduino.h"
#include "ComUART.h"
#include "PPG.h"
#include "Accel.h"
#include "ECG.h"
#include "Gauge.h"
#include <SPI.h>
#include <SD.h>

class Sensors{
  public:
    Sensors();
    void startRecording();
    void continueRecording();
    void stopRecording();
    void Sensors::acquire(int currentTime);
    void Sensors::setRecordFlag(bool record);
    void continueJustStreaming();
  private:
    File  MyFile;
    Gauge        _Breathing;                                     // Create Gauge object with the Gauge class
    PPG          _SignalPPG;                                     // Create signalPPG object with the PPG class
    ECG          _SignalECG;                                     // Create signalECG object with the ECG class
    Accel        _Accel;                                         // Create accel object with the Accel class
    ComUART      _ComUART1;
  public : 
    int16_t      _earHB;
    int16_t      _heartHB;
    bool         _record;
    int16_t      _breath;
    int16_t      _therm;
    
    int16_t _accelx ;
    int16_t _accely ;
    int16_t _accelz ;

};

#endif
