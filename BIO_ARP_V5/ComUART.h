#ifndef ComUART_h
#define ComUART_h

#include "Arduino.h"

class ComUART{
  public:
    ComUART();
    void sendValue(int16_t CPT1,int16_t CPT2,int16_t CPT3,int16_t CPT4);
  private:
    char _val1[2];
    char _val2[2];
    char _val3[2];
    char _val4[2];
};

#endif
