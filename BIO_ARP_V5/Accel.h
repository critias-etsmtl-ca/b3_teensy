#ifndef Accel_h
#define Accel_h

#include "Arduino.h"

class Accel{
  public:
    Accel();
    String acquire();
    void setaccelpin(int accelpin);
    int getaccelpin();
    float Accel::acquirex;
    float Accel::acquirey;
    float Accel::acquirez;
};

#endif
