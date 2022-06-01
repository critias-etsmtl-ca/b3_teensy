#include <SPI.h>
#include <SD.h>

// Global for SD card :
  File myFile;
  const int chipSelect = BUILTIN_SDCARD;
  
void setup() {
  Serial.begin(9600);

  // Initialize heartbeat sensor's pins :
  pinMode(25, INPUT); // Setup for leads off detection LO +
  pinMode(24, INPUT); // Setup for leads off detection LO -
  pinMode(30, OUTPUT);
  digitalWrite(30, HIGH);
}

int acquireHeartBeat(){
  int beatvalue = 0 ;
  
  if((digitalRead(25) == 1)||(digitalRead(24) == 1)){
    Serial.println('!');
  }
  else{
    // send the value of analog input 16:
      beatvalue = analogRead(A16);
      Serial.println(beatvalue);
  }
  
  //Wait for a bit to keep serial data from saturating
  delay(1);
  
  return beatvalue ;
}

void writeDataSD(String datatowrite){
  
  Serial.print("Initializing SD card...");

  if (!SD.begin(chipSelect)) {
    Serial.println("initialization failed!");
    return;
  }
  Serial.println("initialization done.");
  
  // open the file. 
  myFile = SD.open("essai.txt", FILE_WRITE);
  
  // if the file opened okay, write to it:
  if (myFile) {
    Serial.print("Writing to essai.txt...");
    myFile.println(datatowrite);
  // close the file:
    myFile.close();
    Serial.println("done.");
  } else {
    // if the file didn't open, print an error:
    Serial.println("error opening test.txt");
  }
}

void loop() {
  int beatvalue = acquireHeartBeat();
  String data = String('beatvalue' + ";");
  writeDataSD(data) ;
  
}
