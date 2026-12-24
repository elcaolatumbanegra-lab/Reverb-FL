#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Presets.h"
using namespace juce;

static AudioProcessorValueTreeState::ParameterLayout layout() {
    AudioProcessorValueTreeState::ParameterLayout l;
    const char* names[9] = { "Mix","Decay","Pre Delay","Damping","High Cut","Low Cut","Size","Width","Gate" };
    const float lo[9] = { 0,0.2f,0,0,1000,20,0.3f,0,0 }, hi[9] = { 100,20,200,100,20000,1000,2,150,500 };
    for (int i = 0; i < 9; ++i) {
        NormalisableRange<float> r (lo[i], hi[i]);
        if (i == 1 || i == 4 || i == 5) r.setSkewForCentre (std::sqrt (lo[i] * hi[i]));
        auto text = [i] (float v, int) -> String {
            if (i == 1) return String (v, 1) + " s";
            if (i == 2 || i == 8) return String (roundToInt (v)) + " ms";
            if (i == 4) return String (v / 1000.0f, 1) + " kHz";
            if (i == 5) return String (roundToInt (v)) + " Hz";
            if (i == 6) return String (v, 2);
            return String (roundToInt (v)) + "%";
        };
        l.add (std::make_unique<AudioParameterFloat> (ParameterID { paramIds[i], 1 }, names[i], r, factory[0].v[i],
               AudioParameterFloatAttributes().withStringFromValueFunction (text)));
    }
    return l;
}
ReverbProcessor::ReverbProcessor()
    : AudioProcessor (BusesProperties().withInput ("Input", AudioChannelSet::stereo(), true)
                                       .withOutput ("Output", AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "ReverbFL", layout()) {}

ReverbParams ReverbProcessor::read() const {
    auto g = [this] (int i) { return apvts.getRawParameterValue (paramIds[i])->load(); };
    return { g(0), g(1), g(2), g(3), g(4), g(5), g(6), g(7), g(8) };
}
void ReverbProcessor::prepareToPlay (double sr, int bs) { engine.prepare (sr, bs, read()); }
bool ReverbProcessor::isBusesLayoutSupported (const BusesLayout& b) const {
    const auto in = b.getMainInputChannelSet(), out = b.getMainOutputChannelSet();
    const auto m = AudioChannelSet::mono(), s = AudioChannelSet::stereo();
    return (in == m && (out == m || out == s)) || (in == s && out == s);
}
void ReverbProcessor::processBlock (AudioBuffer<float>& b, MidiBuffer&) {
    ScopedNoDenormals noDenormals;
    if (getTotalNumInputChannels() == 1 && b.getNumChannels() > 1) b.copyFrom (1, 0, b, 0, 0, b.getNumSamples());
    engine.set (read());
    engine.process (b.getWritePointer (0), b.getNumChannels() > 1 ? b.getWritePointer (1) : nullptr, b.getNumSamples());
}
File ReverbProcessor::presetFolder() {
    return File::getSpecialLocation (File::userApplicationDataDirectory).getChildFile ("ReverbFL/Presets");
}
StringArray ReverbProcessor::presetNames() const {
    StringArray n;
    for (auto& p : factory) n.add (p.name);
    auto files = presetFolder().findChildFiles (File::findFiles, false, "*.rvfl");
    files.sort();
    for (auto& f : files) n.addIfNotAlreadyThere (f.getFileNameWithoutExtension());
    return n;
}
void ReverbProcessor::loadPreset (const String& name) {
    auto apply = [this] (const char* id, float v) {
        auto* p = apvts.getParameter (id);
        p->beginChangeGesture(); p->setValueNotifyingHost (p->convertTo0to1 (v)); p->endChangeGesture();
    };
    bool found = false;
    for (auto& p : factory)
        if (name == p.name) { for (int i = 0; i < 9; ++i) apply (paramIds[i], p.v[i]); found = true; }
    if (! found)
        if (auto xml = parseXML (presetFolder().getChildFile (name + ".rvfl"))) {
            for (int i = 0; i < 9; ++i)
                if (xml->hasAttribute (paramIds[i])) apply (paramIds[i], (float) xml->getDoubleAttribute (paramIds[i]));
            found = true;
        }
    if (found) apvts.state.setProperty ("preset", name, nullptr);
}
bool ReverbProcessor::savePreset (const String& raw) {
    const auto name = File::createLegalFileName (raw.trim());
    if (name.isEmpty()) return false;
    for (auto& p : factory) if (name.equalsIgnoreCase (p.name)) return false;
    XmlElement x ("preset");
    for (auto* id : paramIds) x.setAttribute (id, (double) apvts.getRawParameterValue (id)->load());
    if (presetFolder().createDirectory().failed() || ! x.writeTo (presetFolder().getChildFile (name + ".rvfl"))) return false;
    apvts.state.setProperty ("preset", name, nullptr);
    return true;
}
void ReverbProcessor::getStateInformation (MemoryBlock& d) {
    if (auto x = apvts.copyState().createXml()) copyXmlToBinary (*x, d);
}
void ReverbProcessor::setStateInformation (const void* d, int n) {
    if (auto x = getXmlFromBinary (d, n))
        if (x->hasTagName (apvts.state.getType())) apvts.replaceState (ValueTree::fromXml (*x));
}
AudioProcessorEditor* ReverbProcessor::createEditor() { return new ReverbEditor (*this); }
AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new ReverbProcessor(); }
