#include <SPI.h>
#include <SD.h>

// Global for SD card :
  File myFile;                                          // Create File object with the File class
  const int chipSelect = BUILTIN_SDCARD;                // Select the right chip number for SPI communication

// Global for loop code :
  String data;                                          // String to write on SD card
  int count = 0;                                        // Loop counter
  float timer = 0;                                      // Passed time counter
  int savingTime = 1;                                   // Time waiting before write datas on SD card (s)
  int samplingPeriod = 1000;                            // Time waiting for new data capture (ms)
  unsigned long previousTime = 0;
  unsigned long lastSave = 0;
  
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
  //Serial.println(valGauge);
  return valGauge;                                      // Return deformation data
}

unsigned int acquireHeartBeat(){                        // Acquires analog data from heartbeat sensor
  // checks if the sensor is picking up a signal :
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
  //Serial.print("Initializing SD card...");

  unsigned long writeSD;
  unsigned long closeSD;
  unsigned long Time3;
  unsigned long Time4;
  unsigned long startSD = micros();
  
  if (!SD.begin(chipSelect)) {                          // Check if SPI communication has start with the right chip
    //Serial.println("initialization failed!");
    return;
  }

  unsigned long CSSD = micros();
  unsigned long Time1 = CSSD - startSD;
  
  //Serial.println("initialization done.");
  myFile = SD.open("essai.txt", FILE_WRITE);            // Open the file.

  unsigned long openSD = micros();
  unsigned long Time2 = openSD - CSSD;
  
  if (myFile) {                                         // If the file opened okay, write to it
    //Serial.print("Writing to essai.txt...");
    myFile.println(datatowrite);

    writeSD = micros();
    Time3 = writeSD - openSD;
    
    myFile.close();                                     // Close the file

    closeSD = micros();
    Time4 = closeSD - writeSD;
    
    //Serial.println("done.");
  } 
  else {                                                // If the file didn't open, print an error
    Serial.println("error opening test.txt");
  }

  Serial.print(Time1);
  Serial.print(";");
  Serial.print(Time2);
  Serial.print(";");
  Serial.print(Time3);
  Serial.print(";");
  Serial.println(Time4);
}

void loop() {
  unsigned long currentTime = millis();
  /*unsigned long initialTime = micros();
  unsigned long constTime;*/
  
  if ((currentTime - previousTime) >= samplingPeriod){
    unsigned int deformation = acquireGauge();          // Acquire deformation data and convert it to String
    //unsigned long deformTime = micros();
    String beatvalue = String(acquireHeartBeat());      // Acquire heartbeat data and convert it to String
    //unsigned long beatTime = micros();
    previousTime = currentTime ;
        
    // Construction of String to write on SD card :
    data = String(data + currentTime);
    data += ",";
    data = String(data + deformation);
    data += ",";
    data += beatvalue ;
    data += "\n";

    /*constTime = micros();
    unsigned long T1 = deformTime - initialTime;
    unsigned long T2 = beatTime - deformTime;
    unsigned long T3 = constTime - beatTime;
    unsigned long totalTimeAc = constTime - initialTime;
    Serial.print(T1);
    Serial.print(";");
    Serial.print(T2);
    Serial.print(";");
    Serial.print(T3);
    Serial.print(";");
    Serial.print(totalTimeAc);
    Serial.println(";");*/
  }

  if((currentTime - lastSave) >= (savingTime * 1000)){
    writeDataSD(data);                                  // Write datas on SD card
    count = 0;                                          // Reset the counter
    data = "";                                          // Reset the data String
    lastSave = currentTime ;
    /*unsigned long sdTime = millis();
    unsigned long T4 = sdTime - constTime;
    unsigned long totalTimeSd = sdTime - initialTime;
    Serial.print(T4);
    Serial.print(";");
    Serial.print(totalTimeSd);
    Serial.println("*");*/
  }
}
