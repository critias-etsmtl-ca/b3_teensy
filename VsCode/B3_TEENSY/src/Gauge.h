#ifndef Gauge_h
#define Gauge_h

#include "Arduino.h"

class Gauge{
  public:
    Gauge(int gaugepin);
    Gauge();
    int16_t acquire();
    void setgaugepin(int gaugepin);
    int getgaugepin();
  private:
    int _gaugepin;
};

#endif
