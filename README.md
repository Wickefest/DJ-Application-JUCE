<h1 align="center">DJ Application with JUCE framework</h1>

<p align="center">
  A two-deck DJ application in C++.<br>
  Each deck plays its own track. Both decks mix to one stereo output.
</p>

<p align="center">
  <img alt="C++" src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus&logoColor=white">
  <img alt="JUCE" src="https://img.shields.io/badge/JUCE-audio%20framework-D98324?style=flat-square&logo=juce&logoColor=white">
  <img alt="Audio" src="https://img.shields.io/badge/Audio-DJ%20application-697565?style=flat-square">
  <img alt="Desktop" src="https://img.shields.io/badge/Desktop-app-1D1616?style=flat-square">
  <img alt="OOP" src="https://img.shields.io/badge/OOP-object%20oriented-EFDCAB?style=flat-square&labelColor=1D1616">
</p>

<p align="center">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-0078D6?style=flat-square&logo=windows&logoColor=white">
  <img alt="macOS" src="https://img.shields.io/badge/macOS-000000?style=flat-square&logo=apple&logoColor=white">
  <img alt="Linux" src="https://img.shields.io/badge/Linux-FCC624?style=flat-square&logo=linux&logoColor=black">
  <img alt="MP3" src="https://img.shields.io/badge/MP3-supported-3C3D37?style=flat-square">
  <img alt="WAV" src="https://img.shields.io/badge/WAV-supported-3C3D37?style=flat-square">
  <img alt="AIFF" src="https://img.shields.io/badge/AIFF-supported-3C3D37?style=flat-square">
</p>

<p align="center">
  <a href="#overview">Overview</a> &nbsp;·&nbsp;
  <a href="#requirements">Requirements</a> &nbsp;·&nbsp;
  <a href="#build">Build</a> &nbsp;·&nbsp;
  <a href="#controls">Controls</a> &nbsp;·&nbsp;
  <a href="#project-layout">Layout</a>
</p>

## Overview

Each half of the window is a deck. The shared library sits along the bottom and can load a track onto either side. A deck has transport, volume, speed, a three-band equaliser, a drawn jog wheel, and eight performance pads.

```mermaid
flowchart LR
  Library[Music library] --> Left[Left deck]
  Library --> Right[Right deck]
  Left --> Mixer[Mixer]
  Right --> Mixer
  Mixer --> Out[Stereo output]
```

<table>
  <tr>
    <td width="25%" valign="top">
      <strong>Jog wheel</strong><br>
      Waveform in the centre. Drag the rim to move through the track.
    </td>
    <td width="25%" valign="top">
      <strong>Equaliser</strong><br>
      Bass, mid, and treble knobs, each from −6.0 to +6.0.
    </td>
    <td width="25%" valign="top">
      <strong>Performance pads</strong><br>
      Eight pads per deck for hot cues and loops.
    </td>
    <td width="25%" valign="top">
      <strong>Library</strong><br>
      Add, search, and send a track to the left or right deck.
    </td>
  </tr>
</table>

## Requirements

