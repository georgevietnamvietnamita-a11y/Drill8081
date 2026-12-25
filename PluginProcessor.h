#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <atomic>
#include "Engine808.h"

// El "cerebro" del plugin: aquí se genera el sonido.
class Drill808Processor : public juce::AudioProcessor
{
public:
    Drill808Processor();

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using juce::AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override                        { return true; }

    const juce::String getName() const override            { return "Drill808"; }
    bool acceptsMidi() const override                      { return true; }
    bool producesMidi() const override                     { return false; }
    double getTailLengthSeconds() const override           { return 0.5; }

    int getNumPrograms() override                          { return 1; }
    int getCurrentProgram() override                       { return 0; }
    void setCurrentProgram (int) override                  {}
    const juce::String getProgramName (int) override       { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    // FL Studio guarda y recupera aquí las perillas con tu proyecto
    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    // Botones PROBAR: 1 = una nota, 2 = slide
    void triggerTest (int type)                            { testRequested = type; }

    juce::AudioProcessorValueTreeState parameters;

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    void updateSettings();
    void handleMidi (const juce::MidiMessage&);
    void render (juce::AudioBuffer<float>&, int start, int end);
    void advanceTest();

    Engine808 engine;
    std::atomic<int> testRequested { 0 };
    double rate = 44100.0;
    int testType = 0;
    long testPosition = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Drill808Processor)
};
