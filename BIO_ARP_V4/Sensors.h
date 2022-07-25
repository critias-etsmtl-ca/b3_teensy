#ifndef Sensors_h
#define Sensors_h

#include "Arduino.h"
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
    void Sensors::plot();
    void Sensors::acquire();
  private:
    File  MyFile;
    Gauge Breathing;                                     // Create Gauge object with the Gauge class
    PPG   SignalPPG;                                     // Create signalPPG object with the PPG class
    ECG   SignalECG;                                     // Create signalECG object with the ECG class
};

#endif
