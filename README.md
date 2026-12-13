# ESP32 Music Player

An object-oriented music player based on the ESP32 microcontroller, developed in C++ using the Arduino framework and PlatformIO.

## Project description

The goal is to develop a portable music player capable of playing audio files from a microSD card. The project combines embedded programming, digital audio processing and object-oriented software design.

## Current functionality (v0.1.0 scope)

- MP3 playback from a FAT32-formatted microSD card.
- Digital audio transmission via I2S to a PCM5102A DAC.
- Three-band digital equalizer with adjustable bass, midrange and treble.
- Serial Monitor playback controls (pause and resume; hardware regression testing pending).
- Object-oriented player components and native unit tests.
- Automated testing and ESP32 build configuration using GitHub Actions.

The hardware playback prototype has been demonstrated. Full integration of playback into the object-oriented player and final hardware validation are still in progress.

## Hardware

| Component | Purpose |
|---|---|
| ESP32-WROOM-32 development board | Main microcontroller |
| microSD card module (SPI) | Audio file storage |
| PCM5102A DAC | Digital-to-analog audio conversion |
| External amplifier or stereo system with AUX input | Audio output |

### Wiring

#### microSD module (SPI)

| Module pin | ESP32 pin |
|---|---|
| CS | GPIO 5 |
| SCK | GPIO 18 |
| MISO | GPIO 19 |
| MOSI | GPIO 23 |
| GND | GND |
| VCC | 5 V (for the 5 V-compatible module used in this project) |

#### PCM5102A module (I2S)

| Module pin | ESP32 connection |
|---|---|
| BCK | GPIO 26 |
| LRCK / LCK | GPIO 25 |
| DIN | GPIO 27 |
| SCK | GND (PLL mode) |
| XSMT | 3.3 V through a 4.7 kΩ pull-up resistor |
| VIN | 5 V (for the breakout board used in this project) |
| GND | GND |

All modules must share a common ground. The supply-voltage connections above apply to the particular breakout boards used in this project; verify the specifications of any replacement module. Connect the DAC line output to an AUX or line-level input rather than directly to passive speakers.

## Software architecture

| Class / interface | Responsibility |
|---|---|
| `MusicPlayer` | Coordinates player components and delegates playback operations |
| `IAudioSource` | Defines a common interface for audio sources |
| `SDAudioSource` | Encapsulates playback logic for the SD card source |
| `BluetoothAudioSource` | Prototype of an alternative audio source; actual Bluetooth audio is planned |
| `VolumeController` | Stores and validates the volume setting |
| `TrackLibrary` | Stores track names and provides access to the track list |
| `EQAudioOutput` | Extends the I2S audio output with digital equalization |

The design demonstrates abstraction, encapsulation, inheritance, polymorphism, composition and error handling. The class-level logic is tested independently of the hardware. Hardware integration of all player components, including volume control, is not yet complete.

### Audio processing

```text
microSD card -> MP3 decoder -> EQAudioOutput -> I2S -> PCM5102A -> AUX
```

The equalizer processes decoded PCM samples before they are sent to the DAC. The three frequency bands can be adjusted in `include/EQAudioOutput.h`. The preamp parameter reduces the signal level to provide headroom for equalization. Excessive equalizer boost or gain can cause clipping.

## Technologies

- C++
- ESP32
- Arduino framework
- PlatformIO
- ESP8266Audio library
- Unity test framework
- Git and GitHub Actions

## Build and run

1. Install Visual Studio Code and the PlatformIO IDE extension.
2. Clone the repository and open its root directory in Visual Studio Code.
3. Connect the hardware according to the wiring tables.
4. Prepare a FAT32-formatted microSD card and place an MP3 file at `/music/test.mp3`.
5. Connect the ESP32 via USB and open a PlatformIO terminal in the project directory.

Build the firmware:

```bash
pio run -e esp32dev
```

Upload the firmware:

```bash
pio run -e esp32dev -t upload
```

Open the Serial Monitor:

```bash
pio device monitor -b 115200
```

Close the Serial Monitor before uploading new firmware if it is occupying the USB serial port.

### Playback controls

| Command | Intended action |
|---|---|
| `p` | Pause playback |
| `r` | Resume playback |

Pause and resume were demonstrated in the initial prototype but require revalidation after the recent code changes. Seeking and FLAC playback were explored experimentally and are not part of the stable v0.1.0 feature scope.

## Testing and continuous integration

Run the native unit tests without connecting the ESP32:

```bash
pio test -e native
```

Latest reported local result: **44/44 tests passed**.

The GitHub Actions workflow (`.github/workflows/ci.yml`) is configured to run native unit tests and compile the ESP32 firmware on pushes and pull requests.

Native tests verify software logic; they do not replace physical tests of the SD card, audio output, sound quality or playback controls.

## Project milestones

| Version | Scope |
|---|---|
| v0.1.0 | Basic MP3 playback, equalizer, core player classes, tests and CI |
| v0.2.0 | OLED display interface, rotary encoder navigation, track selection and playback controls |
| v1.0.0 | Complete tested release; planned Bluetooth audio support |

## Inspiration

Inspired by Huy Vector's ESP32 Music Player:
https://www.huyvector.org/smart-devices/esp32-music-player

## LLM usage

| File / fragment | Tool | Usage and verification |
|---|---|---|
| `README.md` | ChatGPT | Initial documentation structure suggested by LLM and reviewed and adapted manually; subsequent documentation update based on project progress, pending final author review. |
| Player classes and unit tests | ChatGPT | Step-by-step assistance with class design, implementation, refactoring and debugging; latest local native test result: 44/44 passed. |
| MP3 playback and `EQAudioOutput.h` | ChatGPT | Assistance with hardware playback, digital equalization and troubleshooting; playback and EQ demonstrated on hardware, regression testing pending. |
| `.github/workflows/ci.yml` | ChatGPT | Assistance with CI configuration and troubleshooting; successful CI test run reported. |
