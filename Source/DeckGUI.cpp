/*
  ==============================================================================

    DeckGUI.cpp
    Updated: 21 Feb 2025 13:44pm
    Author: Alexander Chua

  ==============================================================================
*/

//Below are the codes that I have customized

#include "../JuceLibraryCode/JuceHeader.h"
#include "DeckGUI.h"

//I havae customized the code below without assitance
//==============================================================================
DeckGUI::DeckGUI(DJAudioPlayer* _player,
    AudioFormatManager& formatManagerToUse,
    AudioThumbnailCache& cacheToUse
) : player(_player),
    waveformDisplay(formatManagerToUse, cacheToUse)
{
    // Set the background color
    getLookAndFeel().setColour(ResizableWindow::backgroundColourId, Colour(0xFF1D1616));

    // Apply custom look and feel to the EQ sliders
    bassSlider.setLookAndFeel(&customLookAndFeel);
    midSlider.setLookAndFeel(&customLookAndFeel);
    trebleSlider.setLookAndFeel(&customLookAndFeel);

    // Type of slider for the EQ
    bassSlider.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
    midSlider.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
    trebleSlider.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);

    // Set rotation angles for more natural feel
    bassSlider.setRotaryParameters(MathConstants<float>::pi * 1.2f,
        MathConstants<float>::pi * 2.8f,
        true);
    midSlider.setRotaryParameters(MathConstants<float>::pi * 1.2f,
        MathConstants<float>::pi * 2.8f,
        true);
    trebleSlider.setRotaryParameters(MathConstants<float>::pi * 1.2f,
        MathConstants<float>::pi * 2.8f,
        true);

    //The EQ ranges 
    bassSlider.setRange(-6.0, 6.0, 0.1);
    midSlider.setRange(-6.0, 6.0, 0.1);
    trebleSlider.setRange(-6.0, 6.0, 0.1);

    //Implementing colours for the label 
    bassLabel.setColour(Label::textColourId, Colours::white);
    midLabel.setColour(Label::textColourId, Colours::white);
    trebleLabel.setColour(Label::textColourId, Colours::white);

    //Creating the label just right below the knob sliders
    bassLabel.setJustificationType(Justification::centred);
    midLabel.setJustificationType(Justification::centred);
    trebleLabel.setJustificationType(Justification::centred);
    
    // Hide the text box to prevent confusion and better UI
    bassSlider.setTextBoxStyle(Slider::NoTextBox, true, 0, 0);
    midSlider.setTextBoxStyle(Slider::NoTextBox, true, 0, 0);
    trebleSlider.setTextBoxStyle(Slider::NoTextBox, true, 0, 0);

    //Listener for the EQ sliders
    bassSlider.addListener(this);
    midSlider.addListener(this);
    trebleSlider.addListener(this);
    
    //To make the bass, mid and treble slider appear in the GUI
    addAndMakeVisible(bassSlider);
    addAndMakeVisible(midSlider);
    addAndMakeVisible(trebleSlider);

    //Make the label for EQ appear in the GUI
    addAndMakeVisible(bassLabel);
    addAndMakeVisible(midLabel);
    addAndMakeVisible(trebleLabel);
   
    //Styling the Volume and Speed slider
    //Set the slider style from horizontal to vertical for volume and speed
    verticalVolSlider.setSliderStyle(Slider::LinearVertical);
    verticalSpeedSlider.setSliderStyle(Slider::LinearVertical);

    //Set the range for volume slider, initialize the original value for volume
    verticalVolSlider.setRange(0.0, 1.0);
    verticalVolSlider.setValue(0.0);

    //Set the range for speed slider, initialize the initial value for speed
    verticalSpeedSlider.setRange(0.0, 2.0, 0.01);
    verticalSpeedSlider.setValue(1.0);

    //Remove the text box for both volume and speed
    verticalVolSlider.setTextBoxStyle(Slider::NoTextBox, true, 0, 0);
    verticalSpeedSlider.setTextBoxStyle(Slider::NoTextBox, true, 0, 0);

    // Customize the color for volume slider
    verticalVolSlider.setColour(Slider::trackColourId, Colour(0xFFD98324));
    verticalVolSlider.setColour(Slider::thumbColourId, Colour(0xFFEFDCAB));
    verticalVolSlider.setColour(Slider::backgroundColourId, Colour(0xFFF2F6D0));

    // Customize the color for speed slider
    verticalSpeedSlider.setColour(Slider::trackColourId, Colour(0xFFD98324));
    verticalSpeedSlider.setColour(Slider::thumbColourId, Colour(0xFFEFDCAB));
    verticalSpeedSlider.setColour(Slider::backgroundColourId, Colour(0xFFD98324));

    //Set the label name size larger for both volume and speed
    volumeLabel.setFont(Font(12.0f));  
    speedLabel.setFont(Font(12.0f));

    //Set the label name for both volume and speed
    volumeLabel.setText("Volume", dontSendNotification);  
    speedLabel.setText("Speed", dontSendNotification);

    //Set color for the volume label
    volumeLabel.setColour(Label::textColourId, Colours::white);
    speedLabel.setColour(Label::textColourId, Colours::white);

    //Creating the label just right below the volume and speed slider
    volumeLabel.setJustificationType(Justification::centred);
    speedLabel.setJustificationType(Justification::centred);

    //Listener for the volume and speed slider
    verticalVolSlider.addListener(this);
    verticalSpeedSlider.addListener(this);
   
    //Make the label for volume and speed appear in GUI
    addAndMakeVisible(volumeLabel);
    addAndMakeVisible(speedLabel);
   
    //Make the slider appear in GUI
    addAndMakeVisible(verticalVolSlider);
    addAndMakeVisible(verticalSpeedSlider);

    //To make the jog wheel appear in the GUI
    jogWheel = std::make_unique<JogWheelDJ>(&waveformDisplay, player);
    addAndMakeVisible(jogWheel.get());

    //To make the performance pad appear in the GUI
    performancePads = std::make_unique<PerformancePadsArea>(player);
    addAndMakeVisible(performancePads.get());

    // Add circular buttons for play and load with listeners
    addAndMakeVisible(playButton);
    addAndMakeVisible(loadButton);
    playButton.addListener(this);
    loadButton.addListener(this);

    startTimer(500);


}

