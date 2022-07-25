#ifndef AudioShield_h
#define AudioShield_h

#include "Arduino.h"

class AudioShield{
  public:
    AudioShield();
    void startRecording();
    void continueRecording();
    void stopRecording();
    void startPlaying();
    void continuePlaying();
    void stopPlaying();
    void adjustMicLevel(float level);
    int getMode();
    void setMode(int mode);
  private:
    int _mode;
    File frec;
   
};

#endif
