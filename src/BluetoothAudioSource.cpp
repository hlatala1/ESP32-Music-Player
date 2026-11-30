#include "BluetoothAudioSource.h"

void BluetoothAudioSource::setConnected(bool value) {
    connected = value;

    if (!connected) {
        playing = false;
    }
}

bool BluetoothAudioSource::isConnected() const {
    return connected;
}

bool BluetoothAudioSource::isPlaying() const {
    return playing;
}

bool BluetoothAudioSource::play() {
    if (!connected) {
        return false;
    }

    playing = true;
    return true;
}

bool BluetoothAudioSource::pause() {
    if (!connected) {
        return false;
    }

    playing = false;
    return true;
}