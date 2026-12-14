#include <Arduino.h>
#include "SDAudioSource.h"
#include "MusicPlayer.h"


SDAudioSource source;
MusicPlayer player;

void setup() {
    Serial.begin(115200);
    delay(1000);

    const char* path = "/music/test.mp3";

    if (source.begin(path)) {
        player.setAudioSource(source);
        player.play();
        Serial.println("Odtwarzanie MP3...");
    } else {
        Serial.println("Blad inicjalizacji!");
    }
}

void loop() {
    
    if (Serial.available()){
        char command = Serial.read();
        if (command == 'p' && player.pause()) {
            Serial.println("Zatrzymano");
        } 

        if (command == 'r'&&player.play()){
            Serial.println("Utwór odtworzono");       
        }
    }
    player.update();
}