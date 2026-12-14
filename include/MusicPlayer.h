
#pragma once

#include "VolumeController.h"
#include "TrackLibrary.h"
#include "IAudioSource.h"

class MusicPlayer {
private:
    VolumeController volumeController;
    TrackLibrary trackLibrary;
    IAudioSource* audioSource = nullptr;

public:
    void setAudioSource(IAudioSource& source);
    bool play();
    bool pause();
    
    void addTrack(const std::string& name);
    size_t getTrackCount() const;
    std::string getTrack(size_t index) const;
    
    void update();
    void setVolume(int value);
    int getVolume() const;
};

