#include <SPI.h>


void setup() {
  Serial.begin(115200);
  SPI.beginTransaction(SPISettings(14000000, MSBFIRST, SPI_MODE0));
}

void loop() {
  
}
