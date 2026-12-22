#pragma once
#include "RigProcessor.h"

class RigLookAndFeel : public juce::LookAndFeel_V4
{
public:
    RigLookAndFeel();
    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float pos, float start, float end, juce::Slider&) override;
    void drawLinearSlider (juce::Graphics&, int x, int y, int w, int h, float pos, float minPos, float maxPos, juce::Slider::SliderStyle, juce::Slider&) override;
    void drawToggleButton (juce::Graphics&, juce::ToggleButton&, bool highlighted, bool down) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool highlighted, bool down) override;
    juce::Font getComboBoxFont (juce::ComboBox&) override;
};

class RigEditor : public juce::AudioProcessorEditor, public juce::Timer
{
public:
    explicit RigEditor (RigProcessor&);
    ~RigEditor() override;
    void paint (juce::Graphics&) override;
    void resized() override;
    void timerCallback() override;

private:
    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAtt  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using ButtonAtt = juce::AudioProcessorValueTreeState::ButtonAttachment;

    struct Knob  { juce::Slider slider; juce::Label label; std::unique_ptr<SliderAtt> att; };
    struct Combo { juce::ComboBox box; juce::Label label; std::unique_ptr<ComboAtt> att; };
    struct Sw    { juce::ToggleButton btn; std::unique_ptr<ButtonAtt> att; };
    struct Place { int param; float x, y, w; };
    struct Pedal
    {
        juce::String title; juce::Rectangle<float> rect;      // coordinate base
        juce::Colour body, text, accent, knobBody;
        std::vector<Place> knobs, combos, switches;
    };

    void pickIR (int which);
    void drawPedal (juce::Graphics&, const Pedal&, float s);
    void drawCables (juce::Graphics&, float s);
    void drawLeds (juce::Graphics&, juce::Rectangle<float> r, float value01, int n, juce::Colour c, bool horizontal);

    RigProcessor& proc;
    RigLookAndFeel lnf;
    std::array<std::unique_ptr<Knob>, rig::kNumParams> knobs;
    std::array<std::unique_ptr<Combo>, rig::kNumParams> combos;
    std::array<std::unique_ptr<Sw>, rig::kNumParams> sws;
    juce::TextButton irBtn[2];
    std::unique_ptr<juce::FileChooser> chooser;
    std::vector<Pedal> pedals;
    juce::Image logo;
    juce::Rectangle<float> mixerRect;
    float mB = 0, mR = 0, mY = 0, mBus = 0;
    float s = 1.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RigEditor)
};
