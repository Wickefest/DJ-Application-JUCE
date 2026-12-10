/*
  ==============================================================================

    PerformancePadsArea.cpp
    Updated: 23 Feb 2025
    Author:  Alexander Chua

  ==============================================================================
*/

#include "PerformancePadsArea.h"

/* I did the coding below without assistance */
//==============================================================================
PerformancePadsArea::PerformancePadsArea(DJAudioPlayer* player)
    : audioPlayer(player), currentMode(HOT_CUE)
{
    /* Initializing the performance pad to the GUI */
    for (int i = 0; i < NUM_PADS; ++i)
    {
        auto pad = std::make_unique<PerformancePad>(String(i + 1));
        pad->addListener(this);
        addAndMakeVisible(*pad);
        performancePads.push_back(std::move(pad));
    }

    /* Initializing the mode button */
    addAndMakeVisible(modeButton);
    modeButton.addListener(this);
    modeButton.setColour(TextButton::buttonColourId, Colour(0xFFC8AAAA));
    modeButton.setColour(TextButton::textColourOffId, Colours::black);

    /* Initializing the mode name (label) */
    addAndMakeVisible(performanceModeName);
    performanceModeName.setColour(Label::textColourId, Colours::white);
    performanceModeName.setJustificationType(Justification::centred);
    performanceModeName.setFont(Font(14.0f));

    /* Update the performance pad colors */
    updatePadColors();

    /* Update the performance pad name */
    updatePadName();
}

PerformancePadsArea::~PerformancePadsArea()
{
}

void PerformancePadsArea::paint(Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(ResizableWindow::backgroundColourId));
}

/* Function to adjust the performance pad when adjust */
void PerformancePadsArea::resized()
{
    auto bounds = getLocalBounds();
    int width = bounds.getWidth();
    int height = bounds.getHeight();

    int modeButtonWidth = width * 0.15;
    int modeButtonHeight = height * 0.1;
    modeButton.setBounds(modeButtonWidth, height * 0.05, modeButtonWidth, modeButtonHeight);

    double maxPadSize = 55.0;
    int padAreaWidth = width * 0.95;
    int padSpacing = padAreaWidth / 16;

    int padSize = jmin((padAreaWidth - (padSpacing * 5)) / 4, (int)maxPadSize);
    int padY = modeButtonHeight + 15;

    int fourthPadX = width * 0.15 + (3 * (padSize + padSpacing)); 
    performanceModeName.setBounds(fourthPadX - padSize, height * 0.05,
        padSize * 3, 
        modeButtonHeight);

    for (int i = 0; i < NUM_PADS; ++i)
    {
        int row = i / 4;
        int col = i % 4;
        int x = width * 0.15 + (col * (padSize + padSpacing));
        int y = padY + (row * (padSize + padSpacing));
        performancePads[i]->setBounds(x, y, padSize, padSize);
    }
}


void PerformancePadsArea::PerformancePad::paintButton(Graphics& g, bool shouldDrawButtonAsHovered, bool shouldDrawButtonAsDown)
{
    auto bounds = getLocalBounds().toFloat().reduced(2);

    Colour baseColor = padColor;
    if (shouldDrawButtonAsDown)
        baseColor = baseColor.brighter(0.3f);
    else if (shouldDrawButtonAsHovered)
        baseColor = baseColor.brighter(0.1f);

    g.setColour(baseColor);
    g.fillRoundedRectangle(bounds, 4.0f);

    g.setColour(Colours::white);
    float padBorderThickness = 1.5f;
    g.drawRoundedRectangle(bounds, 4.0f, padBorderThickness);

    g.setColour(Colours::white);
    g.setFont(getHeight() * 0.3f);
    g.drawText(getButtonText(), getLocalBounds(), Justification::centred, true);
}

