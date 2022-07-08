#ifndef Mic_h
#define Mic_h

#include "Arduino.h"

class Mic{
  public:
    Mic(int micpin);
    Mic();
    unsigned int acquire();
    void setmicpin(int micpin);
    int getmicpin();
  private:
    int _micpin;
};

#endif