DeckGUI::~DeckGUI()
{
    stopTimer();
    bassSlider.setLookAndFeel(nullptr);
    midSlider.setLookAndFeel(nullptr);
    trebleSlider.setLookAndFeel(nullptr);
}

void DeckGUI::paint(Graphics& g)
{
 
    g.fillAll(getLookAndFeel().findColour(ResizableWindow::backgroundColourId));   

}

void DeckGUI::paintOverChildren(Graphics& g)
{
    g.setColour(Colours::lightcoral);
    g.drawRect(getLocalBounds(), 1);
}

//Function when DeckGUI is resized
void DeckGUI::resized()
{
    auto bounds = getLocalBounds();
    auto width = bounds.getWidth();
    auto height = bounds.getHeight();

    //The equalizer area layout
    //The position of the equalizer on top
    int eqSize = height * 0.10;
    int eqY = height * 0.05;

    //Positioning the equalizer to make sure spacing is even
    bassSlider.setBounds(width * 0.2 - eqSize / 2, eqY, eqSize, eqSize);
    midSlider.setBounds(width * 0.5 - eqSize / 2, eqY, eqSize, eqSize);
    trebleSlider.setBounds(width * 0.8 - eqSize / 2, eqY, eqSize, eqSize);

    //Positioning the labels below each equalizer knobs
    int labelHeight = 20;
    int labelY = eqY + eqSize + 5; 
    bassLabel.setBounds(width * 0.2 - eqSize / 2, labelY, eqSize, labelHeight);
    midLabel.setBounds(width * 0.5 - eqSize / 2, labelY, eqSize, labelHeight);
    trebleLabel.setBounds(width * 0.8 - eqSize / 2, labelY, eqSize, labelHeight);
    
    //The Volume and Speed Sliders
    //Position of volume and speed on opposite sides
    int sliderWidth = width * 0.08;       
    int sliderHeight = height * 0.35;     
    int sliderY = height * 0.30;          

    verticalVolSlider.setBounds(width * 0.05, sliderY, sliderWidth, sliderHeight);
    verticalSpeedSlider.setBounds(width * 0.95 - sliderWidth, sliderY, sliderWidth, sliderHeight);

    //Positioning the slider's label 
    int verticalLabelHeight = 20; 
    int labelWidth = sliderWidth * 2;  
    int volumeLabelY = sliderY + sliderHeight;

    //Make sure the labels are centred under each slider
    volumeLabel.setBounds(width * 0.05 - (labelWidth - sliderWidth) / 2,
        volumeLabelY,
        labelWidth,
        verticalLabelHeight);

    speedLabel.setBounds(width * 0.95 - sliderWidth - (labelWidth - sliderWidth) / 2,
        volumeLabelY,
        labelWidth,
        verticalLabelHeight);

    //The Jogwheel
    //Positioning the jogwheel in the center of each deck
    auto jogwheelSize = height * 0.35;
    auto jogwheelBounds = Rectangle<int>(width * 0.5 - jogwheelSize / 2,
        height * 0.3,
        jogwheelSize, jogwheelSize);

    jogWheel->setBounds(jogwheelBounds);

    //The PLAY/LOAD button
    //Positioning the play and load button below the volume slider
    int buttonSize = height * 0.1;
    playButton.setBounds(width * 0.15 - buttonSize / 2,
        height * 0.7,
        buttonSize, buttonSize);

    loadButton.setBounds(width * 0.15 - buttonSize / 2,
        height * 0.85,
        buttonSize, buttonSize);

    //The Performance Pad feature
    //Make sure the performance pad appear below the jogwheel and beside the PLAY/LOAD button
    auto padsX = width * 0.30;
    auto padsWidth = width * 0.6;
    auto padsY = height * 0.70;
    auto padsHeight = height * 0.3;

    performancePads->setBounds(padsX, padsY, padsWidth, padsHeight);
}

