# DJ Application with JUCE framework

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![JUCE](https://img.shields.io/badge/JUCE-audio%20framework-F5A623)
![Audio](https://img.shields.io/badge/Audio-DJ%20application-1DB954)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20macOS%20%7C%20Linux-555555)

**Topics:** `C++` `JUCE` `audio` `DJ` `desktop` `OOP`

This is a two-deck DJ application written in C++ with the [JUCE](https://juce.com/) framework. Each deck plays its own track. Both decks are mixed to the same stereo output, with per-deck volume, speed, equalisation, a jog wheel, performance pads, and a shared music library.

## Requirements

### Software

| Requirement | Detail |
| --- | --- |
| Language | C++17 |
| Framework | [JUCE](https://juce.com/) (Projucer), with the modules listed below |
| Windows | Visual Studio 2022 (a Visual Studio 2019 exporter is also in the project) |
| macOS | Xcode |
| Linux | GCC or Clang, `make`, and the JUCE Linux dependencies (ALSA, JACK or PulseAudio, plus a GUI toolkit such as GTK/X11) |
| Audio | A working output device |

JUCE modules used by the project:

`juce_audio_basics`, `juce_audio_devices`, `juce_audio_formats`, `juce_audio_processors`, `juce_audio_utils`, `juce_core`, `juce_cryptography`, `juce_data_structures`, `juce_dsp`, `juce_events`, `juce_graphics`, `juce_gui_basics`, `juce_gui_extra`, `juce_opengl`

MP3 decoding is enabled with `JUCE_USE_MP3AUDIOFORMAT`.

### Audio files

The decks and the library accept:

- MP3 (`.mp3`)
- WAV (`.wav`)
- AIFF (`.aif`, `.aiff`)

### What you need in order to use it

- Two decks can play at the same time, so an output device that can play stereo audio is enough. No microphone or audio input is required.
- Tracks added to the library stay in memory for the current session. Closing the app clears the library list. The audio files themselves are not copied or deleted.

## Build

1. Install [JUCE](https://juce.com/) and a compiler for your platform.
2. Open `OtoDecks.jucer` in Projucer.
3. In Projucer, set **Project Settings → Modules** so each module path points at your local JUCE `modules` folder. The exporter paths stored in the `.jucer` file are machine-specific and will not match another computer.
4. Save the project and open it in your IDE (**Save and Open in IDE**), or export the target you need:
   - `Builds/VisualStudio2022`
   - `Builds/VisualStudio2019`
   - `Builds/MacOSX`
   - `Builds/LinuxMakefile`
5. Build and run the **OtoDecks** target.

On Linux, from the exported makefile folder:

```bash
make CONFIG=Release
./build/OtoDecks
```

The window can be resized. The layout keeps both decks side by side, with the library along the bottom.

## How to use it

### Decks

Each half of the window is one deck.

- **LOAD** opens a file chooser. You can also drag a single audio file onto a deck.
- **PLAY / PAUSE** starts and stops that deck. Loading a track starts playback.
- **Volume** is a vertical fader from silence (`0`) to full level (`1`). It starts at silence, so raise it before you expect to hear the track.
- **Speed** is a vertical fader from stopped (`0`) through normal speed (`1`) up to double speed (`2`).
- **BASS**, **MID**, and **TREBLE** are rotary knobs. Each goes from `-6.0` to `+6.0`. The number drawn on the knob is the current value.
- The **jog wheel** shows the waveform in the centre. Drag around the wheel to move through the track. Tick marks on the rim rotate as you drag.

### Performance pads

Each deck has eight pads and a **MODE** button. The label shows the active mode.

**Hot cue**

- **Shift + click** a pad to store the current position.
- **Click** a stored pad to jump back to that position.
- **Alt + click** a pad to clear that cue.
- A stored cue is drawn brighter red.

**Loop**

Press **MODE** to switch to loop. Pads are fixed lengths at 120 BPM:

| Pad | Length |
| --- | --- |
| 1 | 1/4 beat |
| 2 | 1/2 beat |
| 3 | 1 beat |
| 4 | 2 beats |
| 5 | 4 beats |
| 6 | 8 beats |
| 7 | 16 beats |
| 8 | 32 beats |

Click a pad to loop that length from the current position. Click the same pad again to stop the loop. Switching back to hot cue also turns the loop off.

### Music library

The table at the bottom is shared by both decks.

- **+** adds one or more audio files. Columns show the file name (without extension) and the duration as `hh:mm:ss`.
- The search box filters titles by the text you type.
- **Load** in **Left Player** sends the row to the left deck. **Load** in **Right Player** sends it to the right deck.
- **Delete** removes the row from the library. It does not delete the file on disk.

## Project layout

```
OtoDecks.jucer          Projucer project
Source/
  Main.cpp              Application entry and desktop window
  MainComponent.*       Two decks, mixer, and library
  DeckGUI.*             One deck: transport, EQ, jog wheel, pads
  DJAudioPlayer.*       Playback, resampling, EQ, cues, and looping
  WaveformDisplay.*     Waveform thumbnail and playhead
  JogWheelDJ.*          Drawn jog wheel and seek control
  PerformancePadsArea.* Hot-cue and loop pads
  musicLibrary.*        Track table, search, and load-to-deck
```

`DJAudioPlayer` is the audio source for a deck. `DeckGUI` listens to its buttons and sliders and draws the custom knobs and circular transport buttons. `MainComponent` mixes the two players with `MixerAudioSource`.

## Licence
This project is coursework. The JUCE framework is covered by its own [licence](https://juce.com/juce-8-licence/).
