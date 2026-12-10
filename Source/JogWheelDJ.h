/*
  ==============================================================================

    JogWheelDJ.h
    Created: 23 Feb 2025
    Author:  Alexander Chua

  ==============================================================================
*/

//Below are the codes that I have done

#pragma once
#include "../JuceLibraryCode/JuceHeader.h"
#include "DJAudioPlayer.h"
#include "WaveformDisplay.h"

class JogWheelDJ : public Component,
    public Timer,
    public Button::Listener
{
public:
    JogWheelDJ(WaveformDisplay* waveformToUse, DJAudioPlayer* playerToUse);
    ~JogWheelDJ();

    /* Below is to set up the jogwheel waveform display and audio player */
    void paint(Graphics& g) override;
    void resized() override;
    void mouseDrag(const MouseEvent& e) override;
    void mouseDown(const MouseEvent& e) override;
    void mouseUp(const MouseEvent&) override;
    void buttonClicked(Button* button) override;
    void timerCallback() override;

private:
    /* Handles the drawing of the markers */
    void drawPositionMarkers(Graphics& g, Rectangle<float>& bounds);
   
    /* Display the waveform when audio play inside the wheel */
    WaveformDisplay* waveformDisplay;

    /* To display the audio playback */
    DJAudioPlayer* player;

    /* Inner area of the jogwheel */
    Rectangle<float> innerBounds;

    /* For tracking mouse movement */
    Point<float> lastMousePosition;

    /* Current jogwheel position of rotation */
    float currentRotation = 0.0f;

    /* To check whether the wheel is being moved */
    bool isDragging = false;

    /* For scratch and seek feature of the jogwheel  */
    bool scratchMode;
    float scratchSensitivity;
    float seekSensitivity;

    /* Stores the playback speed */
    double originalSpeed = 1.0;

    /* Sets off the scratch mode*/
    TextButton scratchButton;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(JogWheelDJ)
};