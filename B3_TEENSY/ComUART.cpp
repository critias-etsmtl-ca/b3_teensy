#include "Arduino.h"
#include "ComUART.h"

ComUART::ComUART(){
  Serial8.begin(115200);
  int i = 0;
}

void ComUART::mainUART(int16_t PPG, int16_t ECG, int16_t Jauge, int16_t accelx,int16_t accely,int16_t accelz,int16_t thermistance){
  buffering5ms(PPG, ECG, Jauge, accelx,accely,accelz, thermistance);
  if (i == 4)
  {
    sendingData();
    i = 0;
  }
}

void ComUART::buffering5ms(int16_t CPT1, int16_t CPT2, int16_t CPT3, int16_t CPT4, int16_t CPT5, int16_t CPT6, int16_t CPT7) // Autant de variable que de valeurs de capteurs

{

  // ------------Mis en forme de la donnée 16 bits en 2 fois 8-----------------
  
  Val1[0+i] = CPT1 >> 8;
  Val1[1+i] = CPT1 & 0x00FF;

  Val2[0+i] = CPT2 >> 8;
  Val2[1+i] = CPT2 & 0x00FF;

  Val3[0+i] = CPT3 >> 8;
  Val3[1+i] = CPT3 & 0x00FF;

  Val4[0+i] = CPT4 >> 8;
  Val4[1+i] = CPT4 & 0x00FF;

  Val5[0+i] = CPT5>>8;
  Val5[1+i] = CPT5 & 0x00FF;

  Val6[0+i] = CPT6>>8;
  Val6[1+i] = CPT6 & 0x00FF;

  Val7[0+i] = CPT7>>8;
  Val7[1+i] = CPT7 & 0x00FF;

  i += 2;
  // Ajouter des lignes si plus de capteurs
}

void ComUART::sendingData()
{
  // ----------------------------------------------
  buff[0] = Val1[0];
  buff[1] = Val1[1];
  
  buff[2] = Val2[0];
  buff[3] = Val2[1];
  
  buff[4] = Val3[0];
  buff[5] = Val3[1];
  
  buff[6] = Val4[0];
  buff[7] = Val4[1];
  
  buff[8] = Val5[0];
  buff[9] = Val5[1];
  
  buff[10] = Val6[0];
  buff[11] = Val6[1];

  buff[12] = Val7[0];
  buff[13] = Val7[1];
  
  buff[14] = Val1[2];
  buff[15] = Val1[3];
  
  buff[16] = Val2[2];
  buff[17] = Val2[3];
  
  buff[18] = Val3[2];
  buff[19] = Val3[3];
  
  buff[20] = Val4[2];
  buff[21] = Val4[3];
  
  buff[22] = Val5[2];
  buff[23] = Val5[3];
  
  buff[24] = Val6[2];
  buff[25] = Val6[3];
  
  buff[26] = Val7[2];
  buff[27] = Val7[3];
  // ----------------------------------------------
  Serial8.write(buff, 28);
}
