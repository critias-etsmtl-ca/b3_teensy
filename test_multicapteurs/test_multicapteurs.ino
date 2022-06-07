#include <SPI.h>
#include <SD.h>

// Global for SD card :
  File myFile;                                       // Create File object with the File class
  const int chipSelect = BUILTIN_SDCARD;             // Select the right chip number for SPI communication

// Global for loop code :
  String data;                                       // String to write on SD card
  int count = 0;                                     // Loop counter
  float timer = 0;                                   // Passed time counter
  int savingTime = 10;                               // Time waiting before write datas on SD card (s)
  int samplingPeriod = 10;                           // Time waiting for new data capture (ms)

// Global for resistive gauge :
  int pinGauge = A17;

// Global for heartbeat sensor :
  unsigned int beatvalue = 0;
  int LOp = 25;
  int LOm = 24;
  int SDN = 30;
  int outputHB = A16;
  
void setup() {
  Serial.begin(9600);

  // Initialize heartbeat sensor's pins :
  pinMode(LOp, INPUT);                                  // Setup for leads off detection LO +
  pinMode(LOm, INPUT);                                  // Setup for leads off detection LO -
  pinMode(SDN, OUTPUT);                                 // Setup for /SDN pin
  digitalWrite(SDN, HIGH);
}

unsigned int acquireGauge(){                            // Captures analog data from resistive gauge sensor
  unsigned int valGauge=analogRead(pinGauge);
  //valGauge=valGauge*100/1024;                           // Convert gauge data to percentage of deformation
  Serial.println(valGauge);
  return valGauge;                                      // Return deformation data
}

unsigned int acquireHeartBeat(){                        // Acquires analog data from heartbeat sensor
  // checks if the sensor is picking up a signal
  if((digitalRead(LOp) == 1)||(digitalRead(LOm) == 1)){ // If not, print '!'
    Serial.println('!');
  }
  else{                                                 // If yes, acquires analog data from heartbeat sensor
    beatvalue = analogRead(outputHB);
    //Serial.println(beatvalue);
  }

  return beatvalue;                                     // Return the heartbeat data
}

void writeDataSD(String datatowrite){
  Serial.print("Initializing SD card...");

  if (!SD.begin(chipSelect)) {                          // Check if SPI communication has start with the right chip
    Serial.println("initialization failed!");
    return;
  }
  
  Serial.println("initialization done.");
  myFile = SD.open("essai.csv", FILE_WRITE);            // Open the file.
                                                      
  if (myFile) {                                         // If the file opened okay, write to it
    Serial.print("Writing to essai.csv...");
    myFile.println(datatowrite);
    myFile.close();                                     // Close the file
    Serial.println("done.");
  } 
  else {                                                // If the file didn't open, print an error
    Serial.println("error opening test.csv");
  }
}

void loop() {
  String deformation = String(acquireGauge());          // Acquire deformation data and convert it to String
  String beatvalue = String(acquireHeartBeat());        // Acquire heartbeat data and convert it to String

                                                        // Construction of String to write on SD card :
  data = String(data + timer);
  data = String(data + ";");
  data = String(data + deformation);
  data = String(data + ";");
  data = String(data + beatvalue);
  data = String(data + "\n");

  timer = timer + 0.01;                                 // Incrementing the timer
  count ++;                                             // Incrementing the loop counter
  
  if(count == (savingTime * 1000 / samplingPeriod))     // When  saving time is up :
  {
    writeDataSD(data);                                  // Write datas on SD card
    count = 0;                                          // Reset the counter
    data = "";                                          // Reset the data String
  }

  delay(samplingPeriod);                                // Waiting sampling period before start new acquisition 
}
