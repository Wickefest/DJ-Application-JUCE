/*
==============================================================================

MusicLibrary.cpp
Updated : 23 Feb 2025 13:44pm
Author : Alexander Chua

==============================================================================
*/

#include "MusicLibrary.h"

/* I did the coding without any assistance */

MusicLibrary::MusicLibrary(DeckGUI* _deck1, DeckGUI* _deck2)
    : deck1(_deck1), deck2(_deck2)
{
    /* Initializing the music library table to the DeckGUI */
    addAndMakeVisible(table);
    table.setModel(this);
    table.getHeader().setStretchToFitActive(true);
    table.setMultipleSelectionEnabled(false);

    /* Creating te header for each column */
    auto& header = table.getHeader();
    header.addColumn("Track title", 1, 100, 50, -1,
        TableHeaderComponent::notResizableOrSortable);
    header.addColumn("Duration", 2, 100, 50, -1,
        TableHeaderComponent::notResizableOrSortable);
    header.addColumn("Left Player", 3, 100, 50, -1,
        TableHeaderComponent::notResizableOrSortable);
    header.addColumn("Right Player", 4, 100, 50, -1,
        TableHeaderComponent::notResizableOrSortable);
    header.addColumn("Remove", 5, 100, 50, -1,
        TableHeaderComponent::notResizableOrSortable);

    /* Styling the table for visual aesthetic */
    table.setColour(ListBox::backgroundColourId, Colour(0xFFFEE715));
    table.setColour(ListBox::outlineColourId, Colours::darkslateblue);
    table.setOutlineThickness(1);

    /* Creating and customization of the search box with listener */
    addAndMakeVisible(searchBox);
    searchBox.setTextToShowWhenEmpty("Search for tracks...", Colours::grey);
    searchBox.setColour(TextEditor::backgroundColourId, Colour(0xFF101820));
    searchBox.setColour(TextEditor::textColourId, Colours::lightcoral);
    searchBox.addListener(this);

    /* Prevent overflowing horizontally */
    table.getViewport()->setScrollBarsShown(true, false);

    /* Creating the addition of tracks and style it with listener */
    addAndMakeVisible(addTrackButton);
    addTrackButton.addListener(this);
    addTrackButton.setColour(TextButton::buttonColourId, Colour(0xFF101820));
    addTrackButton.setColour(TextButton::textColourOffId, Colours::lightcoral);
    
    /* Initialize file chooser with different formats available */ 
    fileChooser = std::make_unique<FileChooser>("Select audio files...",
        File::getSpecialLocation(File::userMusicDirectory),
        "*.mp3;*.wav;*.aif;*.aiff");
}

MusicLibrary::~MusicLibrary()
{
}

void MusicLibrary::paint(Graphics& g)
{
    g.fillAll(Colour(0xFF2C2C2C));
}

/* When music library is resized */
void MusicLibrary::resized()
{
    auto bounds = getLocalBounds();

    /* Button position and sizing */
    int buttonWidth = 30;
    int buttonHeight = 30;
    addTrackButton.setBounds(0, 0, buttonWidth, buttonHeight);

    /* Searchbox position and sizing */
    searchBox.setBounds(buttonWidth, 0, bounds.getWidth() - buttonWidth, buttonHeight);

    /* Fill up the remaining space to make visually appealing */
    table.setBounds(0, buttonHeight, bounds.getWidth(), bounds.getHeight() - buttonHeight);

    auto& header = table.getHeader();
    header.setStretchToFitActive(true);  

    float totalWidth = bounds.getWidth();
    header.setColumnWidth(1, totalWidth * 0.4f);  
    header.setColumnWidth(2, totalWidth * 0.2f); 
    header.setColumnWidth(3, totalWidth * 0.15f);
    header.setColumnWidth(4, totalWidth * 0.15f); 
    header.setColumnWidth(5, totalWidth * 0.1f);  
}

/* Function to add tracks to the music library */
void MusicLibrary::addTrack(const File& file)
{
    if (file.existsAsFile())
    {
        std::unique_ptr<AudioFormatReader> reader(formatManager.createReaderFor(file));
        String duration;

        if (reader != nullptr)
        {
            double durationSeconds = reader->lengthInSamples / reader->sampleRate;
            duration = formatDuration(durationSeconds);
        }
        else
        {
            duration = "00:00:00";
        }

        TrackInfo track(file, duration);
        tracks.push_back(track);
    }
}

