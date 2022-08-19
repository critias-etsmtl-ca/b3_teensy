#include "Arduino.h"
#include "ComUART.h"

ComUART::ComUART(){
  Serial1.begin(115200);
  _val1[0]="";
  _val1[1]="";
  _val2[0]="";
  _val2[1]="";
  _val3[0]="";
  _val3[1]="";
  _val4[0]="";
  _val4[1]="";
}

void ComUART::sendValue(int16_t CPT1,int16_t CPT2,int16_t CPT3,int16_t CPT4) // Autant de variable que de valeurs de capteurs
  
  {
    //Mis en forme de la donnée 16 bits en 2x8 bits :
    _val1[0] = CPT1>>8;
    _val1[1] = CPT1 & 0x00FF;
    _val2[0] = CPT2>>8;
    _val2[1] = CPT2 & 0x00FF;
    _val3[0] = CPT3>>8;
    _val3[1] = CPT3 & 0x00FF;
    _val4[0] = CPT4>>8;
    _val4[1] = CPT4 & 0x00FF;
    // Ajouter des lignes si plus de capteurs 

    //Envoie de la donnée en UART PORT1
    //Format 1 donnée => 2 x 8 bits 
    //Data capteur 1   
    Serial1.print(_val1[0]);
    Serial1.print(_val1[1]);
    //Data capteur 2 
    Serial1.print(_val2[0]);
    Serial1.print(_val2[1]);
    //Data capteur 3 
    Serial1.print(_val3[0]);
    Serial1.print(_val3[1]);
    //Data capteur 4 
    Serial1.print(_val4[0]);
    Serial1.print(_val4[1]);
    //Ajouter des lignes si plus de capteurs    
 }
