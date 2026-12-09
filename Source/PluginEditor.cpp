#include "PluginEditor.h"

DeltaMelodyEngineAudioProcessorEditor::DeltaMelodyEngineAudioProcessorEditor(DeltaMelodyEngineAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(620, 390);
    title.setText("DELTA MELODY ENGINE", juce::dontSendNotification);
    title.setFont(juce::Font(juce::FontOptions(27.0f, juce::Font::bold)));
    title.setColour(juce::Label::textColourId, juce::Colour(0xfff2f6ff));
    addAndMakeVisible(title);

    subtitle.setText("PROCEDURAL MELODY SYNTH  /  V1.0", juce::dontSendNotification);
    subtitle.setColour(juce::Label::textColourId, juce::Colour(0xff6dbaff));
    addAndMakeVisible(subtitle);

    genre.addItem("TRAP", 1); genre.addItem("DRILL", 2);
    genre.addItem("REGGAETON", 3); genre.addItem("HIP-HOP", 4);
    genre.setSelectedId(1); addAndMakeVisible(genre);

    const char* keys[] = {"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
    for (int i = 0; i < 12; ++i) key.addItem(keys[i], i + 1);
    key.setSelectedId(1); addAndMakeVisible(key);

    scale.addItem("MAJOR",1); scale.addItem("MINOR",2); scale.addItem("HARMONIC MINOR",3);
    scale.addItem("MINOR PENTATONIC",4); scale.addItem("DORIAN",5);
    scale.addItem("PHRYGIAN",6); scale.addItem("LYDIAN",7); scale.addItem("WHOLE TONE",8);
    scale.setSelectedId(2); addAndMakeVisible(scale);

    bpm.setRange(50, 200, 1); bpm.setValue(140);
    bpm.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 22);
    bpm.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    bpm.setTextValueSuffix(" BPM"); addAndMakeVisible(bpm);

    complexity.setRange(0, 9, 1); complexity.setValue(5);
    complexity.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 22);
    complexity.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    complexity.setTextValueSuffix(" DENSITY"); addAndMakeVisible(complexity);

    generate.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff0877c9));
    generate.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    generate.setClickingTogglesState(false);
    generate.onClick = [this] {
        processor.generateMelody(genre.getSelectedId()-1, key.getSelectedId()-1,
                                  scale.getSelectedId()-1, (int)bpm.getValue(),
                                  (int)complexity.getValue());
        status.setText("NEW MELODY GENERATED  •  MIDI OUTPUT ACTIVE", juce::dontSendNotification);
    };
    addAndMakeVisible(generate);

    status.setText("READY — SELECT STYLE AND PRESS GENERATE", juce::dontSendNotification);
    status.setColour(juce::Label::textColourId, juce::Colour(0xff91a9c2));
    addAndMakeVisible(status);
}

void DeltaMelodyEngineAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff0b111b));
    g.setColour(juce::Colour(0xff172638)); g.fillRoundedRectangle(18, 18, 584, 354, 14.0f);
    g.setColour(juce::Colour(0xff0877c9)); g.fillRect(18, 18, 5, 354);
    g.setColour(juce::Colour(0xff263d55)); g.drawRoundedRectangle(28, 104, 564, 242, 10.0f, 1.0f);
    g.setColour(juce::Colour(0xff6dbaff));
    g.setFont(12.0f); g.drawText("SOUND ENGINE: DELTA SYNTH  |  MIDI + AUDIO", 34, 350, 550, 18, juce::Justification::centred);
}

void DeltaMelodyEngineAudioProcessorEditor::resized()
{
    title.setBounds(38, 30, 500, 36);
    subtitle.setBounds(40, 68, 400, 20);
    genre.setBounds(40, 125, 160, 34);
    key.setBounds(220, 125, 100, 34);
    scale.setBounds(340, 125, 220, 34);
    bpm.setBounds(50, 190, 220, 78);
    complexity.setBounds(320, 190, 220, 78);
    generate.setBounds(150, 285, 320, 48);
    status.setBounds(40, 355, 540, 20);
}
