/*
  ==============================================================================

    PerformancePadsArea.h
    Created: 15/02/2025
    Author:  Alexander Chua

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "DJAudioPlayer.h"

/* I did the coding below without assistance */

//==============================================================================

class PerformancePadsArea : public Component,
    public Button::Listener
{
public:
    PerformancePadsArea(DJAudioPlayer* player);
    ~PerformancePadsArea() override;

    /* The painting, component layout when resized*/
    void paint(Graphics&) override;
    void resized() override;

    /* Processes the clicks on pads and mode button
    In hot cue mode will have to shift + click to store
    alt + click to delete and press the highlighted pad will trigger cue*/
    void buttonClicked(Button* button) override;

    /* Update the pad colors when loading new track to the deck */
    void updateNewTrack();

    /* The performance pad modes (implemented only 2/4) */
    enum PerformanceMode
    {
        HOT_CUE,
        LOOP
    };

private:
    class PerformancePad : public TextButton
    {
    public:
        PerformancePad(const String& name = "") : TextButton(name) {}
        /* Creates the drawing for the pad appearance */
        void paintButton(Graphics& g, bool shouldDrawButtonAsHovered, bool shouldDrawButtonAsDown) override;
        /* Set the color of the pad when is active or inactive */
        void setPadColor(Colour newColor) { padColor = newColor; }

    private:
        Colour padColor = Colours::black;
    };

    /* Update the pad color based on the mode */
    void updatePadColors();

    /* Update the pad name based on the mode */
    void updatePadName();

    /* Change the pad mode and handle the cleanup of previous mode */
    void setMode(PerformanceMode newMode);

    /* This will configure the performance pad */
    static const int NUM_PADS = 8;
    std::vector<std::unique_ptr<PerformancePad>> performancePads;
    Label performanceModeName;
    TextButton modeButton{ "MODE" };
    PerformanceMode currentMode;
    DJAudioPlayer* audioPlayer;

    /* Track which pad has active loop (-1 for null) */
    int activeLoopPad = -1;

    /* Loop lengths in beats(1 / 4 beat to 32 beat) */
    const std::array<double, 8> loopLengths = { 0.25, 0.5, 1.0, 2.0, 4.0, 8.0, 16.0, 32.0 };
    

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PerformancePadsArea)
};