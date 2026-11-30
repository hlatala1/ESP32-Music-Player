#pragma once

#include "IAudioSource.h"

class SDAudioSource : public IAudioSource {
private:
    bool playing = false;

public:
    bool play() override;
    bool pause() override;
    bool isPlaying() const;
};