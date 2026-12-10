/*
  ==============================================================================

    DeckGUI.h
    Created: 15/02/2025 
    Author:  Alexander Chua

  ==============================================================================
*/

/* I have customized the code below */

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "DJAudioPlayer.h"
#include "WaveformDisplay.h"
#include "JogWheelDJ.h"
#include "PerformancePadsArea.h"
//==============================================================================
/*
*/
class DeckGUI : public Component,
    public Button::Listener,
    public Slider::Listener,
    public FileDragAndDropTarget,
    public Timer
{
public:
    DeckGUI(DJAudioPlayer* player,
        AudioFormatManager& formatManagerToUse,
        AudioThumbnailCache& cacheToUse);
    ~DeckGUI();

    void paint(Graphics&) override;
    void paintOverChildren(Graphics&) override;
    void resized() override;

    /** implement Button::Listener */
    void buttonClicked(Button*) override;

    /** implement Slider::Listener */
    void sliderValueChanged(Slider* slider) override;

    bool isInterestedInFileDrag(const StringArray& files) override;
    void filesDropped(const StringArray& files, int x, int y) override;

    void timerCallback() override;

private:
    /* This is to utilize the Jogwheel which can be use to move forward or backward of a song*/
    std::unique_ptr<JogWheelDJ> jogWheel;
    /* This is to utilize the hot cue and loop feature*/
    std::unique_ptr<PerformancePadsArea> performancePads;

    /* Customized rotary equalizer for the controls */
    class CustomRotaryLookAndFeel : public LookAndFeel_V4
    {
    public:
        void drawRotarySlider(Graphics& g, int x, int y, int width, int height, float sliderPos,
            float rotaryStartAngle, float rotaryEndAngle, Slider& slider) override;
    };

    /* Customized circular button for play, pause and load */
    class CircularButton : public TextButton
    {
    public:
        CircularButton(const String& name) : TextButton(name) {}
        void paintButton(Graphics& g, bool shouldDrawButtonAsHovered, bool shouldDrawButtonAsDown) override;
    };

    /* File chooser */
    juce::FileChooser fChooser{ "Select a file..." };

    /*Button for the bass, mid, and treble */
    Slider bassSlider;
    Slider midSlider;
    Slider trebleSlider;

    /* Label for the sliders */
    Label bassLabel{ "bassLabel", "BASS" };
    Label midLabel{ "midLabel", "MID" };
    Label trebleLabel{ "trebleLabel", "TREBLE" };
    Label volumeLabel{ "volumeLabel", "Volume" };
    Label speedLabel{ "speedLabel", "Speed" };

    /* Circular Button PLAY / LOAD */
    CircularButton playButton{ "PLAY" };
    CircularButton loadButton{ "LOAD" };

    /* The Slider Volume and Speed */
    Slider verticalVolSlider;
    Slider verticalSpeedSlider;

    WaveformDisplay waveformDisplay;
    DJAudioPlayer* player;

    /* Customized styling for the rotary equalizer knob */
    CustomRotaryLookAndFeel customLookAndFeel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DeckGUI)
};