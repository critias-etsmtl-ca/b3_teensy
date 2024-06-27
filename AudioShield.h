git #ifndef AudioShield_h
#define AudioShield_h


#include <Audio.h>
#include "Arduino.h"

#define SIZE_BUFFER_AUDIO 192
#define SIZE_HALF_BUFFER_AUDIO SIZE_BUFFER_AUDIO / 2


class AudioShield{
  public:
    AudioShield();
    bool acquire();
    void adjustMicLevel(float level); 
    void cleaningBuffer();
    int getAvailableQueue();
    byte audio_buffer[SIZE_BUFFER_AUDIO];  
};

#endif
