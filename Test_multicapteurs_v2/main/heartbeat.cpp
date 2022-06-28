#include <SPI.h>
#include <SD.h>
#include <avr/io.h>
#include <avr/interrupt.h>



unsigned int ecg(int LOp, int LOm, int heartbeatPin){   // Acquires analog data from heartbeat sensor
                                                        // checks if the sensor is picking up a signal :
  unsigned int beatvalue;
  if((digitalRead(LOp) == 1)||(digitalRead(LOm) == 1)){ // If not, print '!'
    Serial.println('!');
  }
  else{                                                 // If yes, acquires analog data from heartbeat sensor
    beatvalue = analogRead(heartbeatPin);
    //Serial.println(beatvalue);
  }
  return beatvalue;                                     // Return the heartbeat data
}
