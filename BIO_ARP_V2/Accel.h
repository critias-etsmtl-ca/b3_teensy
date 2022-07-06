#ifndef Accel_h
#define Accel_h

#include "Arduino.h"

class Accel{
  public:
    Accel(int accelpin);
    Accel();
    unsigned int acquire();
    void setaccelpin(int accelpin);
    int getaccelpin();
  private:
    int _accelpin;
};

#endif
