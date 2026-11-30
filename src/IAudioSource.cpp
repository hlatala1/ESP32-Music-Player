
#pragma once

#include "IAudioSource.h"

class SDAudioSource : public IAudioSource {
public:
    bool play() override;
    bool pause() override;
};
