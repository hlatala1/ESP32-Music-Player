#pragma once

#include "IAudioSource.h"
#ifdef ARDUINO
#include "AudioFileSourceSD.h"
#include "AudioGeneratorMP3.h"
#include "EQAudioOutput.h"
#endif

class SDAudioSource : public IAudioSource {
private:
    bool playing = false;
    #ifdef ARDUINO
        AudioFileSourceSD file;
        AudioGeneratorMP3 mp3;
        EQAudioOutput output;

        bool initialized = false;
    #endif
public:
    bool play() override;
    bool pause() override;
    bool isPlaying() const;
    
    bool begin(const char* path);
    void update();
};