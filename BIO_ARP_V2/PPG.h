#ifndef PPG_h
#define PPG_h

#include "Arduino.h"

class PPG{
  public:
    PPG(int ppgpin);
    PPG();
    unsigned int acquire();
    void setppgpin(int ppgpin);
    int getppgpin();
  private:
    int _ppgpin;
};

#endif
