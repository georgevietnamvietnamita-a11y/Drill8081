#include "PluginEditor.h"

namespace
{
    const juce::Colour background { 0xff0b0809 };
    const juce::Colour red        { 0xffe8101f };
    const char* const ids[]   { "sub", "punch", "glide", "decay", "tone", "drive", "pitch", "volume" };
    const char* const names[] { "SUB", "PUNCH", "GLIDE", "DECAY", "TONE", "DRIVE", "PITCH", "VOLUME" };
}

RedKnobs::RedKnobs()
{
    setColour (juce::Slider::textBoxTextColourId, juce::Colours::lightgrey);
    setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour (juce::Label::textColourId, juce::Colours::white);
    setColour (juce::TextButton::buttonColourId, red);
    setColour (juce::TextButton::textColourOffId, juce::Colours::white);
}

void RedKnobs::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                 float position, float startAngle, float endAngle, juce::Slider&)
{
    const auto area = juce::Rectangle<int> (x, y, width, height).toFloat().reduced (8.0f);
    const float radius = juce::jmin (area.getWidth(), area.getHeight()) / 2.0f;
    const auto centre = area.getCentre();
    const float angle = startAngle + position * (endAngle - startAngle);

    g.setColour (juce::Colour (0xff1c1718));
    g.fillEllipse (centre.x - radius + 6, centre.y - radius + 6, radius * 2 - 12, radius * 2 - 12);

    auto arc = [&] (float from, float to, juce::Colour colour)
    {
        juce::Path path;
        path.addCentredArc (centre.x, centre.y, radius, radius, 0.0f, from, to, true);
        g.setColour (colour);
        g.strokePath (path, juce::PathStrokeType (5.0f));
    };

    arc (startAngle, endAngle, juce::Colour (0xff33161a));
    arc (startAngle, angle, red);

    g.setColour (juce::Colours::white);
    g.drawLine ({ centre.getPointOnCircumference (radius * 0.25f, angle),
                  centre.getPointOnCircumference (radius * 0.7f, angle) }, 2.5f);
}

Drill808Editor::Drill808Editor (Drill808Processor& p)
    : AudioProcessorEditor (p)
{
    setLookAndFeel (&look);

    for (size_t i = 0; i < (size_t) numKnobs; ++i)
    {
        knobs[i].setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        knobs[i].setTextBoxStyle (juce::Slider::TextBoxBelow, false, 90, 22);
        addAndMakeVisible (knobs[i]);

        labels[i].setText (names[i], juce::dontSendNotification);
        labels[i].setJustificationType (juce::Justification::centred);
        addAndMakeVisible (labels[i]);

        links[i] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
            p.parameters, ids[i], knobs[i]);
        knobs[i].setTextValueSuffix (" " + p.parameters.getParameter (ids[i])->getLabel());
        knobs[i].updateText();
    }

    noteButton.onClick  = [&p] { p.triggerTest (1); };
    slideButton.onClick = [&p] { p.triggerTest (2); };
    addAndMakeVisible (noteButton);
    addAndMakeVisible (slideButton);

    setSize (1009, 568);
}

Drill808Editor::~Drill808Editor()
{
    setLookAndFeel (nullptr);
}

void Drill808Editor::paint (juce::Graphics& g)
{
    g.fillAll (background);
    g.setColour (red);
    g.drawRoundedRectangle (getLocalBounds().toFloat().reduced (8.0f), 8.0f, 1.5f);
    g.drawRoundedRectangle (24.0f, 190.0f, (float) getWidth() - 48.0f, 210.0f, 8.0f, 1.0f);

    g.setFont (juce::Font (juce::FontOptions (72.0f, juce::Font::bold | juce::Font::italic)));
    g.drawText ("Drill808", 40, 40, 500, 80, juce::Justification::left);
    g.setFont (juce::Font (juce::FontOptions (20.0f, juce::Font::bold)));
    g.drawText ("808 SOUND ENGINE", 44, 202, 300, 24, juce::Justification::left);

    g.setColour (juce::Colours::lightgrey);
    g.setFont (juce::Font (juce::FontOptions (18.0f)));
    g.drawText ("P A T T E R N   G E N E R A T O R", 48, 122, 500, 24, juce::Justification::left);

    g.setColour (red);
    g.setFont (juce::Font (juce::FontOptions (36.0f, juce::Font::italic)));
    g.drawText ("y1had", getWidth() - 200, 40, 160, 44, juce::Justification::right);
}

void Drill808Editor::resized()
{
    const int width = (getWidth() - 64) / numKnobs;

    for (int i = 0; i < numKnobs; ++i)
    {
        const auto k = (size_t) i;
        labels[k].setBounds (32 + i * width, 240, width, 22);
        knobs[k].setBounds (32 + i * width, 262, width, 120);
    }

    noteButton.setBounds (getWidth() / 2 - 250, 440, 240, 60);
    slideButton.setBounds (getWidth() / 2 + 10, 440, 240, 60);
}
