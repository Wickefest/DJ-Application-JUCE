/*
==============================================================================

    MusicLibrary.h
    Updated : 23 Feb 2025
    Author : Alexander Chua

==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "DeckGUI.h"
#include <vector>

class MusicLibrary : public Component,
    public TableListBoxModel,
    public Button::Listener,
    public TextEditor::Listener
{
public:
    MusicLibrary(DeckGUI* _deck1, DeckGUI* _deck2);
    ~MusicLibrary() override;

    void paint(Graphics&) override;
    void resized() override;

    int getNumRows() override;
    void paintRowBackground(Graphics&, int rowNumber, int width, int height, bool rowIsSelected) override;
    void paintCell(Graphics&, int rowNumber, int columnId, int width, int height, bool rowIsSelected) override;
    Component* refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected,
        Component* existingComponentToUpdate) override;

    /* implement Button::Listener */
    void buttonClicked(Button* button) override;

    /* implement Text Editor::Listener */
    void textEditorTextChanged(TextEditor&) override;

private:
    /* Manage the loaded music track information*/
    class TrackInfo
    {
    public:
        TrackInfo(const File&_file, const String&_duration)
            :file(_file), duration(_duration){}
        File getFile() const { return file; }
        String getDuration() const { return duration; }

    private:
        File file;
        String duration;
    };

    /* These are the functions for different feature in the music library (ex: load) */
    void loadToPlayer(DeckGUI* deck, int row);
    void removeTrack(int row);
    String formatDuration(double seconds);
    void updateFilteredTracks();
    void addTrack(const File& file);

    /* Shows the table component (ex: track name, search button and addition of music) */
    TableListBox table;
    TextEditor searchBox;
    TextButton addTrackButton{ "+" };

    /* Pointer to manage the file when we add new music to the library */
    std::unique_ptr<FileChooser> fileChooser;

    /* Vector storing the added list of tracks and filtered tracks added to the library */
    std::vector<TrackInfo> tracks;
    std::vector<size_t> filteredTracks;

    DeckGUI* deck1;
    DeckGUI* deck2;

    AudioFormatManager formatManager;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MusicLibrary)
};