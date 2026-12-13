
#pragma once

#include <math.h>
#include "AudioOutputI2S.h"

class EQAudioOutput : public AudioOutputI2S {
private:
    // ===== USTAWIENIA KOREKTORA =====
    int samplesRemaining = -1;
    // Podzial pasma [Hz]
    static constexpr float BASS_FREQ = 400.0f;
    static constexpr float MID_FREQ = 2000.0f;

    // Wzmocnienia pasm
    // 0.0 = bez podbicia
    // 0.5 = umiarkowane podbicie
    // 1.0 = mocne podbicie

    static constexpr float BASS_BOOST   = 0.0f;
    static constexpr float MID_BOOST    = 0.5f;
    static constexpr float TREBLE_BOOST = 0.5f;

    // Zapas przed przesterowaniem
    static constexpr float PREAMP = 0.35f;

    // Stan filtrow osobno dla L i R
    float bass[2] = {0, 0};
    float midLowpass[2] = {0, 0};

    float alphaBass = 0;
    float alphaMid = 0;

    void configureFilters(int sampleRate) {
        const float pi = 3.14159265f;

        alphaBass = 1.0f - expf(
            -2.0f * pi * BASS_FREQ / sampleRate
        );

        alphaMid = 1.0f - expf(
            -2.0f * pi * MID_FREQ / sampleRate
        );
    }

public:
    void beginBatch() {
        samplesRemaining = 256;
    }

    void endBatch() {
         samplesRemaining = -1;
    }
    EQAudioOutput() {
        configureFilters(44100);
    }

    bool SetRate(int hz) override {
        if (hz <= 0) return false;

        if (!AudioOutputI2S::SetRate(hz)) {
            return false;
        }

        configureFilters(hz);
        return true;
    }

    bool ConsumeSample(int16_t sample[2]) override {
        int16_t processed[2];

        float nextBass[2];
        float nextMid[2];

        if (samplesRemaining == 0) {
            return false;
        }
        for (int c = 0; c < 2; c++) {
            float x = sample[channels == 1 ? 0 : c];

            // Filtry dolnoprzepustowe
            nextBass[c] = bass[c] +
                alphaBass * (x - bass[c]);

            nextMid[c] = midLowpass[c] +
                alphaMid * (x - midLowpass[c]);

            // Rozdzielenie na trzy pasma
            float low  = nextBass[c];
            float mid  = nextMid[c] - nextBass[c];
            float high = x - nextMid[c];

            // Trzypasmowy EQ
            float y =
                low  * (1.0f + BASS_BOOST) +
                mid  * (1.0f + MID_BOOST) +
                high * (1.0f + TREBLE_BOOST);

            y *= PREAMP;

            // Ochrona przed clippingiem
            if (y > 32767.0f) y = 32767.0f;
            if (y < -32768.0f) y = -32768.0f;

            processed[c] = (int16_t)y;
        }

        // Aktualizacja stanow tylko gdy probki przyjeto
        if (!AudioOutputI2S::ConsumeSample(processed)) {
            return false;
        }

        for (int c = 0; c < 2; c++) {
            bass[c] = nextBass[c];
            midLowpass[c] = nextMid[c];
        }
        if (samplesRemaining > 0) {
            samplesRemaining--;
        }

        return true;
    }
};