/* Button event handler in the music library (load, add, delete)*/
void MusicLibrary::buttonClicked(Button* button)
{
    if (button == &addTrackButton)
    {
        if (fileChooser != nullptr)
        {
            fileChooser->launchAsync(FileBrowserComponent::openMode | FileBrowserComponent::canSelectMultipleItems,
                [this](const FileChooser& fc)
                {
                    auto results = fc.getResults();
                    for (const auto& file : results)
                    {
                        addTrack(file);
                    }
                    updateFilteredTracks();
                    table.updateContent();
                });
        }
    }
    else
    {
        String name = button->getName();
        auto parts = StringArray::fromTokens(name, ":", "");

        if (parts.size() == 2)
        {
            int row = parts[0].getIntValue();
            int columnId = parts[1].getIntValue();

            if (columnId == 3)
            {
                loadToPlayer(deck1, row);
            }
            else if (columnId == 4)
            {
                loadToPlayer(deck2, row);
            }
            else if (columnId == 5) 
            {
                removeTrack(row);
            }
        }
    }
}

/* Updates the element within the table */
Component* MusicLibrary::refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected,
    Component* existingComponentToUpdate)
{
    if (rowNumber >= filteredTracks.size())
        return nullptr;

    if (columnId >= 3 && columnId <= 5)
    {
        auto* button = static_cast<TextButton*>(existingComponentToUpdate);

        if (button == nullptr)
        {
            button = new TextButton();
            button->setColour(TextButton::buttonColourId, Colour(0xFF443627));
            button->setColour(TextButton::textColourOffId, Colour(0xFFEFDCAB));
        }

        String buttonText = columnId == 5 ? "Delete" : "Load";
        button->setButtonText(buttonText);
        button->setName(String(rowNumber) + ":" + String(columnId));
        button->addListener(this);

        return button;
    }

    return nullptr;
}

/* Load the tracks to left or right deck */
void MusicLibrary::loadToPlayer(DeckGUI* deck, int row)
{
    if (row >= 0 && row < filteredTracks.size())
    {
        size_t trackIndex = filteredTracks[row];
        if (trackIndex < tracks.size())
        {
            StringArray files;
            files.add(tracks[trackIndex].getFile().getFullPathName());
            deck->filesDropped(files, 0, 0);
        }
    }
}

/* Removes the track from the library */
void MusicLibrary::removeTrack(int row)
{
    if (row >= 0 && row < filteredTracks.size())
    {
        int trackIndex = filteredTracks[row];
        if (trackIndex < tracks.size())
        {
            tracks.erase(tracks.begin() + trackIndex);
            updateFilteredTracks();
            table.updateContent();
        }
    }
}

/* Format the duration of the tracks in seconds to hour, minute and second */
String MusicLibrary::formatDuration(double seconds)
{
    int hour = (int)(seconds / 3600);
    int minute = (int)((seconds - hour * 3600) / 60);
    int second = (int)(seconds - hour * 3600 - minute * 60);

    return String::formatted("%02d:%02d:%02d", hour, minute, second);
}

/* Function used to handle search box text changes that matches the input */
void MusicLibrary::textEditorTextChanged(TextEditor& editor)
{
    if (&editor == &searchBox)
    {
        updateFilteredTracks();
        table.updateContent();
    }
}

/* Update the filtered tracks based on search */
void MusicLibrary::updateFilteredTracks()
{
    filteredTracks.clear();
    String searchTerm = searchBox.getText().toLowerCase();

    for (size_t i = 0; i < tracks.size(); ++i)
    {
        if (searchTerm.isEmpty() ||
            tracks[i].getFile().getFileNameWithoutExtension().toLowerCase().contains(searchTerm))
        {
            filteredTracks.push_back(i);
        }
    }
}

/* Get the number of rows of the table*/
int MusicLibrary::getNumRows()
{
    return filteredTracks.size();
}

/* Function to paint the row background with alternating colors */
void MusicLibrary::paintRowBackground(Graphics& g, int rowNumber,
    int width, int height, bool rowIsSelected)
{
    if (rowIsSelected)
        g.fillAll(Colours::lightblue.withAlpha(0.2f));
    else if (rowNumber % 2)
        g.fillAll(Colours::darkgrey.withAlpha(0.2f));
}

/* Color the cells of the table*/
void MusicLibrary::paintCell(Graphics& g, int rowNumber, int columnId,
    int width, int height, bool rowIsSelected)
{
    if (rowNumber >= filteredTracks.size())
        return;

    size_t trackIndex = filteredTracks[rowNumber];
    if (trackIndex >= tracks.size())
        return;

    g.setColour(rowIsSelected ? Colours::darkblue : Colour(0xFF1E1E1E));

    if (columnId == 1) 
    {
        g.drawText(tracks[trackIndex].getFile().getFileNameWithoutExtension(),
            2, 0, width - 4, height, Justification::centredLeft);
    }
    else if (columnId == 2) 
    {
        g.drawText(tracks[trackIndex].getDuration(),
            2, 0, width - 4, height, Justification::centred);
    }
}

