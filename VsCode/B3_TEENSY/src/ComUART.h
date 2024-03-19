#ifndef ComUART_h
#define ComUART_h

#include "Arduino.h"

class ComUART{
  public:
    ComUART();
    void mainUART(int16_t PPG, int16_t ECG, int16_t Jauge, int16_t accelx,int16_t accely,int16_t accelz,int16_t thermistance);
    void sendingData();
    void buffering5ms(int16_t CPT1, int16_t CPT2, int16_t CPT3, int16_t CPT4, int16_t CPT5, int16_t CPT6, int16_t CPT7); // Autant de variable que de valeurs de capteurs
  private:
    char Val1[4];
    char Val2[4];
    char Val3[4];
    char Val4[4];
    char Val5[4];
    char Val6[4];
    char Val7[4];
    char buff[4 * 7];
    int i;
};

#endif
