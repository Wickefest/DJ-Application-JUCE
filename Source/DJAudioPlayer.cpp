/*
==============================================================================

    DJAudioPlayer.cpp
    Updated: 22/02/2025
    Author: Alexander Chua

==============================================================================
*/

//I have customized the code below

#include "DJAudioPlayer.h"


DJAudioPlayer::DJAudioPlayer(AudioFormatManager& _formatManager)
    : formatManager(_formatManager)
{
    /* Originally the hot cue are set to inactive */
    hotCueValid.fill(false);
    hotCuePos.fill(0.0);
}
DJAudioPlayer::~DJAudioPlayer()
{
}

/* Function to prepare audio sources */
void DJAudioPlayer::prepareToPlay(int samplesPerBlockExpected, double _sampleRate)
{
    transportSource.prepareToPlay(samplesPerBlockExpected, _sampleRate);
    resampleSource.prepareToPlay(samplesPerBlockExpected, _sampleRate);

    sampleRate = _sampleRate;
    updateFilters();
}

/* Function to get the audio block and processes each channel (bass, mid, high) */
void DJAudioPlayer::getNextAudioBlock(const AudioSourceChannelInfo& bufferToFill)
{
    if (readerSource.get() == nullptr)
    {
        bufferToFill.clearActiveBufferRegion();
        return;
    }

    resampleSource.getNextAudioBlock(bufferToFill);

    for (int chan = 0; chan < bufferToFill.buffer->getNumChannels(); ++chan) {
        auto* data = bufferToFill.buffer->getWritePointer(chan, bufferToFill.startSample);

        for (int i = 0; i < bufferToFill.numSamples; ++i) {
            float lowData = lowPassFilters[chan].processSingleSampleRaw(data[i]);
            float midData = midPassFilters[chan].processSingleSampleRaw(data[i]);
            float highData = highPassFilters[chan].processSingleSampleRaw(data[i]);

            // Mix with EQ
            float mix = 0.0f;
    
            /* For Bass */
            mix += lowData * (currentLowGain > 0 ?
                (2.0f + currentLowGain / 5.0f) :
                (1.0f + currentLowGain / 10.0f));

            /* For Mid */
            mix += midData * (1.0f + currentMidGain / 7.0f);

            /* For Treble */
            if (currentHighGain < 0) {
                float echo = previousHighSamples[chan] * (-currentHighGain / 5.0f);
                mix += highData * (1.0f + currentHighGain / 7.0f) + echo;
                previousHighSamples[chan] = highData;
            }
            else 
            {
                mix += highData * (1.0f + currentHighGain / 5.0f);
                previousHighSamples[chan] = 0;
            }
            data[i] = mix;
        }
    }
}

/* Function to clean the audio resource when playback stop */
void DJAudioPlayer::releaseResources()
{
    transportSource.releaseResources();
    resampleSource.releaseResources();
}

/* Function to load the file */
void DJAudioPlayer::loadURL(URL audioURL)
{
    auto* reader = formatManager.createReaderFor(audioURL.createInputStream(false));
    if (reader != nullptr) // good file!
    {
        std::unique_ptr<AudioFormatReaderSource> newSource(new AudioFormatReaderSource(reader,
            true));
        transportSource.setSource(newSource.get(), 0, nullptr, reader->sampleRate);
        readerSource.reset(newSource.release());

        // Set initial gain to 0
        transportSource.setGain(currentGain);
        resetHotCues();
    }
}

/* Function to set the volume output */
void DJAudioPlayer::setGain(double gain)
{
    if (gain < 0 || gain > 1.0)
    {
        std::cout << "DJAudioPlayer::setGain gain should be between 0 and 1" << std::endl;
    }
    else {
        currentGain = gain;
        transportSource.setGain(gain);
    }
}

/* Function to set the bass volume  */
void DJAudioPlayer::setLowGain(double gainDB)
{
    currentLowGain = gainDB;
    updateFilters();
}

/* Function to set the mid volume */
void DJAudioPlayer::setMidGain(double gainDB)
{
    currentMidGain = gainDB;
    updateFilters();
}

/* Function tgo set the treble volume */
void DJAudioPlayer::setHighGain(double gainDB)
{
    currentHighGain = gainDB;
    updateFilters();
}