//Function for button event handler
void DeckGUI::buttonClicked(Button* button)
{
    if (button == &playButton)
    {
        if (button->getButtonText() == "PLAY")
        {
            player->start();
            button->setButtonText("PAUSE");
        }
        else
        {
            player->stop();
            button->setButtonText("PLAY");
        }
    }
    else if (button == &loadButton)
    {
        auto fileChooserFlags = FileBrowserComponent::canSelectFiles;

        fChooser.launchAsync(fileChooserFlags, [this](const FileChooser& chooser)
            {
                auto file = chooser.getResult();
                if (file != File{})
                {
                    player->loadURL(URL{ file });
                    waveformDisplay.loadURL(URL{ file });
                    performancePads->updateNewTrack();

                    player->start();
                    playButton.setButtonText("PAUSE");
                }
            });
    }
}

//Function for value change in the slider handler
void DeckGUI::sliderValueChanged(Slider* slider)
{
    if (slider == &bassSlider)
    {
        player->setLowGain(slider->getValue());
    }
    else if (slider == &midSlider)
    {
        player->setMidGain(slider->getValue());
    }
    else if (slider == &trebleSlider)
    {
        player->setHighGain(slider->getValue());
    }
    else if (slider == &verticalVolSlider)
    {
        player->setGain(slider->getValue());
    }
    else if (slider == &verticalSpeedSlider)
    {
        player->setSpeed(slider->getValue());
    }
}

bool DeckGUI::isInterestedInFileDrag(const StringArray& files)
{
    std::cout << "DeckGUI::isInterestedInFileDrag" << std::endl;
    return true;
}

void DeckGUI::filesDropped(const StringArray& files, int x, int y)
{
    std::cout << "DeckGUI::filesDropped" << std::endl;
    if (files.size() == 1)
    {
        player->loadURL(URL{ File{files[0]} });
        waveformDisplay.loadURL(URL{ File{files[0]} });

        // Start playback automatically
        player->start();
        playButton.setButtonText("PAUSE");
    }
}

void DeckGUI::timerCallback()
{
    waveformDisplay.setPositionRelative(
        player->getPositionRelative());
}

//Function for customizing the slider drawing
void DeckGUI::CustomRotaryLookAndFeel::drawRotarySlider(Graphics& g, int x, int y, int width, int height, float sliderPos,
    float rotaryStartAngle, float rotaryEndAngle, Slider& slider)
{
    //The calculation that is necessary for making the rotary equalizer
    auto bounds = Rectangle<int>(x, y, width, height).toFloat();
    auto radius = jmin(bounds.getWidth(), bounds.getHeight()) / 2.0f;
    auto centerX = bounds.getCentreX();
    auto centerY = bounds.getCentreY();
    auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    //Main knob
    g.setColour(Colour(0xFFEFDCAB));
    g.fillEllipse(bounds);

    //Indicator line
    g.setColour(Colours::black); 
    auto lineEndX = centerX + radius * std::cos(angle - MathConstants<float>::pi * 0.5f);
    auto lineEndY = centerY + radius * std::sin(angle - MathConstants<float>::pi * 0.5f);
    g.drawLine(centerX, centerY, lineEndX, lineEndY, 1.0f);

    //Value Text
    g.setColour(Colours::white);
    g.setFont(15.0f);
    String valueText = String(slider.getValue(), 1);
    g.drawText(valueText, bounds.toNearestInt(), Justification::centred, false);
}

//Function for the circular button (PLAY/LOAD)
void DeckGUI::CircularButton::paintButton(Graphics& g, bool shouldDrawButtonAsHovered, bool shouldDrawButtonAsDown)
{
    auto bounds = getLocalBounds().toFloat().reduced(2);

   //Colour of each state when in original, hovering and pressed state
    if (shouldDrawButtonAsDown)
        g.setColour(Colour(0xFFF2F6D0));
    else if (shouldDrawButtonAsHovered)
        g.setColour(Colour(0xFFEFDCAB));
    else
        g.setColour(Colour(0xFFD98324));

    //The circle
    g.fillEllipse(bounds);

    //The border
    g.setColour(Colours::white);
    g.drawEllipse(bounds, 1.0f);

    //The text for identification of button
    g.setColour(Colours::white);
    g.setFont(getHeight() * 0.3f);
    g.drawText(getButtonText(), getLocalBounds(), Justification::centred, true);
}



