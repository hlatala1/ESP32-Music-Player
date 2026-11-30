#pragma once

#include "IAudioSource.h"

class BluetoothAudioSource : public IAudioSource {
private:
    bool connected = false;
    bool playing = false;

public:
    void setConnected(bool value);

    bool isConnected() const;
    bool isPlaying() const;

    bool play() override;
    bool pause() override;
};