/* Update every equalizer coeeficients when the gain changes k*/
void DJAudioPlayer::updateFilters()
{
    /* For strong low shelf basses */
    auto lowCoeffs = IIRCoefficients::makeLowShelf(sampleRate, 100.0f, 2.5f,
        Decibels::decibelsToGain(currentLowGain * 3.0));
    for (auto& filter : lowPassFilters)
        filter.setCoefficients(lowCoeffs);

    /* Mid sound vocal prescence */
    auto midCoeffs = IIRCoefficients::makePeakFilter(sampleRate, 1000.0f, 0.7f,
        Decibels::decibelsToGain(currentMidGain * 1.5));
    for (auto& filter : midPassFilters)
        filter.setCoefficients(midCoeffs);

    /* For high notes */
    auto highCoeffs = IIRCoefficients::makeHighShelf(sampleRate, 4000.0f, 2.0f,
        Decibels::decibelsToGain(currentHighGain * 2.0));
    for (auto& filter : highPassFilters)
        filter.setCoefficients(highCoeffs);
}

/* Function to control the speed of the track */
void DJAudioPlayer::setSpeed(double ratio)
{
    if (ratio < 0 || ratio > 2.0)
    {
        std::cout << "DJAudioPlayer::setSpeed ratio should be between 0 and 2" << std::endl;
        return;
    }

    double actualSpeed;
    if (ratio < 1.0) {
        actualSpeed = 0.5 + (ratio * 0.5);
    }
    else {
        actualSpeed = 1.0 + ((ratio - 1.0) * 0.5);
    }

    resampleSource.setResamplingRatio(actualSpeed);
}

/* Function to set the position of the track */
void DJAudioPlayer::setPosition(double posInSecs)
{
    transportSource.setPosition(posInSecs);
}

void DJAudioPlayer::setPositionRelative(double pos)
{
    if (pos < 0 || pos > 1.0)
    {
        std::cout << "DJAudioPlayer::setPositionRelative pos should be between 0 and 1" << std::endl;
    }
    else {
        double posInSecs = transportSource.getLengthInSeconds() * pos;
        setPosition(posInSecs);
    }
}

/* To convert back the slider value*/
double DJAudioPlayer::getSpeed() const
{
    double actualSpeed = resampleSource.getResamplingRatio();

    if (actualSpeed < 1.0) 
    {
        return (actualSpeed - 0.5) * 2.0;
    }
    else 
    {
        return ((actualSpeed - 1.0) * 2.0) + 1.0;
    }

}

/* Function to start the audio */
void DJAudioPlayer::start()
{
    transportSource.start();
}

/* Function to pause the audio */
void DJAudioPlayer::stop()
{
    transportSource.stop();
}

/* Returns the current playback position as percentage to handle loop point repositioning */
double DJAudioPlayer::getPositionRelative()
{
    if (transportSource.getLengthInSeconds() <= 0)
        return 0.0;

    double currentPos = transportSource.getCurrentPosition() / transportSource.getLengthInSeconds();

    if (loopEnabled)
    {
        if (currentPos >= loopStartPos + loopLength)
        {
            transportSource.setPosition(loopStartPos * transportSource.getLengthInSeconds());
            return loopStartPos;
        }
    }

    return currentPos;
}

/* Stores hot cue in the current position */
void DJAudioPlayer::setHotCue(int padIndex)
{
    if (padIndex >= 0 && padIndex < 8)
    {
        hotCuePos[padIndex] = getPositionRelative();
        hotCueValid[padIndex] = true;
    }
}

/* Funciton to jump directly to the stored hot cue */
void DJAudioPlayer::triggerHotCue(int padIndex)
{
    if (padIndex >= 0 && padIndex < 8 && hotCueValid[padIndex])
    {
        setPositionRelative(hotCuePos[padIndex]);
    }
}

/* Function to check whether the hot cue exist */
bool DJAudioPlayer::containCue(int padIndex) const
{
    if (padIndex >= 0 && padIndex < 8) {
        return hotCueValid[padIndex];
    }
    return false;
}

/* Function to remove the hot cue  */
void DJAudioPlayer::clearHotCue(int padIndex) {
    if (padIndex >= 0 && padIndex < 8) {
        hotCueValid[padIndex] = false;
    }
}

/* Function to reset all the hot cues stored */
void DJAudioPlayer::resetHotCues()
{
    hotCuePos.fill(0.0);
    hotCueValid.fill(false);
}

/* Function to set the loop at the specific moment */
void DJAudioPlayer::createLoopPoint(double startPos, double lengthInSeconds)
{
    if (transportSource.getLengthInSeconds() > 0)
    {
        loopStartPos = startPos;
        loopLength = lengthInSeconds / transportSource.getLengthInSeconds();

        if (loopEnabled)
        {
            setPositionRelative(startPos);
        }
    }
}

/* Function to activate the loop */
void DJAudioPlayer::enableLoop(bool shouldLoop)
{
    loopEnabled = shouldLoop;
    if (shouldLoop)
    {
        setPositionRelative(loopStartPos);
    }
}

