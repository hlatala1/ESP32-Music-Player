#include "SDAudioSource.h"
#ifdef ARDUINO
#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#endif

bool SDAudioSource::isPlaying() const {
    return playing;
}

bool SDAudioSource::begin(const char* path) {
#ifdef ARDUINO

    // Inicjalizacja karty SD
    SPI.begin(18, 19, 23, 5);

    if (!SD.begin(5, SPI, 4000000)) {
        Serial.println("Blad karty SD!");
        return false;
    }

    // Sprawdzenie pliku
    if (!SD.exists(path)) {
        Serial.println("Nie znaleziono pliku MP3!");
        return false;
    }

    // Konfiguracja PCM5102A
    if (!output.SetPinout(26, 25, 27)) {
        Serial.println("Blad konfiguracji I2S!");
        return false;
    }

    output.SetGain(1.2);

    // Otwarcie pliku
    if (!file.open(path)) {
        Serial.println("Blad otwarcia pliku!");
        return false;
    }

    // Inicjalizacja dekodera
    if (!mp3.begin(&file, &output)) {
        Serial.println("Blad dekodera MP3!");
        file.close();
        return false;
    }

    initialized = true;

#else
    // Symulacja na potrzeby testow native
    (void)path;
#endif

    playing = false;
    return true;
}
bool SDAudioSource::play() {

#ifdef ARDUINO
    if (!initialized || !mp3.isRunning()) {
        return false;
    }
#endif

    playing = true;
    return true;
}

bool SDAudioSource::pause() {

    if (playing) {
        playing = false;

#ifdef ARDUINO
        output.flush(); //nie zapętlanie podczas pauzy
#endif
    }

    return true;
}

void SDAudioSource::update() {
#ifdef ARDUINO

    if (playing && mp3.isRunning()) {

        output.beginBatch();
        bool running = mp3.loop();
        output.endBatch();

        if (!running) {
            mp3.stop();
            file.close();

            playing = false;
            initialized = false;

            Serial.println("Koniec utworu");
        }
    }

#endif
}