/*
  ==============================================================================

    DJAudioPlayer.h
    Updated and Modified at: 23/02/2025
    Author: Alexander Chua

  ==============================================================================
*/

//Below are the codes that I have customized

#pragma once
#include "../JuceLibraryCode/JuceHeader.h"

class DJAudioPlayer : public AudioSource {
public:
    DJAudioPlayer(AudioFormatManager& _formatManager);
    ~DJAudioPlayer();

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    /* Load the audio file, set the volume gain, playback speed ratio, playback in seconds */
    void loadURL(URL audioURL);
    void setGain(double gain);
    void setSpeed(double ratio);
    double getSpeed() const;
    void setPosition(double posInSecs);
    void setPositionRelative(double pos);
    
    /* Start or stop the playback and get the current position*/
    void start();
    void stop();
    double getPositionRelative();

    /* Set gain for low, mid and high frequency of the track */
    void setLowGain(double gainDB);
    void setMidGain(double gainDB);
    void setHighGain(double gainDB);

    /* Used for the performance pads */
    /* Hot Cue */
    void setHotCue(int padIndex);
    void triggerHotCue(int padIndex);
    bool containCue(int padIndex) const;
    void clearHotCue(int padIndex);

    /* Loop */
    void createLoopPoint(double startPos, double songLength);
    void enableLoop(bool allowLoop);
    bool isLooping() const { return loopEnabled; }


private:
    AudioFormatManager& formatManager;
    std::unique_ptr<AudioFormatReaderSource> readerSource;
    AudioTransportSource transportSource;
    ResamplingAudioSource resampleSource{ &transportSource, false, 2 };

    /* The low, mid and treble equalizer which are stored in an array with 2 filters*/
    std::array<IIRFilter, 2> lowPassFilters;
    std::array<IIRFilter, 2> midPassFilters;
    std::array<IIRFilter, 2> highPassFilters;

    /* Store the position for 8 hot cues and tracks which cues are active*/
    std::array<double, 8> hotCuePos;  
    std::array<bool, 8> hotCueValid; 

    /* The state of the audio (sample rate, bass, mid, treble and the overall gain)*/
    double sampleRate = 44100.0;
    double currentLowGain = 0.0;
    double currentMidGain = 0.0;
    double currentHighGain = 0.0;
    double currentGain = 0.0;

    /* State for high-frequency */
    std::array<float, 2> previousHighSamples = { 0.0f, 0.0f };

    /* Update filter when gain changes*/
    void updateFilters();

    /* Reset all the hot cues*/
    void resetHotCues();

    /* Loop state of the performance pads */
    bool loopEnabled = false;
    double loopStartPos = 0.0;
    double loopLength = 0.0;

};




