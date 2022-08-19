#ifndef Accel_h
#define Accel_h

#include "Arduino.h"

class Accel{
  public:
    Accel();
    void acquire();
    void setaccelpin(int accelpin);
    int getaccelpin();
    float xvar;
    float yvar;
    float zvar;
};

#endif
