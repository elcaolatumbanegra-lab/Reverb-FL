#include "PluginProcessor.h"
#include "Presets.h"
#include <iostream>
int main() {
    juce::ScopedJuceInitialiser_GUI init;
    int fails = 0;
    for (double sr : { 44100.0, 48000.0, 96000.0 })
        for (auto& pr : factory)
            for (int ch : { 1, 2 }) {
                ReverbProcessor p;
                auto set = ch == 1 ? juce::AudioChannelSet::mono() : juce::AudioChannelSet::stereo();
                juce::AudioProcessor::BusesLayout l; l.inputBuses.add (set); l.outputBuses.add (set);
                if (! p.setBusesLayout (l)) ++fails;
                p.loadPreset (pr.name); p.prepareToPlay (sr, 512);
                juce::AudioBuffer<float> b (ch, 512); juce::MidiBuffer m; juce::Random rnd (1);
                float peak = 0, early = 0, late = 0; const int blocks = (int) (sr * 6 / 512);
                for (int k = 0; k < blocks; ++k) {
                    b.clear();
                    if (k < 20) for (int c = 0; c < ch; ++c) for (int i = 0; i < 512; ++i) b.setSample (c, i, rnd.nextFloat() - 0.5f);
                    p.processBlock (b, m);
                    const float mg = b.getMagnitude (0, 512);
                    if (! std::isfinite (mg)) ++fails;
                    peak = juce::jmax (peak, mg);
                    if (k >= 20 && k < 40) early = juce::jmax (early, mg);
                    if (k > blocks - 20) late = juce::jmax (late, mg);
                }
                if (peak > 1.0f || early <= 0 || late >= early) ++fails;
                if (sr == 48000 && ch == 2) std::cout << pr.name << " pico=" << peak << " cola=" << early << " final=" << late << "\n";
            }
    ReverbProcessor a, c; a.loadPreset ("Church"); juce::MemoryBlock s; a.getStateInformation (s); c.setStateInformation (s.getData(), (int) s.getSize());
    if (c.currentPreset() != "Church" || std::abs (c.apvts.getRawParameterValue ("decay")->load() - 6.0f) > 0.01f) ++fails;
    if (! a.savePreset ("zz test")) ++fails; c.loadPreset ("zz test"); if (c.currentPreset() != "zz test") ++fails;
    ReverbProcessor::presetFolder().getChildFile ("zz test.rvfl").deleteFile();
    ReverbProcessor u; std::unique_ptr<juce::AudioProcessorEditor> e (u.createEditor()); e->setSize (1536, 1024);
    auto img = e->createComponentSnapshot (e->getLocalBounds());
    juce::File out ("/home/claude/ui.png"); out.deleteFile(); juce::FileOutputStream os (out); juce::PNGImageFormat().writeImageToStream (img, os);
    std::cout << "FALLOS: " << fails << "\n"; return fails != 0;
}
