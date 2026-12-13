
#include <Arduino.h>
#include <SPI.h>
#include <SD.h>

#include "AudioFileSourceSD.h"
#include "AudioGeneratorMP3.h"
#include "EQAudioOutput.h"
#include "AudioFileSourceBuffer.h"

// ===== KARTA microSD =====
#define SD_CS   5
#define SD_SCK  18
#define SD_MISO 19
#define SD_MOSI 23

// ===== PCM5102A =====
#define I2S_BCK  26
#define I2S_LRCK 25
#define I2S_DIN  27

// ===== AUDIO =====
AudioFileSourceBuffer* buffer = nullptr;
AudioFileSourceSD* file = nullptr;
AudioGeneratorMP3 mp3;
EQAudioOutput output;

bool playing = false;
bool paused = false;

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("ESP32 Music Player v0.1.0");

    // Inicjalizacja SPI
    SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);

    // Inicjalizacja karty microSD
    if (!SD.begin(SD_CS, SPI, 4000000)) {
        Serial.println("Blad karty SD!");
        return;
    }

    Serial.println("Karta SD wykryta");

    // Sprawdzenie pliku MP3
    const char* path = "/music/test.mp3";

    if (!SD.exists(path)) {
        Serial.println("Nie znaleziono pliku MP3!");
        return;
    }

    Serial.println("Plik MP3 znaleziony");

    // Konfiguracja I2S
    if (!output.SetPinout(I2S_BCK, I2S_LRCK, I2S_DIN)) {
        Serial.println("Blad konfiguracji I2S!");
        return;
    }

    output.SetGain(1.2);

    // Otwarcie pliku
    file = new AudioFileSourceSD(path);

    if (!file->isOpen()) {
        Serial.println("Nie mozna otworzyc pliku!");
        return;
    }

    // Uruchomienie dekodera MP3
    buffer = new AudioFileSourceBuffer(file, 8192);
    if (!mp3.begin(buffer, &output)) {
        Serial.println("Blad dekodera MP3!");
        return;
    }

    playing = true;
    Serial.println("Odtwarzanie MP3...");
}

void loop() {

    if (Serial.available() > 0) {
        char command = Serial.read();

        // PAUZA
        if (command == 'p') {
            if (playing && !paused && mp3.isRunning()) {
                paused = true;
                output.flush();

                Serial.println("PAUZA");
            }
        }

        // WZNOWIENIE
        if (command == 'r') {
            if (playing && paused && mp3.isRunning()) {
                paused = false;

                Serial.println("WZNOWIENIE");
            }
        }
    }

    // ODTWARZANIE
    if (playing && !paused && mp3.isRunning()) {
        if (!mp3.loop()) {
            mp3.stop();
            file->close();

            playing = false;
            paused = false;

            Serial.println("Koniec utworu");
        }
    }
}
