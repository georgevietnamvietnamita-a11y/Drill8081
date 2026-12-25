#include "PluginProcessor.h"
#include "PluginEditor.h"

Drill808Processor::Drill808Processor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "DRILL808", createLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout Drill808Processor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    auto add = [&layout] (const char* id, const char* name, float min, float max,
                          float value, float step, const char* unit)
    {
        layout.add (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { id, 1 }, name,
            juce::NormalisableRange<float> (min, max, step), value,
            juce::AudioParameterFloatAttributes().withLabel (unit)));
    };

    add ("sub",    "Sub",    0.0f,   100.0f, 100.0f, 1.0f,  "%");
    add ("punch",  "Punch",  0.0f,   100.0f, 70.0f,  1.0f,  "%");
    add ("glide",  "Glide",  5.0f,   500.0f, 80.0f,  1.0f,  "ms");
    add ("decay",  "Decay",  0.1f,   6.0f,   1.5f,   0.01f, "s");
    add ("tone",   "Tone",   0.0f,   100.0f, 50.0f,  1.0f,  "%");
    add ("drive",  "Drive",  0.0f,   100.0f, 30.0f,  1.0f,  "%");
    add ("pitch",  "Pitch",  -12.0f, 12.0f,  0.0f,   1.0f,  "st");
    add ("volume", "Volume", -36.0f, 0.0f,   -6.0f,  0.1f,  "dB");
    return layout;
}

void Drill808Processor::prepareToPlay (double sampleRate, int)
{
    rate = sampleRate;
    engine.prepare (sampleRate);
    testType = 0;
}

bool Drill808Processor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    return out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo();
}

void Drill808Processor::updateSettings()
{
    auto get = [this] (const char* id) { return parameters.getRawParameterValue (id)->load(); };

    Engine808::Settings s;
    s.sub          = get ("sub") / 100.0f;
    s.punch        = get ("punch") / 100.0f;
    s.tone         = get ("tone") / 100.0f;
    s.drive        = get ("drive") / 100.0f;
    s.glideMs      = get ("glide");
    s.decaySeconds = get ("decay");
    s.pitch        = get ("pitch");
    s.volumeDb     = get ("volume");
    engine.setSettings (s);
}

void Drill808Processor::handleMidi (const juce::MidiMessage& message)
{
    if (message.isNoteOn())
        engine.noteOn (message.getNoteNumber(), message.getFloatVelocity());
    else if (message.isNoteOff())
        engine.noteOff (message.getNoteNumber());
    else if (message.isAllNotesOff() || message.isAllSoundOff())
        engine.allNotesOff();
}

// Toca las notas de los botones PROBAR
void Drill808Processor::advanceTest()
{
    if (testType == 0)
        return;

    const auto at = [this] (double seconds) { return testPosition == (long) (seconds * rate); };

    if (testType == 1)
    {
        if (at (0.0)) engine.noteOn (36, 1.0f);
        if (at (1.2)) { engine.noteOff (36); testType = 0; }
    }
    else
    {
        if (at (0.0)) engine.noteOn (36, 1.0f);
        if (at (0.4)) engine.noteOn (48, 1.0f);   // sube con slide
        if (at (0.8)) engine.noteOff (48);        // baja con slide
        if (at (1.4)) { engine.noteOff (36); testType = 0; }
    }

    ++testPosition;
}

void Drill808Processor::render (juce::AudioBuffer<float>& buffer, int start, int end)
{
    for (int i = start; i < end; ++i)
    {
        advanceTest();
        const float sample = engine.nextSample();

        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
            buffer.setSample (channel, i, sample);
    }
}

void Drill808Processor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
    updateSettings();

    if (const int requested = testRequested.exchange (0))
    {
        engine.allNotesOff();
        testType = requested;
        testPosition = 0;
    }

    // Cada nota MIDI empieza en el momento exacto dentro del bloque
    int position = 0;
    for (const auto metadata : midi)
    {
        const int eventPosition = juce::jlimit (0, buffer.getNumSamples(), metadata.samplePosition);
        render (buffer, position, eventPosition);
        handleMidi (metadata.getMessage());
        position = eventPosition;
    }
    render (buffer, position, buffer.getNumSamples());
}

void Drill808Processor::getStateInformation (juce::MemoryBlock& data)
{
    if (auto xml = parameters.copyState().createXml())
        copyXmlToBinary (*xml, data);
}

void Drill808Processor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (parameters.state.getType()))
            parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessorEditor* Drill808Processor::createEditor()
{
    return new Drill808Editor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new Drill808Processor();
}
