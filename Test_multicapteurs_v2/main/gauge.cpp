#include "gauge.h"

unsigned int acqBreath(int pinGauge){                   // Captures analog data from resistive gauge sensor
  unsigned int valGauge = analogRead(pinGauge);
  return valGauge;                                      // Return deformation data
}
