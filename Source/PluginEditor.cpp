#include "PluginEditor.h"
#include "Presets.h"
using namespace juce;
using R = Rectangle<float>;
static const Colour violet (0xff8b12ff), lilac (0xffd18cff), white (0xfff2eefa);
static const float cx[6] = { 198, 1081, 247, 517, 782, 1046 }, cy[6] = { 413, 413, 732, 732, 732, 732 };
static const float rad[6] = { 105, 102, 79, 79, 79, 79 };
static const char* const titles[6] = { "Mix", "Decay", "Pre Delay", "Damping", "High Cut", "Low Cut" };

static void glow (Graphics& g, const Path& p, float w = 3.0f) {
    for (int i = 5; i > 0; --i) { g.setColour (violet.withAlpha (0.07f)); g.strokePath (p, PathStrokeType (w + (float) i * 4.0f)); }
    g.setColour (violet.brighter (0.2f)); g.strokePath (p, PathStrokeType (w));
}
static void box (Graphics& g, R r, float round, Colour fill, float line = 2.0f) {
    g.setColour (fill); g.fillRoundedRectangle (r, round);
    g.setColour (violet.withAlpha (0.55f)); g.drawRoundedRectangle (r, round, line);
}
static void text (Graphics& g, const String& s, float x, float y, float w, float h, float size,
                  Colour c = white, Justification j = Justification::centred, int style = Font::plain) {
    g.setColour (c); g.setFont (Font (FontOptions (size, style)));
    g.drawText (s, R (x, y, w, h), j, false);
}
static void wave (Graphics& g, float x, float y, float s) {
    const float h[9] = { 12, 36, 78, 110, 92, 66, 38, 14, 10 };
    for (int i = 0; i < 9; ++i) {
        const R bar (x + (float) i * 15.0f * s, y - h[i] * s / 2, 10.0f * s, h[i] * s);
        g.setColour (violet.withAlpha (0.25f)); g.fillRoundedRectangle (bar.expanded (3.0f * s), 8.0f * s);
        g.setColour (Colour (0xffa640ff)); g.fillRoundedRectangle (bar, 5.0f * s);
    }
}
static void room (Graphics& g) {
    const R r (346, 239, 593, 316);
    Graphics::ScopedSaveState save (g);
    Path clip; clip.addRoundedRectangle (r, 30); g.reduceClipRegion (clip);
    g.setGradientFill (ColourGradient (Colour (0xff4a10b8), 643, 385, Colour (0xff0b0320), 346, 239, true)); g.fillRect (r);
    g.setColour (Colour (0xff09021c)); g.fillRect (R (346, 472, 593, 83));
    g.setColour (violet.withAlpha (0.35f));
    for (float x : { 346.f, 420.f, 500.f, 560.f, 726.f, 786.f, 866.f, 939.f }) g.drawLine (643, 405, x, 555, 1.5f);
    g.drawRect (R (610, 351, 66, 64), 1.5f);
    // paneles de luz en perspectiva: x1, x2, arriba1, arriba2, abajo1, abajo2
    const float p[5][6] = { {468,512,270,299,453,441}, {544,564,324,336,434,429}, {581,588,348,352,423,421}, {608,614,350,351,416,416}, {0,0,0,0,0,0} };
    for (int i = 0; i < 4; ++i)
        for (int side = 0; side < 2; ++side) {
            auto mx = [side] (float x) { return side ? 1287.0f - x : x; };
            Path q; q.startNewSubPath (mx (p[i][0]), p[i][2]); q.lineTo (mx (p[i][1]), p[i][3]);
            q.lineTo (mx (p[i][1]), p[i][5]); q.lineTo (mx (p[i][0]), p[i][4]); q.closeSubPath();
            g.setGradientFill (ColourGradient (violet.withAlpha (0.45f), 0, p[i][2], lilac.withAlpha (0.8f), 0, p[i][4], false));
            g.fillPath (q); glow (g, q, 2.0f);
            const float x = jmin (mx (p[i][0]), mx (p[i][1])), w = std::abs (p[i][1] - p[i][0]);
            g.setGradientFill (ColourGradient (violet.withAlpha (0.6f), 0, p[i][4], violet.withAlpha (0.0f), 0, p[i][4] + 80, false));
            g.fillRect (R (x, p[i][4] + 3, w, 80));
        }
}
KnobLook::KnobLook() { setColour (AlertWindow::backgroundColourId, Colour (0xff1b0d38)); setColour (PopupMenu::backgroundColourId, Colour (0xff1b0d38));
    setColour (PopupMenu::highlightedBackgroundColourId, violet); setColour (TextButton::buttonColourId, Colour (0xff3a1a70)); }