/* Function that controls the color based on the current mode */
void PerformancePadsArea::updatePadColors()
{
    switch (currentMode)
    {
    case HOT_CUE:
        for (size_t i = 0; i < performancePads.size(); ++i)
        {
            if (audioPlayer->containCue(i))
            {
                performancePads[i]->setPadColor(Colours::red);
            }
            else
            {
                performancePads[i]->setPadColor(Colours::darkred);
            }
            performancePads[i]->repaint();
        }
        break;
    case LOOP:
        for (size_t i = 0; i < performancePads.size(); ++i)
        {
            if (i == activeLoopPad && audioPlayer->isLooping())
            {
                performancePads[i]->setPadColor(Colours::darkseagreen);
            }
            else
            {
                performancePads[i]->setPadColor(Colours::darkgreen);
            }
            performancePads[i]->repaint();
        }
        break;
    }
}

/* Function to switch the name base on the mode */
void PerformancePadsArea::updatePadName()
{
    String modeText;
    switch (currentMode)
    {
    case HOT_CUE:
        modeText = "HOT CUE";
        break;
    case LOOP:
        modeText = "LOOP";
        break;
    }
    performanceModeName.setText(modeText, dontSendNotification);
}

/* Function that controls the switching of the mode */
void PerformancePadsArea::setMode(PerformanceMode newMode)
{
    if (currentMode == LOOP && newMode == HOT_CUE && activeLoopPad >= 0)
    {
        audioPlayer->enableLoop(false);
        activeLoopPad = -1;
    }

    currentMode = newMode;
    updatePadColors();
    updatePadName();
}

/* Function below controls the performance pad mode button */
void PerformancePadsArea::buttonClicked(Button* button) 
{
    if (button == &modeButton) {
        currentMode = (currentMode == HOT_CUE) ? LOOP : HOT_CUE;
        updatePadColors();
        updatePadName();
    }
    else 
    {
        for (size_t i = 0; i < performancePads.size(); ++i) {
            if (button == performancePads[i].get()) {
                const double beatsPerSecond = 120.0 / 60.0;
                double loopLengthInSeconds = 0.0;
                switch (currentMode) 
                {
                    case HOT_CUE:
                        if (ModifierKeys::getCurrentModifiers().isShiftDown()) 
                        {
                            // Shift + Click = Set Cue
                            audioPlayer->setHotCue(i);
                            performancePads[i]->setPadColor(Colours::red);
                        }
                        else if (ModifierKeys::getCurrentModifiers().isAltDown()) 
                        {
                            // Alt + Click = Clear cue
                            audioPlayer->clearHotCue(i);
                            performancePads[i]->setPadColor(Colours::darkred);
                        }
                        else 
                        {
                            /* Trigger the cue and clear the loop */
                            if (activeLoopPad >= 0) {
                                audioPlayer->enableLoop(false);
                                performancePads[activeLoopPad]->setPadColor(Colours::red);
                                activeLoopPad = -1;
                            }
                            audioPlayer->triggerHotCue(i);
                        }
                        break;

                    case LOOP:
                        loopLengthInSeconds = loopLengths[i] / beatsPerSecond;

                        if (activeLoopPad == i)
                        {
                            audioPlayer->enableLoop(false);
                            performancePads[i]->setPadColor(Colours::darkgreen);
                            activeLoopPad = -1;
                        }
                        else
                        {
                            /* Creates a new loop */
                            if (activeLoopPad >= 0)
                            {
                                performancePads[activeLoopPad]->setPadColor(Colours::darkgreen);
                                performancePads[activeLoopPad]->repaint();
                            }

                            /* Create new loop from current position */ 
                            double currentPos = audioPlayer->getPositionRelative();
                            audioPlayer->createLoopPoint(currentPos, loopLengthInSeconds);
                            audioPlayer->enableLoop(true);

                            /* Update colors and active pad */
                            performancePads[i]->setPadColor(Colours::darkseagreen);
                            performancePads[i]->repaint(); 
                            activeLoopPad = i;
                        }
                        break;
                }
                break;
            }
        }
    }
}

/* Function refreshes pad colors for new tracks */
void PerformancePadsArea::updateNewTrack()
{
    updatePadColors();
}