#pragma once
#include <JuceHeader.h>
#include <vector>

class DeltaMelodyEngineAudioProcessor : public juce::AudioProcessor
{
public:
    struct NoteEvent { double beat; double length; int note; float velocity; };

    DeltaMelodyEngineAudioProcessor();
    ~DeltaMelodyEngineAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "DELTA MELODY ENGINE"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return true; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 2.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    void generateMelody(int genre, int root, int scale, int bpm, int complexity);
    void setBpm(int value) { bpm.store(juce::jlimit(50, 200, value)); }
    int getBpm() const { return bpm.load(); }
    juce::String getLastStatus() const { return status; }
    int getMelodyNoteCount() const { return static_cast<int>(notes.size()); }

private:
    class DeltaSound : public juce::SynthesiserSound {
    public:
        bool appliesToNote(int) override { return true; }
        bool appliesToChannel(int) override { return true; }
    };

    class DeltaVoice : public juce::SynthesiserVoice {
    public:
        bool canPlaySound(juce::SynthesiserSound* s) override { return dynamic_cast<DeltaSound*>(s) != nullptr; }
        void startNote(int midiNoteNumber, float velocity, juce::SynthesiserSound*, int) override;
        void stopNote(float, bool allowTailOff) override;
        void pitchWheelMoved(int) override {}
        void controllerMoved(int, int) override {}
        void renderNextBlock(juce::AudioBuffer<float>&, int startSample, int numSamples) override;
    private:
        double phase = 0.0, phaseIncrement = 0.0;
        float level = 0.0f;
        float envelope = 0.0f;
        bool releasing = false;
    };

    juce::Synthesiser synth;
    std::vector<NoteEvent> notes;
    juce::CriticalSection notesLock;
    std::atomic<int> bpm { 140 };
    double sampleRateHz = 44100.0;
    double absoluteBeat = 0.0;
    juce::String status { "READY — PRESS GENERATE" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DeltaMelodyEngineAudioProcessor)
};
