#ifndef AudioShield_h
#define AudioShield_h

#include "Arduino.h"

class AudioShield{
  public:
    AudioShield();
    void startRecording();
    bool acquire();
    void continueRecording();
    void continueJustStreaming();
    void stopRecording();
    void setRecordFlag(bool flag);
    void adjustMicLevel(float level);
  private:
    File frec;
    bool record_flag;
   
};

#endif
