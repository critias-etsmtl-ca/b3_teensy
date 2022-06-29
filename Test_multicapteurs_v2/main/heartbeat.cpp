#include "Arduino.h"
#include "heartbeat.h"

unsigned int acHB(int LOp, int LOm, int heartbeatPin){  // Acquires analog data from heartbeat sensor
  pinMode(LOp, INPUT);                                  // Setup for leads off detection LO +
  pinMode(LOm, INPUT);                                  // Setup for leads off detection LO -
  pinMode(SDN, OUTPUT);                                 // Setup for /SDN pin
  digitalWrite(SDN, HIGH);
  
  unsigned int beatvalue;
                                                        // checks if the sensor is picking up a signal :
  if((digitalRead(LOp) == 1)||(digitalRead(LOm) == 1)){ // If not, print '!'
    Serial.println('!');
  }
  else{                                                 // If yes, acquires analog data from heartbeat sensor
    beatvalue = analogRead(heartbeatPin);
    //Serial.println(beatvalue);
  }
  return beatvalue;                                     // Return the heartbeat data
}