void KnobLook::drawRotarySlider (Graphics& g, int x, int y, int w, int h, float pos, float a0, float a1, Slider&) {
    const float c = (float) x + (float) w / 2, d = (float) y + (float) h / 2, r = (float) jmin (w, h) / 2 - 8;
    auto circle = [&] (float k) { return R (c - r * k, d - r * k, r * k * 2, r * k * 2); };
    g.setColour (Colour (0xff0d0620)); g.fillEllipse (circle (1.0f));
    g.setColour (violet.withAlpha (0.45f)); g.drawEllipse (circle (1.0f), 2);
    Path track; track.addCentredArc (c, d, r * 0.87f, r * 0.87f, 0, a0, a1, true);
    g.setColour (violet.withAlpha (0.75f)); g.strokePath (track, PathStrokeType (r * 0.09f));
    const float a = a0 + pos * (a1 - a0);
    Path lit; lit.addCentredArc (c, d, r * 0.87f, r * 0.87f, 0, a0, a, true);
    glow (g, lit, r * 0.06f); g.setColour (lilac); g.strokePath (lit, PathStrokeType (r * 0.06f));
    g.setColour (Colours::black.withAlpha (0.6f)); g.fillEllipse (circle (0.73f).translated (0, 7));
    g.setGradientFill (ColourGradient (Colour (0xff77708c), c - r * 0.3f, d - r * 0.6f, Colour (0xff171020), c + r * 0.3f, d + r * 0.6f, false));
    g.fillEllipse (circle (0.71f));
    g.setGradientFill (ColourGradient (Colour (0xff4a425c), c, d - r * 0.6f, Colour (0xff231b33), c, d + r * 0.6f, false));
    g.fillEllipse (circle (0.64f));
    for (float k = 0.1f; k < 0.64f; k += 0.035f) { g.setColour (Colours::white.withAlpha (0.025f)); g.drawEllipse (circle (k), 0.8f); }
    g.setColour (Colours::white);
    g.drawLine (c + std::sin (a) * r * 0.36f, d - std::cos (a) * r * 0.36f, c + std::sin (a) * r * 0.66f, d - std::cos (a) * r * 0.66f, r * 0.06f);
}
Panel::Panel (ReverbProcessor& p) : proc (p) {
    setLookAndFeel (&look);
    for (int i = 0; i < 6; ++i) {
        auto& k = knobs[i];
        k.setSliderStyle (Slider::RotaryHorizontalVerticalDrag);
        k.setTextBoxStyle (Slider::NoTextBox, true, 0, 0);
        k.setRotaryParameters (MathConstants<float>::pi * 1.25f, MathConstants<float>::pi * 2.75f, true);
        k.setBounds (R (cx[i] - rad[i], cy[i] - rad[i], rad[i] * 2, rad[i] * 2).toNearestInt());
        addAndMakeVisible (k);
        att[i] = std::make_unique<AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, paramIds[i], k);
        k.setDoubleClickReturnValue (true, factory[0].v[i]);
        k.onValueChange = [this] { repaint(); };
    }
    names = proc.presetNames(); shown = proc.currentPreset();
    startTimerHz (10);
}
Panel::~Panel() { dialog.reset(); setLookAndFeel (nullptr); }
void Panel::timerCallback() { if (shown != proc.currentPreset()) { shown = proc.currentPreset(); names = proc.presetNames(); repaint(); } }

