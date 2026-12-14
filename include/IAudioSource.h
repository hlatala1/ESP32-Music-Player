
#pragma once

class IAudioSource {
public:
    virtual bool play() = 0;
    virtual bool pause() = 0;

    virtual ~IAudioSource() = default;
    virtual void update() {}
    
};
