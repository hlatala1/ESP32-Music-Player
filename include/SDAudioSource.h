#pragma once


#include "IAudioSource.h"
#ifdef ARDUINO
#include "AudioFileSourceSD.h"
#include "AudioGeneratorMP3.h"
#include "EQAudioOutput.h"
#include "AudioFileSourceBuffer.h"
#endif

class SDAudioSource : public IAudioSource {
private:
    bool playing = false;
    #ifdef ARDUINO
        AudioFileSourceSD file;
        AudioGeneratorMP3 mp3;
        EQAudioOutput output;

        AudioFileSourceBuffer* buffer = nullptr;
        bool initialized = false;
    #endif
public:
    bool play() override;
    bool pause() override;
    bool isPlaying() const;
    
    bool begin(const char* path);
    void update() override;
    ~SDAudioSource() override;

    SDAudioSource() = default;
    SDAudioSource(const SDAudioSource& other) = delete;
    SDAudioSource& operator=(const SDAudioSource& other) = delete;
};