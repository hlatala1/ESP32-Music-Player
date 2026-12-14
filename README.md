# ESP32 Music Player

An object-oriented music player based on the ESP32 microcontroller, developed in C++ using the Arduino framework and PlatformIO.

## Project description

The goal is to develop a portable music player capable of playing audio files from a microSD card. The project combines embedded programming, digital audio processing and object-oriented software design.

## Current functionality (v0.1.0)

- MP3 playback from a FAT32-formatted microSD card.
- Digital audio transmission via I2S to a PCM5102A DAC.
- Three-band digital equalizer with bass, midrange and treble settings configurable in the source code.
- Serial Monitor playback controls (pause and resume).
- Hardware playback integrated into the object-oriented player architecture.
- Dynamic buffer management, resource cleanup and protection against copying and repeated initialization of an active SD audio source.
- Native unit tests and automated testing and ESP32 build configuration using GitHub Actions.

MP3 playback, pause, resume and end-of-track handling have been reported working on the ESP32 after the latest refactoring. The current version automatically opens a predefined MP3 file. Track selection, physical user controls, runtime volume adjustment and actual Bluetooth audio playback are not yet implemented.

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
| `MusicPlayer` | Coordinates player components and delegates playback and update operations |
| `IAudioSource` | Defines a common interface for audio sources |
| `SDAudioSource` | Encapsulates SD card initialization, MP3 decoding, playback state and resource management |
| `BluetoothAudioSource` | Prototype of an alternative audio source; actual Bluetooth audio is planned |
| `VolumeController` | Stores and validates the volume setting; not yet connected to the hardware audio gain |
| `TrackLibrary` | Stores track names and provides access to the track list; hardware track selection is planned |
| `EQAudioOutput` | Extends the I2S audio output with digital equalization |

The main application initializes the SD audio source and passes it to `MusicPlayer`. Playback commands and the recurring `update()` call are delegated through the `IAudioSource` interface. `MusicPlayer` does not own the audio source; the source must remain alive while the player uses it.

### Object-oriented programming concepts

| Concept | Application |
|---|---|
| Abstraction | `IAudioSource` defines a common playback interface independently of the audio source implementation. |
| Encapsulation | Player components manage their internal state through public methods. |
| Inheritance | `SDAudioSource` and `BluetoothAudioSource` implement the common audio source interface; `EQAudioOutput` extends the I2S output class. |
| Polymorphism | `MusicPlayer` delegates `play()`, `pause()` and `update()` through the audio source interface. |
| Composition | `MusicPlayer` contains a `VolumeController` and a `TrackLibrary`. |
| Error handling | Invalid operations are handled through return values and, where appropriate, exceptions. |
| Resource management | `SDAudioSource` manages the dynamically allocated audio buffer and releases resources during cleanup. Copy construction and copy assignment are explicitly disabled. |

### Resource management

`SDAudioSource` uses an 8192-byte compressed audio input buffer. Its destructor stops the active decoder, deletes the buffer and closes the file if necessary. The buffer is also released when playback finishes or decoder initialization fails. A guard clause prevents another initialization while a buffer is already allocated.

Hardware-specific operations are conditionally compiled using `#ifdef ARDUINO`, allowing the core class logic to be tested in the native environment.

### Audio processing

```text
microSD card -> Input buffer -> MP3 decoder -> EQAudioOutput -> I2S -> PCM5102A -> AUX
```

The equalizer processes decoded PCM samples before they are sent to the DAC. The three frequency bands can be adjusted in `include/EQAudioOutput.h`. The preamp parameter reduces the signal level to provide headroom for equalization. Excessive equalizer boost or gain can cause clipping.

The working hardware configuration uses a 4 MHz SPI clock, an 8192-byte input buffer and an audio output gain of 1.2. During pause, silence is supplied to the audio output without advancing MP3 decoding, allowing playback to resume from the paused position.

## Technologies

- C++
- ESP32
- Arduino framework
- PlatformIO
- ESP8266Audio library (2.4.3)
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

| Command | Action |
|---|---|
| `p` | Pause playback |
| `r` | Resume playback |

Playback starts automatically after successful initialization. Pause and resume have been tested on the ESP32. Seeking and FLAC playback were explored experimentally and are not part of the v0.1.0 feature scope.

## Testing and continuous integration

Run the native unit tests without connecting the ESP32:

```bash
pio test -e native
```

Previously recorded local result: **44/44 tests passed**. Native tests and hardware operation were subsequently reported successful after the resource-management changes; the exact final test count has not been recorded here.

The GitHub Actions workflow (`.github/workflows/ci.yml`) is configured to run native unit tests and compile the ESP32 firmware on pushes and pull requests. The CI status for the final v0.1.0 commit must be verified before publishing the release.

Native tests verify software logic; they do not replace physical tests of the SD card, audio output, sound quality or playback controls.

## Project milestones

| Version | Scope |
|---|---|
| v0.1.0 | Basic MP3 playback, equalizer, pause and resume, core player classes, resource management, tests and CI |
| v0.2.0 | Planned OLED display interface, rotary encoder navigation, track selection, playback controls and runtime volume adjustment |
| v1.0.0 | Complete tested release; planned Bluetooth audio support |

## Inspiration

Inspired by Huy Vector's ESP32 Music Player:
https://www.huyvector.org/smart-devices/esp32-music-player

## LLM usage

| File / fragment | Tool | Usage and verification |
|---|---|---|
| `README.md` | ChatGPT | Documentation structure and updates based on project progress; final documentation requires author review. |
| Player classes and unit tests | ChatGPT | Step-by-step assistance with class design, implementation, refactoring, polymorphism, resource management and debugging; native tests reported successful. |
| MP3 playback and `EQAudioOutput.h` | ChatGPT | Assistance with hardware playback, digital equalization, pause and resume implementation and troubleshooting; playback and controls reported working on hardware. |
| `.github/workflows/ci.yml` | ChatGPT | Assistance with CI configuration and troubleshooting; an earlier successful CI test run was reported, with final commit verification pending. |
