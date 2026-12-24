#pragma once
#include "PluginProcessor.h"

struct KnobLook : juce::LookAndFeel_V4 {
    KnobLook();
    void drawRotarySlider (juce::Graphics&, int, int, int, int, float, float, float, juce::Slider&) override;
};
// Todo se dibuja en las coordenadas de la imagen original (1536 x 1024) y se escala
struct Panel : juce::Component, private juce::Timer {
    explicit Panel (ReverbProcessor&);
    ~Panel() override;
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;
    void timerCallback() override;
    void step (int);
    void select (const juce::String&);
    void saveDialog();
    void menu();
    ReverbProcessor& proc;
    KnobLook look;
    juce::Slider knobs[6];
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> att[6];
    std::unique_ptr<juce::AlertWindow> dialog;
    juce::StringArray names;
    juce::String shown;
    int scroll = 0;
};
class ReverbEditor : public juce::AudioProcessorEditor {
public:
    explicit ReverbEditor (ReverbProcessor&);
    void resized() override;
private:
    Panel panel;
};
