/*
  ==============================================================================

    JogWheelDJ.cpp
    Updated: 22/02/2025 
    Author:  Alexander Chua

  ==============================================================================
*/

/* Below are the code that I tried with assistance */

// JogWheelDJ.cpp
#include "JogWheelDJ.h"

JogWheelDJ::JogWheelDJ(WaveformDisplay* waveformToUse, DJAudioPlayer* playerToUse)
    : waveformDisplay(waveformToUse),
    player(playerToUse),
    scratchMode(false),
    scratchSensitivity(0.005),
    seekSensitivity(0.002)
{
    addAndMakeVisible(waveformDisplay);
    startTimer(50);
    setWantsKeyboardFocus(true);
}

/* This will clean up the timer */
JogWheelDJ::~JogWheelDJ()
{
    stopTimer();
}

/* Draw the jogwheel appearance and the position markers */
void JogWheelDJ::paint(Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced(5);

    /* Draws the outer ring component */
    g.setColour(Colour(0xFF697565));
    g.fillEllipse(bounds);

    /* The rim detailing */
    float outerRingThickness = 10.0f;
    g.setColour(Colour(0xFF3C3D37).darker());
    g.drawEllipse(bounds, outerRingThickness);

    ///* Draw the inner circle */
    float innerRadius = bounds.getWidth() * 0.90f;
    innerBounds = bounds.withSizeKeepingCentre(innerRadius, innerRadius);
    
    /* Apply the gradient effect */
   ColourGradient gradient(
        Colour(0xFF3C3D37),
        innerBounds.getCentreX(), innerBounds.getY(),
        Colour(0xFF697565),
        innerBounds.getCentreX(), innerBounds.getBottom(),
        false);

    g.setGradientFill(gradient);
    g.fillEllipse(innerBounds);
    drawPositionMarkers(g, bounds);
}

/* Function to handle the resizing of the jogwheel and waveform placing */
void JogWheelDJ::resized()
{
    auto bounds = getLocalBounds().toFloat();
    float innerRadius = bounds.getWidth() * 0.75f; 
    innerBounds = bounds.withSizeKeepingCentre(innerRadius, innerRadius);

    if (waveformDisplay != nullptr)
    {
        waveformDisplay->setBounds(innerBounds.reduced(10).toNearestInt());
    }
}

/* Function to handle to jogwheel rotation and audio control */
void JogWheelDJ::mouseDrag(const MouseEvent& e)
{
    if (isDragging)
    {
        Point<float> center(getWidth() / 2.0f, getHeight() / 2.0f);
        float currentAngle = e.position.getAngleToPoint(center);
        float lastAngle = lastMousePosition.getAngleToPoint(center);
        float varAngle = currentAngle - lastAngle;

        if (varAngle > MathConstants<float>::pi)
            varAngle -= MathConstants<float>::twoPi;
        else if (varAngle < -MathConstants<float>::pi)
            varAngle += MathConstants<float>::twoPi;

        currentRotation += varAngle;

        float sensitivity = scratchMode ? scratchSensitivity : seekSensitivity;
        float positionDelta = varAngle * sensitivity;

        double currentPos = player->getPositionRelative();
        double newPos = jlimit(0.0, 1.0, currentPos + positionDelta);
        player->setPositionRelative(newPos);

        if (scratchMode)
        {
            double speedMultiplier = 1.0 + (std::abs(varAngle) * 10);
            player->setSpeed(std::min(speedMultiplier, 2.0));
        }

        lastMousePosition = e.position;
        repaint();
    }
}

/* Handle start of the movement in the jog wheel */
void JogWheelDJ::mouseDown(const MouseEvent& e)
{
    isDragging = true;
    lastMousePosition = e.position;

    if (scratchMode)
    {
        originalSpeed = player->getSpeed();
    }
}

/* Handle end of the movement in the jog wheel */
void JogWheelDJ::mouseUp(const MouseEvent&)
{
    isDragging = false;

    if (scratchMode)
    {
        player->setSpeed(originalSpeed);
    }
}

/* Handle the state of the jogwheel */
void JogWheelDJ::buttonClicked(Button* button)
{
    if (button == &scratchButton)
    {
        scratchMode = !scratchMode;
        scratchButton.setToggleState(scratchMode, dontSendNotification);
    }
}

/* This function is to draw the tick marks in the jogwheel*/
void JogWheelDJ::drawPositionMarkers(Graphics& g, Rectangle<float>& bounds)
{
    g.setColour(Colours::white);
    int numMarkers = 16;
    float radius = bounds.getWidth() / 2.0f;
    float outerRadius = radius - 5.0f; 
    float innerRadius = radius - 15.0f; 

    for (int i = 0; i < numMarkers; ++i)
    {
        float angle = (i * MathConstants<float>::twoPi / numMarkers) + currentRotation;
        float markerLength = (i % 4 == 0) ? 15.0f : 10.0f;

        Point<float> start(
            bounds.getCentreX() + innerRadius * std::cos(angle),
            bounds.getCentreY() + innerRadius * std::sin(angle)
        );

        Point<float> end(
            bounds.getCentreX() + outerRadius * std::cos(angle),
            bounds.getCentreY() + outerRadius * std::sin(angle)
        );

        g.drawLine(start.x, start.y, end.x, end.y, 2.0f);
    }
}

/* Updates the rotation markers */
void JogWheelDJ::timerCallback()
{
    repaint();
}