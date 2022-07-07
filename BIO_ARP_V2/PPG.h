#ifndef PPG_h
#define PPG_h

#include "Arduino.h"

class PPG{
  public:
    PPG(int PPGpin);
    PPG();
    int acquire();
    void setPPGpin(int PPGpin);
    int getPPGpin();
  private:
    int _PPGpin;
};

#endif
