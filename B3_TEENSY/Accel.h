#ifndef Accel_h
#define Accel_h

#include "Arduino.h"

class Accel{
  public:
    Accel();
    void acquire();
    void setaccelpin(int accelpin);
    int getaccelpin();
    float temperature;

    float acceleration_x;
    float acceleration_y;
    float acceleration_z;

    float gyro_x;
    float gyro_y;
    float gyro_z;

    float magnetic_x;
    float magnetic_y;
    float magnetic_z;
};

#endif