| | |
| --- | --- |
| Language | C++17 |
| Framework | [JUCE](https://juce.com/) through Projucer |
| Windows | Visual Studio 2022. A Visual Studio 2019 exporter is included. |
| macOS | Xcode |
| Linux | GCC or Clang, `make`, and the usual JUCE audio and GUI libraries (ALSA, JACK or PulseAudio, and X11 or GTK) |
| Audio | A stereo output device. Input is not used. |

Formats the decks and the library accept: **MP3**, **WAV**, and **AIFF** (`.mp3`, `.wav`, `.aif`, `.aiff`). MP3 decoding is turned on with `JUCE_USE_MP3AUDIOFORMAT`.

Tracks added to the library stay in memory for the current session. Closing the app clears the list. The files on disk are left as they are.

<details>
<summary>JUCE modules</summary>

<br>

`juce_audio_basics` · `juce_audio_devices` · `juce_audio_formats` · `juce_audio_processors` · `juce_audio_utils` · `juce_core` · `juce_cryptography` · `juce_data_structures` · `juce_dsp` · `juce_events` · `juce_graphics` · `juce_gui_basics` · `juce_gui_extra` · `juce_opengl`

</details>

## Build

1. Install [JUCE](https://juce.com/) and a compiler for your platform.
2. Open `OtoDecks.jucer` in Projucer.
3. Point every module at your local JUCE `modules` folder. The paths saved in the project file belong to one machine and will not match another computer.
4. Use **Save and Open in IDE**, or export one of these targets:
   - `Builds/VisualStudio2022`
   - `Builds/VisualStudio2019`
   - `Builds/MacOSX`
   - `Builds/LinuxMakefile`
5. Build and run **OtoDecks**.

On Linux, from the exported makefile folder:

```bash
make CONFIG=Release
./build/OtoDecks
```

The window can be resized. The two decks stay side by side, and the library stays along the bottom.

## Controls

> Volume starts at silence. Raise the fader after a track loads.

### Deck

| Control | What it does |
| --- | --- |
| **LOAD** | Opens a file chooser. A single audio file can also be dropped onto the deck. |
| **PLAY / PAUSE** | Starts and stops that deck. Loading a track starts playback. |
| **Volume** | Vertical fader from `0` (silence) to `1` (full level). |
| **Speed** | Vertical fader from `0` (stopped) through `1` (normal) to `2` (double speed). |
| **BASS / MID / TREBLE** | Rotary knobs from `-6.0` to `+6.0`. The value is drawn on the knob. |
| **Jog wheel** | Drag around the wheel to seek. The tick marks rotate with the drag. |

### Performance pads

Each deck has eight pads and a **MODE** button. The label shows **HOT CUE** or **LOOP**.

**Hot cue**

| Gesture | Result |
| --- | --- |
| <kbd>Shift</kbd> + click | Store the playhead on that pad |
| Click | Jump to the stored cue |
| <kbd>Alt</kbd> + click | Clear that cue |

A stored cue is drawn in a brighter red.

**Loop**

Press **MODE** to switch. Lengths are fixed at 120 BPM. Click a pad to loop from the current position. Click it again to stop. Switching back to hot cue also turns the loop off.

| Pad | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Length | 1/4 | 1/2 | 1 | 2 | 4 | 8 | 16 | 32 |
| | beat | beat | beat | beats | beats | beats | beats | beats |

### Music library

The table at the bottom is shared by both decks.

| | |
| --- | --- |
| **+** | Add one or more audio files. The row shows the file name and the duration as `hh:mm:ss`. |
| **Search** | Filters titles as you type. |
| **Load** | **Left Player** sends the row to the left deck. **Right Player** sends it to the right deck. |
| **Delete** | Removes the row from the library. The file on disk stays. |

## Project layout

| File | Role |
| --- | --- |
| `OtoDecks.jucer` | Projucer project |
| `Source/Main.cpp` | Application entry and desktop window |
| `Source/MainComponent.*` | Two decks, the mixer, and the library |
| `Source/DeckGUI.*` | One deck: transport, EQ, jog wheel, and pads |
| `Source/DJAudioPlayer.*` | Playback, resampling, EQ, cues, and looping |
| `Source/WaveformDisplay.*` | Waveform thumbnail and playhead |
| `Source/JogWheelDJ.*` | Drawn jog wheel and seek control |
| `Source/PerformancePadsArea.*` | Hot-cue and loop pads |
| `Source/musicLibrary.*` | Track table, search, and load-to-deck |

`DJAudioPlayer` is the audio source for a deck. `DeckGUI` listens to the buttons and sliders and draws the knobs and the circular transport buttons. `MainComponent` mixes the two players with `MixerAudioSource`.

## Licence

This project is coursework. The JUCE framework is covered by its own [licence](https://juce.com/juce-8-licence/).
