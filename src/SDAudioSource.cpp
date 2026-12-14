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
    if (buffer != nullptr){return false;}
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
if (!file.open(path)) {
    Serial.println("Blad otwarcia pliku!");
    return false;
}
    // Utworzenie bufora
    buffer = new AudioFileSourceBuffer(&file, 8192);

    // Inicjalizacja dekodera MP3
    if (!mp3.begin(buffer, &output)) {
        Serial.println("Blad dekodera MP3!");

        delete buffer;
        buffer = nullptr;
        file.close();

        return false;
    }

        initialized = true;

        #else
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

        
        bool running = mp3.loop();
        

        if (!running) {
            mp3.stop();

            delete buffer;
            buffer = nullptr;

            file.close();

            playing = false;
            initialized = false;

            Serial.println("Koniec utworu");
        }
    }
    else if (initialized && !playing && mp3.isRunning())
    {
        int16_t silence[2] = {0, 0};
        output.ConsumeSample(silence);
    }
    
#endif
}
SDAudioSource::~SDAudioSource() {
#ifdef ARDUINO
    if (mp3.isRunning()){
        mp3.stop();
    }

    delete(buffer);
    buffer = nullptr;

    if(file.isOpen()){
    file.close();
    }

#endif
}