#include "SDAudioSource.h"


bool SDAudioSource::play() {
    if (!playing){
        playing = true;
    }
    return true;

}

bool SDAudioSource::pause() {
    if (playing){
        playing = false;
    }  
    return true;
}
bool SDAudioSource::isPlaying() const {
    return playing;
}

