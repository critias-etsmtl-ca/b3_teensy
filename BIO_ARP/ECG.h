#ifndef ECG_h
#define ECG_h

#include "Arduino.h"

class ECG{
  public:
    ECG(int LOp, int LOm, int SDN, int ecgpin);
    ECG();
    unsigned int acquire();
    void setecgpin(int ecgpin);
    void setLOp(int LOp);
    void setLOm(int LOm);
    void setSDN(int SDN);
    int getecgpin();
    int getLOp();
    int getLOm();
    int getSDN();
  private:
    int _ecgpin;
    int _LOp;
    int _LOm;
    int _SDN;
};

#endif
