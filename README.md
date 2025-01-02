B3 Teensy Library
===========================

**Purpose**: This library allows you to program the Teensy to aquire many sensors for the B3 Platform!  It owes a big debt to the [Teensy Audio Library](http://www.pjrc.com/teensy/td_libs_Audio.html), all the team that worked on the [Open-source, wireless vest for measuring autonomic function in infants](https://osf.io/24gp5/)  and all of its contributors.

**Note**: These instructions were based on the *Arduino IDE 2.3.2* and *Teensyduino 1.59* installed on a Windows 10 PC. If you have different versions of either of these or have downloaded different versions, the program may or may not function as expected. 

Requirements
------------

**Arduino IDE (Windows/Linux)**:  To program the Teensy on the B3 Platform, you need to download and install the latest version of the [Arduino IDE](https://www.arduino.cc/en/Main/Software).  

**Teensyduino Add-On (Windows/Linux, MASTER branch)**:  After installing the Arduino IDE, you need to download and install the [Teensyduino Add-On](https://www.pjrc.com/teensy/td_download.html), which allows you to program Teensy devices using the Arduino IDE. It'll ask you whether you want to install a bunch of libraries.  You can say "yes" to them all, or you can say "yes" to these few: Audio, Bounce2, FreqCount, FreqMeasure, i2c_t3, SerialFlash, Snooze, and SPIFlash. 

**Teensy library modification**: In order to have proper sampling frequency for sensors, you need to modify the file "AudioStream.h". On my computer, I can find it here: `C:\Users\critias\AppData\Local\Arduino15\packages\teensy\hardware\avr\1.59.0\cores\teensy4`

You need to modify :

```cpp
line 54 ->  #define AUDIO_BLOCK_SAMPLES  128
line 58 ->  #define AUDIO_SAMPLE_RATE_EXACT 44100.0f 
```
by 

```cpp
line 54 ->  #define AUDIO_BLOCK_SAMPLES  48
line 58 ->  #define AUDIO_SAMPLE_RATE_EXACT 48000.0f 
```

**LIS3DH Library**: After installing the Arduino IDE, you need to install LIS3DH Library, simply use the Arduino Library Manager and search for "Adafruit LIS3DH" and install the library.


#### Configure PPG Sensor Settings**
Depending on whether you use the **PulseSensor PPG (analog output)** or **MAX30102**, ensure the corresponding settings are adjusted in your code:

##### **If using PulseSensor PPG (Analog Output):**
1. **Comment the initialization for MAX30102 in `main.c`**:
   ```cpp
   // while (!particleSensor.begin()) {
   //   Serial.println("MAX30102 was not found");
   //   delay(1000);
   // }
   // particleSensor.sensorConfiguration(//Arguments);
   ```
   
2. **Modify `PPG.cpp` for sensor configuration:**  
   - Comment this line:
     ```cpp
     int16_t Signal = particleSensor.readLatestSample();
     ```  
   - Uncomment this line:
     ```cpp
     int16_t Signal = analogRead(_PPGpin);
     ```

##### **If using MAX30102:**
1. **Uncomment the initialization for MAX30102 in `main.c`**:
   ```cpp
   while (!particleSensor.begin()) {
     Serial.println("MAX30102 was not found");
     delay(1000);
   }
   particleSensor.sensorConfiguration(//Arguments);
   ```

2. **Modify `PPG.cpp`:**  
   - Uncomment this line:
     ```cpp
     int16_t Signal = particleSensor.readLatestSample();
     ```  
   - Comment this line:
     ```cpp
     int16_t Signal = analogRead(_PPGpin);
     ```

---

These changes ensure compatibility and proper operation of your platform based on the sensor type and sampling frequency requirements.

---



Accessing B3_Teensy code
------------

**Know GitHub?**:  If you know GitHub, go ahead and fork this repo and clone it to your local computer.  

**Don't Know GitHub?**: If you don't know GitHub, no problem!  You can download this library as a ZIP file.  Click on the blue  button that says "Code".  You can then select "Download source code Zip".  Once the download is complete, I'd unzip the files and put them where you want on your computer. 


Connect the B3 Platform
------------------

Open or restart the Arduino IDE. Before you can compile programs, you will need to tell the Arduino IDE that you want to program for Teensy. Under the "Tools" menu, choose "Board" and then "Teensy 4.1".  Also, under the "Tools" menu, choose "USB Type" and select "Serial + MIDI + Audio". 

If you haven't already, plug in the B3 Platform to your computer using the micro USB cable.  Make sure you see the message that the device drivers are being installed.

Once your B3 is connected to the computer via the micro USB cable, you can select the device by choosing "Port" under the "Tools" menu and and select the one that is associated with the Teensy (on Windows, it'll say "Teensy" in its name).

You can then upload your code by using the Arduino IDE's upload button (the one with the Arrow facing to the right).

While the B3 is connected to your computer (via USB) and running the code, you can communicate with your Tympan to find out what it's doing.  Under the Arduino IDE's "Tools" menu, select "Port" and select the one that is associated with the Teensy (on Windows, it'll say "Teensy" in its name).  Once you've selected the Teensy's port, you can open the "Serial Monitor" from the "Tools" menu. 

You should see "Unable to access the SD card" if the SD card is not present. If the SD card is mounted you should see some data like : "92674625,2,0,3,-190,0.176520,-1.186605,-9.483030" corresponding to (currentTime,earHB,heartHB,breath,therm,accelx,accely,accelz)

 Have fun!


---