void Panel::paint (Graphics& g) {
    g.setGradientFill (ColourGradient (Colour (0xff1c0846), 768, 0, Colour (0xff07020f), 768, 1024, false)); g.fillAll();
    Path outer; outer.addRoundedRectangle (R (34, 60, 1468, 882), 34);
    g.setGradientFill (ColourGradient (Colour (0xff221540), 0, 60, Colour (0xff120a26), 0, 942, false)); g.fillPath (outer); glow (g, outer, 2);
    Path in; in.startNewSubPath (42, 260); in.quadraticTo (42, 217, 90, 217); in.lineTo (1450, 227); in.quadraticTo (1496, 227, 1496, 270);
    in.lineTo (1496, 825); in.lineTo (1468, 862); in.lineTo (892, 862); in.lineTo (842, 918); in.lineTo (698, 918);
    in.lineTo (646, 862); in.lineTo (80, 862); in.lineTo (42, 825); in.closeSubPath();
    g.setGradientFill (ColourGradient (Colour (0xff2b1b4e), 640, 420, Colour (0xff160c2e), 40, 900, true)); g.fillPath (in); glow (g, in);
    g.setColour (violet.withAlpha (0.4f)); g.drawLine (42, 208, 1496, 208, 2);

    wave (g, 76, 140, 1.0f);
    {   // logotipo ajustado al ancho de la imagen
        GlyphArrangement a, b;
        const Font f (FontOptions (104.0f, Font::bold | Font::italic));
        a.addLineOfText (f, "Reverb", 0, 0); b.addLineOfText (f, "FL", 0, 0);
        Path pa, pb; a.createPath (pa); b.createPath (pb);
        pa.applyTransform (pa.getTransformToScaleToFit (R (226, 95, 362, 78), false));
        pb.applyTransform (pb.getTransformToScaleToFit (R (622, 97, 118, 76), false));
        g.setGradientFill (ColourGradient (Colours::white, 0, 95, Colour (0xffc9c0dd), 0, 173, false)); g.fillPath (pa);
        g.setGradientFill (ColourGradient (Colour (0xffc04bff), 0, 97, Colour (0xff7508ee), 0, 173, false)); g.fillPath (pb);
    }
    box (g, R (848, 103, 434, 74), 18, Colour (0xff0e0720), 3);
    for (float x : { 855.f, 1218.f }) box (g, R (x, 111, 57, 57), 10, Colour (0xff241545));
    text (g, "<", 855, 108, 57, 57, 46, lilac, Justification::centred, Font::bold);
    text (g, ">", 1218, 108, 57, 57, 46, lilac, Justification::centred, Font::bold);
    text (g, shown, 915, 111, 300, 57, 34);
    for (float x : { 1313.f, 1409.f }) box (g, R (x, 104, 70, 70), 16, Colour (0xff1d1038));
    g.setColour (lilac);
    Path disk; disk.startNewSubPath (1330, 119); disk.lineTo (1357, 119); disk.lineTo (1368, 130); disk.lineTo (1368, 160); disk.lineTo (1330, 160); disk.closeSubPath();
    g.strokePath (disk, PathStrokeType (6)); g.fillRect (R (1339, 119, 18, 13)); g.fillRect (R (1338, 144, 22, 14));
    Path gear; gear.addStar ({ 1444, 139 }, 8, 19, 27, 0.0f); g.strokePath (gear, PathStrokeType (6, PathStrokeType::curved));
    g.drawEllipse (R (1435, 130, 18, 18), 7);

    room (g);
    Path frame; frame.addRoundedRectangle (R (346, 239, 593, 316), 30); glow (g, frame, 2);

    for (int i = 0; i < 6; ++i) {
        const bool big = i < 2;
        text (g, titles[i], cx[i] - 130, big ? (i ? 255.f : 249.f) : 601.f, 260, 50, big ? 38.f : 32.f, white, Justification::centred, Font::bold);
        auto* par = proc.apvts.getParameter (paramIds[i]);
        text (g, par->getCurrentValueAsText(), cx[i] - 110, big ? 512.f : 802.f, 220, 46, big ? 35.f : 31.f);
    }
    box (g, R (1215, 247, 258, 584), 22, Colour (0xff100825), 3);
    text (g, "Presets", 1215, 260, 245, 46, 34, Colour (0xffb334ff), Justification::centred, Font::bold);
    for (int row = 0; row < 10 && scroll + row < names.size(); ++row) {
        const auto& n = names[scroll + row];
        const float y = 328.0f + (float) row * 48.8f;
        const bool sel = n == shown;
        if (sel) { box (g, R (1223, y - 3, 242, 54), 9, violet.withAlpha (0.8f));
                   Path t; t.addTriangle (1430, y + 14, 1446, y + 24, 1430, y + 34); g.setColour (lilac); g.fillPath (t); }
        text (g, n, 1241, y, 190, 48, 29, white, Justification::centredLeft);
    }
    wave (g, 722, 908, 0.72f);
}
void Panel::select (const String& n) {
    proc.loadPreset (n); shown = proc.currentPreset(); names = proc.presetNames();
    const int i = names.indexOf (shown);
    scroll = jlimit (jmax (0, i - 9), jmax (0, i), scroll);
    repaint();
}
void Panel::step (int d) {
    const int n = names.size();
    select (names[(jmax (0, names.indexOf (shown)) + d + n) % n]);
}
void Panel::mouseDown (const MouseEvent& e) {
    const auto p = e.position;
    if (R (855, 111, 57, 57).contains (p)) step (-1);
    else if (R (1218, 111, 57, 57).contains (p)) step (1);
    else if (R (1313, 104, 70, 70).contains (p)) saveDialog();
    else if (R (1409, 104, 70, 70).contains (p)) menu();
    else if (R (1223, 325, 242, 488).contains (p)) {
        const int i = scroll + (int) ((p.y - 325.0f) / 48.8f);
        if (i < names.size()) select (names[i]);
    }
}
void Panel::mouseWheelMove (const MouseEvent& e, const MouseWheelDetails& w) {
    if (R (1215, 247, 258, 584).contains (e.position) && w.deltaY != 0) {
        scroll = jlimit (0, jmax (0, names.size() - 10), scroll + (w.deltaY > 0 ? -1 : 1)); repaint();
    }
}
void Panel::saveDialog() {
    dialog = std::make_unique<AlertWindow> ("Guardar preset", "Nombre del preset:", MessageBoxIconType::NoIcon);
    dialog->setLookAndFeel (&look);
    dialog->addTextEditor ("n", "Mi preset");
    dialog->addButton ("Guardar", 1, KeyPress (KeyPress::returnKey));
    dialog->addButton ("Cancelar", 0, KeyPress (KeyPress::escapeKey));
    getParentComponent()->addAndMakeVisible (*dialog);
    dialog->centreAroundComponent (getParentComponent(), dialog->getWidth(), dialog->getHeight());
    dialog->enterModalState (true, ModalCallbackFunction::create ([safe = SafePointer<Panel> (this)] (int r) {
        if (safe == nullptr || safe->dialog == nullptr) return;
        safe->dialog->setVisible (false);
        if (r != 1) return;
        const auto name = File::createLegalFileName (safe->dialog->getTextEditorContents ("n").trim());
        if (safe->proc.savePreset (name)) safe->select (name);
        else AlertWindow::showMessageBoxAsync (MessageBoxIconType::WarningIcon, "Reverb FL", "No se pudo guardar. Usa un nombre distinto a los de fabrica.");
    }), false);
}
void Panel::menu() {
    PopupMenu m;
    const char* extra[3] = { "Size", "Width", "Gate" };
    const float vals[3][5] = { {0.5f,0.8f,1.0f,1.4f,1.8f}, {0,60,100,125,150}, {0,100,180,300,450} };
    for (int k = 0; k < 3; ++k) {
        PopupMenu s;
        for (float v : vals[k]) {
            auto* par = proc.apvts.getParameter (paramIds[6 + k]);
            s.addItem (par->getText (par->convertTo0to1 (v), 16), [par, v] { par->beginChangeGesture(); par->setValueNotifyingHost (par->convertTo0to1 (v)); par->endChangeGesture(); });
        }
        m.addSubMenu (extra[k], s);
    }
    m.addSeparator();
    for (int pc : { 50, 65, 80, 100 })
        m.addItem ("Ventana " + String (pc) + "%", [safe = SafePointer<Panel> (this), pc] {
            if (safe != nullptr) if (auto* ed = safe->getParentComponent()) ed->setSize (1536 * pc / 100, 1024 * pc / 100); });
    m.addItem ("Abrir carpeta de presets", [] { ReverbProcessor::presetFolder().createDirectory(); ReverbProcessor::presetFolder().revealToUser(); });
    m.showMenuAsync (PopupMenu::Options().withParentComponent (getParentComponent()));
}
ReverbEditor::ReverbEditor (ReverbProcessor& p) : AudioProcessorEditor (p), panel (p) {
    panel.setBounds (0, 0, 1536, 1024);
    addAndMakeVisible (panel);
    setSize (768, 512);
}
void ReverbEditor::resized() { panel.setTransform (AffineTransform::scale ((float) getWidth() / 1536.0f)); }
