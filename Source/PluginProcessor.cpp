#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

DeltaMelodyEngineAudioProcessor::DeltaMelodyEngineAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
    synth.addSound(new DeltaSound());
    for (int i = 0; i < 8; ++i) synth.addVoice(new DeltaVoice());
}

void DeltaMelodyEngineAudioProcessor::prepareToPlay(double sampleRate, int)
{
    sampleRateHz = sampleRate;
    synth.setCurrentPlaybackSampleRate(sampleRate);
    absoluteBeat = 0.0;
}

void DeltaMelodyEngineAudioProcessor::DeltaVoice::startNote(int midiNoteNumber, float velocity,
                                                             juce::SynthesiserSound*, int)
{
    const auto hz = juce::MidiMessage::getMidiNoteInHertz(midiNoteNumber);
    phaseIncrement = juce::MathConstants<double>::twoPi * hz / getSampleRate();
    level = velocity * 0.18f;
    envelope = 0.0f;
    releasing = false;
}

void DeltaMelodyEngineAudioProcessor::DeltaVoice::stopNote(float, bool allowTailOff)
{
    if (allowTailOff) releasing = true;
    else { clearCurrentNote(); envelope = 0.0f; }
}

void DeltaMelodyEngineAudioProcessor::DeltaVoice::renderNextBlock(juce::AudioBuffer<float>& output,
                                                                   int startSample, int numSamples)
{
    if (!isVoiceActive()) return;
    for (int i = 0; i < numSamples; ++i)
    {
        if (releasing) envelope *= 0.9992f;
        else envelope = juce::jmin(1.0f, envelope + 0.004f);

        if (envelope < 0.0005f && releasing) { clearCurrentNote(); break; }

        // Original hybrid-free synth voice: sine + a little triangle-like harmonic.
        const float fundamental = static_cast<float>(std::sin(phase));
        const float harmonic = static_cast<float>(std::sin(phase * 2.0) * 0.22);
        const float sample = (fundamental + harmonic) * level * envelope;
        phase += phaseIncrement;
        if (phase > juce::MathConstants<double>::twoPi) phase -= juce::MathConstants<double>::twoPi;

        for (int ch = 0; ch < output.getNumChannels(); ++ch)
            output.addSample(ch, startSample + i, sample);
    }
}

void DeltaMelodyEngineAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
    const int samples = buffer.getNumSamples();
    const double beatsPerSecond = bpm.load() / 60.0;
    const double beatsPerSample = beatsPerSecond / sampleRateHz;
    const double blockStartBeat = absoluteBeat;
    const double blockEndBeat = blockStartBeat + samples * beatsPerSample;
    constexpr double loopBeats = 16.0; // four bars in 4/4

    {
        const juce::ScopedLock lock(notesLock);
        for (const auto& n : notes)
        {
            for (double loopStart = std::floor(blockStartBeat / loopBeats) * loopBeats;
                 loopStart <= blockEndBeat; loopStart += loopBeats)
            {
                const double onBeat = loopStart + n.beat;
                const double offBeat = onBeat + n.length;
                if (onBeat >= blockStartBeat && onBeat < blockEndBeat)
                {
                    const int pos = juce::jlimit(0, samples - 1,
                        static_cast<int>((onBeat - blockStartBeat) / beatsPerSample));
                    midi.addEvent(juce::MidiMessage::noteOn(1, n.note, n.velocity), pos);
                }
                if (offBeat >= blockStartBeat && offBeat < blockEndBeat)
                {
                    const int pos = juce::jlimit(0, samples - 1,
                        static_cast<int>((offBeat - blockStartBeat) / beatsPerSample));
                    midi.addEvent(juce::MidiMessage::noteOff(1, n.note), pos);
                }
            }
        }
    }

    synth.renderNextBlock(buffer, midi, 0, samples);
    absoluteBeat = blockEndBeat;
    if (absoluteBeat > 1000000.0) absoluteBeat = std::fmod(absoluteBeat, loopBeats);
}

void DeltaMelodyEngineAudioProcessor::generateMelody(int genre, int root, int scale, int tempo, int complexity)
{
    static const int major[]       = {0,2,4,5,7,9,11};
    static const int minor[]       = {0,2,3,5,7,8,10};
    static const int harmonic[]    = {0,2,3,5,7,8,11};
    static const int pentMinor[]   = {0,3,5,7,10};
    static const int dorian[]      = {0,2,3,5,7,9,10};
    static const int phrygian[]    = {0,1,3,5,7,8,10};
    static const int lydian[]      = {0,2,4,6,7,9,11};
    static const int wholeTone[]   = {0,2,4,6,8,10};
    const int* sets[] = {major, minor, harmonic, pentMinor, dorian, phrygian, lydian, wholeTone};
    const int sizes[] = {7,7,7,5,7,7,7,6};
    scale = juce::jlimit(0, 7, scale);
    root = juce::jlimit(0, 11, root);
    tempo = juce::jlimit(50, 200, tempo);
    bpm.store(tempo);

    juce::Random random;
    random.setSeedRandomly();
    std::vector<NoteEvent> fresh;
    const int steps = 16;
    const double stepBeat = 1.0;
    const int count = juce::jlimit(5, 16, 7 + complexity);

    // Genre changes note density, register and rhythmic character.
    const int octave = (genre == 1 ? 60 : genre == 2 ? 64 : 67);
    for (int i = 0; i < count; ++i)
    {
        int step = i;
        if (genre == 0) step = i * 2;                       // Trap: spacious
        else if (genre == 1) step = i + (i % 3 == 2 ? 1 : 0); // Drill: syncopated
        else if (genre == 2) step = i + (i % 2);            // Reggaeton: bounce
        else step = i;                                      // Hip-hop
        step %= steps;

        const int degree = random.nextInt(sizes[scale]);
        int note = octave + root + sets[scale][degree];
        if (random.nextFloat() > 0.72f) note += 12;
        const double length = (genre == 1 ? 0.45 : genre == 2 ? 0.65 : 0.8);
        const float velocity = 0.62f + random.nextFloat() * 0.32f;
        fresh.push_back({ step * stepBeat, length, note, velocity });
    }

    // A low octave root accent gives the pattern a tonal anchor.
    fresh.push_back({0.0, 1.5, 48 + root, 0.72f});
    {
        const juce::ScopedLock lock(notesLock);
        notes = std::move(fresh);
    }
    status = "NEW MELODY GENERATED";
}

void DeltaMelodyEngineAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    juce::MemoryOutputStream stream(destData, true);
    stream.writeInt(bpm.load());
}

void DeltaMelodyEngineAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    if (sizeInBytes >= 4)
        bpm.store(juce::jlimit(50, 200, juce::MemoryInputStream(data, static_cast<size_t>(sizeInBytes), false).readInt()));
}

juce::AudioProcessorEditor* DeltaMelodyEngineAudioProcessor::createEditor()
{
    return new DeltaMelodyEngineAudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new DeltaMelodyEngineAudioProcessor();
}
