/*
  ==============================================================================

    WaveformDisplay.cpp
    Updated: 22/02/2025
    Author:  Alexander Chua

  ==============================================================================
*/

#include "../JuceLibraryCode/JuceHeader.h"
#include "WaveformDisplay.h"

/* I modified the code below */
//==============================================================================
WaveformDisplay::WaveformDisplay(AudioFormatManager& formatManagerToUse,
    AudioThumbnailCache& cacheToUse) :
    audioThumb(1000, formatManagerToUse, cacheToUse),
    fileLoaded(false),
    position(0),
    visibleStart(0),
    visibleRange(10.0)

{
    // In your constructor, you should add any child components, and
    // initialise any special settings that your component needs.

    audioThumb.addChangeListener(this);
}

WaveformDisplay::~WaveformDisplay()
{
}

void WaveformDisplay::paint(Graphics& g)
{
    // Convert bounds to int Rectangle since AudioThumbnail expects int
    auto bounds = getLocalBounds();  

    /* Create the circular clipping mask */
    Path clipPath;
    clipPath.addEllipse(bounds.toFloat()); 

    /* Set the region to make the it circular */
    g.reduceClipRegion(clipPath);

    /* Fill the background */
    g.fillAll(getLookAndFeel().findColour(ResizableWindow::backgroundColourId));

    if (fileLoaded)
    {
        g.setColour(Colours::yellow);
        double totalLength = audioThumb.getTotalLength();
        if (totalLength > 0)
        {
            // Update visible start to follow playhead
            visibleStart = position * totalLength - visibleRange * 0.2;  
            visibleStart = jmax(0.0, jmin(visibleStart, totalLength - visibleRange));

            // Draw the waveform for the visible section
            audioThumb.drawChannel(g,
                bounds,
                visibleStart,                    
                visibleStart + visibleRange,     
                0,
                1.0f
            );

            // Draw playhead 
            float playheadX = bounds.getWidth() * 0.2f;
            int playheadWidth = bounds.getWidth() / 20;
            g.setColour(Colours::lightgreen);
            g.drawRect(playheadX - playheadWidth / 2.0f, 0.0f,
                static_cast<float>(playheadWidth),
                static_cast<float>(bounds.getHeight()));
        }
    }
    else
    {
        g.setColour(Colours::white);
        g.setFont(14.0f);
        g.drawText("File not loaded...", bounds,
            Justification::centred, true);
    }
}

void WaveformDisplay::resized()
{
    // This method is where you should set the bounds of any child
    // components that your component contains..

}

void WaveformDisplay::loadURL(URL audioURL)
{
    audioThumb.clear();
    fileLoaded = audioThumb.setSource(new URLInputSource(audioURL));
    if (fileLoaded)
    {
        std::cout << "wfd: loaded! " << std::endl;
        repaint();
    }
    else {
        std::cout << "wfd: not loaded! " << std::endl;
    }

}

void WaveformDisplay::changeListenerCallback(ChangeBroadcaster* source)
{
    std::cout << "wfd: change received! " << std::endl;

    repaint();

}

void WaveformDisplay::setPositionRelative(double pos)
{
    if (pos != position)
    {
        position = pos;
        repaint();
    }
}