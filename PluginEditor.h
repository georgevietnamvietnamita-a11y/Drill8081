#pragma once
#include <array>
#include "PluginProcessor.h"

// Aspecto de las perillas: negras con arco rojo
class RedKnobs : public juce::LookAndFeel_V4
{
public:
    RedKnobs();
    void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height,
                           float position, float startAngle, float endAngle,
                           juce::Slider&) override;
};

// La ventana del plugin. Sigue siendo provisional hasta la etapa 6.
class Drill808Editor : public juce::AudioProcessorEditor
{
public:
    explicit Drill808Editor (Drill808Processor&);
    ~Drill808Editor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    static constexpr int numKnobs = 8;

    RedKnobs look;
    std::array<juce::Slider, numKnobs> knobs;
    std::array<juce::Label, numKnobs> labels;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, numKnobs> links;
    juce::TextButton noteButton { "PROBAR 808" }, slideButton { "PROBAR SLIDE" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Drill808Editor)
};
