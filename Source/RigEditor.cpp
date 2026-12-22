#include "RigEditor.h"
#include <BinaryData.h>

namespace
{
    const juce::Colour kBlue (0xff2f78ff), kRed (0xffe3202a), kYellow (0xfff2c318);
    juce::Font mkFont (float h, bool bold = false) { return juce::Font (juce::FontOptions (h, bold ? juce::Font::bold : juce::Font::plain)); }
    juce::Colour propColour (const juce::Component& c, const char* name, juce::Colour fallback)
    {
        auto v = c.getProperties()[name];
        return v.isVoid() ? fallback : juce::Colour ((juce::uint32) (juce::int64) v);
    }
    const char* kLabel[rig::kNumParams] = {
        "INPUT", "MASTER", "", "SENS", "RATIO", "ATTACK", "RELEASE", "LEVEL", "", "SHIFT", "MIX",
        "", "LEVEL", "BLEND", "TREBLE", "PRESENCE", "DRIVE", "MID", "BASS", "BASS FREQ", "MID FREQ",
        "", "", "GAIN", "COMP", "BASS", "NOTCH", "MID", "MID FREQ", "TREBLE", "TREBLE FREQ", "DRIVE", "LOW CUT", "TONE", "LEVEL", "BLEND", "MASTER",
        "", "LOW FREQ", "HIGH FREQ", "LOW COMP", "LOW LVL", "MID LVL", "HIGH LVL", "HIGH DRIVE", "MODEL", "MASTER",
        "BLUE CAB", "RED CAB", "YELLOW IN", "", "", "", "", "", "", "", "", "", "", "", "" };
}

//==============================================================================
RigLookAndFeel::RigLookAndFeel()
{
    setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xffd0d0da));
    setColour (juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
    setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour (juce::Label::textColourId, juce::Colour (0xffc9c9d3));
    setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff1c1c23));
    setColour (juce::ComboBox::outlineColourId, juce::Colour (0xff3a3a44));
    setColour (juce::ComboBox::textColourId, juce::Colours::white);
    setColour (juce::ComboBox::arrowColourId, juce::Colour (0xffe3202a));
    setColour (juce::PopupMenu::backgroundColourId, juce::Colour (0xff1c1c23));
    setColour (juce::PopupMenu::textColourId, juce::Colours::white);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, juce::Colour (0xffe3202a));
    setColour (juce::TextButton::buttonColourId, juce::Colour (0xff1c1c23));
    setColour (juce::TextButton::textColourOffId, juce::Colours::white);
}

juce::Font RigLookAndFeel::getComboBoxFont (juce::ComboBox& b) { return mkFont ((float) b.getHeight() * 0.48f, true); }

void RigLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float a0, float a1, juce::Slider& sl)
{
    const auto accent = propColour (sl, "accent", kRed);
    const auto bodyC = propColour (sl, "body", juce::Colour (0xff2b2b33));
    auto r = juce::Rectangle<float> ((float) x, (float) y, (float) w, (float) h).reduced (3.0f);
    const float d = juce::jmin (r.getWidth(), r.getHeight());
    auto c = r.withSizeKeepingCentre (d, d);
    const float th = juce::jmax (2.2f, d * 0.07f);
    auto tr = c.reduced (th * 0.5f);
    juce::Path bg, val;
    bg.addCentredArc (tr.getCentreX(), tr.getCentreY(), tr.getWidth() * 0.5f, tr.getHeight() * 0.5f, 0, a0, a1, true);
    const float ang = a0 + pos * (a1 - a0);
    val.addCentredArc (tr.getCentreX(), tr.getCentreY(), tr.getWidth() * 0.5f, tr.getHeight() * 0.5f, 0, a0, ang, true);
    g.setColour (juce::Colour (0xff23232a));
    g.strokePath (bg, juce::PathStrokeType (th, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.setColour (accent);
    g.strokePath (val, juce::PathStrokeType (th, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    auto body = c.reduced (th * 2.0f);
    g.setGradientFill (juce::ColourGradient (bodyC.brighter (0.25f), body.getX(), body.getY(), bodyC.darker (0.6f), body.getRight(), body.getBottom(), false));
    g.fillEllipse (body);
    g.setColour (bodyC.brighter (0.5f).withAlpha (0.6f));
    g.drawEllipse (body, 1.0f);
    const auto cen = body.getCentre(); const float rad = body.getWidth() * 0.5f;
    const bool light = bodyC.getBrightness() > 0.5f;
    g.setColour (light ? juce::Colour (0xff15151a) : juce::Colours::white);
    g.drawLine (juce::Line<float> (cen.getPointOnCircumference (rad * 0.3f, ang), cen.getPointOnCircumference (rad * 0.9f, ang)), juce::jmax (2.0f, d * 0.05f));
}

void RigLookAndFeel::drawLinearSlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float, float, juce::Slider::SliderStyle, juce::Slider& sl)
{
    const auto accent = propColour (sl, "accent", kRed);
    const float cx = (float) x + (float) w * 0.5f;
    const float tw = juce::jmax (4.0f, (float) w * 0.12f);
    g.setColour (juce::Colour (0xff0a0a0d));
    g.fillRoundedRectangle (cx - tw * 0.5f, (float) y, tw, (float) h, tw * 0.5f);
    g.setColour (accent.withAlpha (0.9f));
    g.fillRoundedRectangle (cx - tw * 0.5f, pos, tw, (float) y + (float) h - pos, tw * 0.5f);
    // tacche
    g.setColour (juce::Colour (0xff3a3a44));
    for (int i = 0; i <= 8; ++i) g.fillRect (cx + tw, (float) y + (float) h * (float) i / 8.0f, (float) w * 0.18f, 1.0f);
    const float tH = juce::jmax (12.0f, (float) w * 0.42f), tW = (float) w * 0.78f;
    juce::Rectangle<float> t (cx - tW * 0.5f, pos - tH * 0.5f, tW, tH);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff6a6a76), t.getX(), t.getY(), juce::Colour (0xff1d1d23), t.getX(), t.getBottom(), false));
    g.fillRoundedRectangle (t, 3.0f);
    g.setColour (juce::Colour (0xff8a8a96)); g.drawRoundedRectangle (t, 3.0f, 1.0f);
    g.setColour (accent); g.fillRect (t.getX() + 4.0f, t.getCentreY() - 1.0f, t.getWidth() - 8.0f, 2.0f);
}

void RigLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& b, bool hl, bool)
{
    const auto style = b.getProperties()["style"].toString();
    const bool on = b.getToggleState();
    const auto accent = propColour (b, "accent", kRed);
    auto r = b.getLocalBounds().toFloat();
    if (style == "foot")
    {
        const float d = juce::jmin (r.getWidth(), r.getHeight() - 14.0f);
        auto c = juce::Rectangle<float> (r.getCentreX() - d * 0.5f, r.getY(), d, d);
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xffd8d8de), c.getX(), c.getY(), juce::Colour (0xff55555e), c.getRight(), c.getBottom(), false));
        g.fillEllipse (c);
        g.setColour (juce::Colour (0xff111114)); g.drawEllipse (c, 1.5f);
        auto inner = c.reduced (d * 0.2f);
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xff9a9aa4), inner.getX(), inner.getY(), juce::Colour (0xff33333a), inner.getRight(), inner.getBottom(), false));
        g.fillEllipse (inner);
        g.setColour (on ? accent : juce::Colour (0xff2a1012));    // LED
        g.fillEllipse (c.getCentreX() - 4.0f, c.getY() - 7.0f, 8.0f, 8.0f);
        if (on) { g.setColour (accent.withAlpha (0.35f)); g.fillEllipse (c.getCentreX() - 8.0f, c.getY() - 11.0f, 16.0f, 16.0f); }
        g.setColour (propColour (b, "text", juce::Colours::white));
        g.setFont (mkFont (10.5f * (float) b.getHeight() / 58.0f, true));
        g.drawText (b.getButtonText(), r.withTop (r.getBottom() - 14.0f), juce::Justification::centred);
        return;
    }
    const bool mini = style == "mini";
    const float rad = r.getHeight() * 0.28f;
    g.setColour (on ? accent : juce::Colour (0xff1c1c23));
    g.fillRoundedRectangle (r.reduced (1.0f), rad);
    g.setColour (on ? accent.brighter (0.3f) : (hl ? juce::Colour (0xff5a5a66) : juce::Colour (0xff33333c)));
    g.drawRoundedRectangle (r.reduced (1.0f), rad, 1.2f);
    g.setColour (on && accent.getBrightness() > 0.7f ? juce::Colour (0xff15151a) : juce::Colours::white);
    g.setFont (mkFont (r.getHeight() * (mini ? 0.55f : 0.42f), true));
    g.drawText (b.getButtonText(), b.getLocalBounds(), juce::Justification::centred);
}

void RigLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& b, const juce::Colour&, bool hl, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced (1.0f);
    g.setColour (down ? kRed : juce::Colour (0xff1c1c23));
    g.fillRoundedRectangle (r, r.getHeight() * 0.25f);
    g.setColour (hl ? juce::Colour (0xff5a5a66) : juce::Colour (0xff33333c));
    g.drawRoundedRectangle (r, r.getHeight() * 0.25f, 1.2f);
}

//==============================================================================
RigEditor::RigEditor (RigProcessor& p) : AudioProcessorEditor (p), proc (p)
{
    using namespace rig;
    setLookAndFeel (&lnf);
    logo = juce::ImageCache::getFromMemory (BinaryData::logo_png, BinaryData::logo_pngSize);

    pedals = {
        { "DRIVER DI",    { 24, 88, 430, 270 }, juce::Colour (0xff17160c), kYellow, kYellow, juce::Colour (0xff2b2a20),
          { {ddLevel, 55, 100, 0}, {ddBlend, 125, 100, 0}, {ddTreble, 195, 100, 0}, {ddPresence, 265, 100, 0}, {ddDrive, 335, 100, 0}, {ddBass, 55, 195, 0}, {ddMid, 125, 195, 0} },
          { {ddBassFreq, 225, 212, 84}, {ddMidFreq, 325, 212, 84} },
          { {ddOn, 394, 30, 0} } },
        { "X-OVER DRIVE", { 468, 88, 418, 270 }, juce::Colour (0xff141418), kRed, kRed, juce::Colour (0xff222228),
          { {xdLowFreq, 150, 100, 0}, {xdHighFreq, 220, 100, 0}, {xdLowComp, 290, 100, 0}, {xdLowLevel, 360, 100, 0},
            {xdMidLevel, 150, 195, 0}, {xdHighLevel, 220, 195, 0}, {xdHighDrive, 290, 195, 0}, {xdMaster, 360, 195, 0} },
          { {xdModel, 62, 218, 84} },
          { {xdOn, 392, 30, 0} } },
        { "DUAL PREAMP",  { 24, 372, 532, 328 }, juce::Colour (0xff101013), juce::Colour (0xff4aa3ff), juce::Colour (0xff4aa3ff), juce::Colour (0xffe6dcc0),
          { {pmGain, 55, 108, 0}, {pmComp, 125, 108, 0}, {pmBass, 195, 108, 0}, {pmNotch, 55, 200, 0}, {pmMid, 125, 200, 0}, {pmTreble, 195, 200, 0},
            {pmDrive, 305, 108, 0}, {pmLowCut, 375, 108, 0}, {pmTone, 445, 108, 0}, {pmDriveLevel, 305, 200, 0}, {pmBlend, 375, 200, 0}, {pmMaster, 445, 200, 0} },
          { {pmMidFreq, 100, 276, 76}, {pmTrebleFreq, 188, 276, 76} },
          { {pmMute, 335, 274, 0}, {pmDriveOn, 425, 274, 0} } },
        { "COMP / PITCH", { 570, 372, 316, 328 }, juce::Colour (0xff18181c), juce::Colour (0xffd0d0da), kRed, juce::Colour (0xff2b2b33),
          { {compSens, 52, 134, 0}, {compRatio, 119, 134, 0}, {compAttack, 186, 134, 0}, {compRelease, 253, 134, 0},
            {compLevel, 52, 224, 0}, {pitchShift, 119, 224, 0}, {pitchMix, 186, 224, 0}, {inGain, 253, 224, 0} },
          {},
          { {compOn, 110, 290, 0}, {pitchOn, 206, 290, 0} } },
    };

    // manopole, combo, interruttori dei pedali
    for (auto& pd : pedals)
    {
        for (auto& k : pd.knobs)
        {
            auto kn = std::make_unique<Knob>();
            kn->slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
            kn->slider.setRotaryParameters (juce::MathConstants<float>::pi * 1.2f, juce::MathConstants<float>::pi * 2.8f, true);
            kn->slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 64, 14);
            kn->slider.setTextBoxIsEditable (true);
            kn->slider.setDoubleClickReturnValue (true, kDefs[k.param].def);
            kn->slider.getProperties().set ("accent", (juce::int64) pd.accent.getARGB());
            kn->slider.getProperties().set ("body", (juce::int64) pd.knobBody.getARGB());
            kn->att = std::make_unique<SliderAtt> (proc.apvts, kDefs[k.param].id, kn->slider);
            kn->label.setText (kLabel[k.param], juce::dontSendNotification);
            kn->label.setJustificationType (juce::Justification::centred);
            kn->label.setColour (juce::Label::textColourId, pd.text.withAlpha (0.85f));
            addAndMakeVisible (kn->slider); addAndMakeVisible (kn->label);
            knobs[(size_t) k.param] = std::move (kn);
        }
        for (auto& c : pd.combos)
        {
            auto cb = std::make_unique<Combo>();
            cb->box.addItemList (juce::StringArray::fromTokens (kDefs[c.param].choices, "|", ""), 1);
            cb->att = std::make_unique<ComboAtt> (proc.apvts, kDefs[c.param].id, cb->box);
            cb->label.setText (kLabel[c.param], juce::dontSendNotification);
            cb->label.setJustificationType (juce::Justification::centred);
            cb->label.setColour (juce::Label::textColourId, pd.text.withAlpha (0.85f));
            addAndMakeVisible (cb->box); addAndMakeVisible (cb->label);
            combos[(size_t) c.param] = std::move (cb);
        }
        for (auto& sw : pd.switches)
        {
            auto s2 = std::make_unique<Sw>();
            const char* cap = sw.param == compOn ? "COMP" : sw.param == pitchOn ? "PITCH" : sw.param == pmMute ? "MUTE" : sw.param == pmDriveOn ? "DRIVE" : "ON";
            s2->btn.setButtonText (cap);
            s2->btn.getProperties().set ("style", "foot");
            s2->btn.getProperties().set ("accent", (juce::int64) (sw.param == pmMute ? kRed : pd.accent).getARGB());
            s2->btn.getProperties().set ("text", (juce::int64) pd.text.getARGB());
            s2->att = std::make_unique<ButtonAtt> (proc.apvts, kDefs[sw.param].id, s2->btn);
            addAndMakeVisible (s2->btn);
            sws[(size_t) sw.param] = std::move (s2);
        }
    }

    // mixer: fader, mute/solo/fase, cabinet, sorgente DI, master
    const int lv[3] = { blueLevel, redLevel, yellowLevel };
    const juce::Colour cols[3] = { kBlue, kRed, kYellow };
    for (int i = 0; i < 3; ++i)
    {
        auto kn = std::make_unique<Knob>();
        kn->slider.setSliderStyle (juce::Slider::LinearVertical);
        kn->slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 14);
        kn->slider.setTextBoxIsEditable (true);
        kn->slider.setDoubleClickReturnValue (true, kDefs[lv[i]].def);
        kn->slider.getProperties().set ("accent", (juce::int64) cols[i].getARGB());
        kn->att = std::make_unique<SliderAtt> (proc.apvts, kDefs[lv[i]].id, kn->slider);
        addAndMakeVisible (kn->slider);
        knobs[(size_t) lv[i]] = std::move (kn);

        const int ids[3] = { blueMute + i, blueSolo + i, bluePhase + i };
        const char* txt[3] = { "M", "S", "P" };
        for (int j = 0; j < 3; ++j)
        {
            auto s2 = std::make_unique<Sw>();
            s2->btn.setButtonText (txt[j]);
            s2->btn.getProperties().set ("style", "mini");
            s2->btn.getProperties().set ("accent", (juce::int64) (j == 0 ? juce::Colour (0xffe3202a) : (j == 1 ? kYellow : juce::Colour (0xff4aa3ff))).getARGB());
            s2->att = std::make_unique<ButtonAtt> (proc.apvts, kDefs[ids[j]].id, s2->btn);
            addAndMakeVisible (s2->btn);
            sws[(size_t) ids[j]] = std::move (s2);
        }
    }
    for (int cp : { (int) cabBlue, (int) cabRed, (int) ySource })
    {
        auto cb = std::make_unique<Combo>();
        cb->box.addItemList (juce::StringArray::fromTokens (kDefs[cp].choices, "|", ""), 1);
        cb->att = std::make_unique<ComboAtt> (proc.apvts, kDefs[cp].id, cb->box);
        cb->label.setText (kLabel[cp], juce::dontSendNotification);
        cb->label.setJustificationType (juce::Justification::centred);
        cb->label.setColour (juce::Label::textColourId, juce::Colour (0xff9a9aa6));
        addAndMakeVisible (cb->box); addAndMakeVisible (cb->label);
        combos[(size_t) cp] = std::move (cb);
    }
    for (int i = 0; i < 2; ++i) { irBtn[i].setButtonText ("LOAD IR"); addAndMakeVisible (irBtn[i]); irBtn[i].onClick = [this, i] { pickIR (i); }; }
    {
        auto kn = std::make_unique<Knob>();
        kn->slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        kn->slider.setRotaryParameters (juce::MathConstants<float>::pi * 1.2f, juce::MathConstants<float>::pi * 2.8f, true);
        kn->slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 64, 14);
        kn->slider.setTextBoxIsEditable (true);
        kn->slider.setDoubleClickReturnValue (true, 0.0);
        kn->att = std::make_unique<SliderAtt> (proc.apvts, "master", kn->slider);
        kn->label.setText ("MASTER", juce::dontSendNotification);
        kn->label.setJustificationType (juce::Justification::centred);
        kn->label.setColour (juce::Label::textColourId, juce::Colour (0xff9a9aa6));
        addAndMakeVisible (kn->slider); addAndMakeVisible (kn->label);
        knobs[(size_t) master] = std::move (kn);
    }
    {
        auto s2 = std::make_unique<Sw>();
        s2->btn.setButtonText ("BYPASS");
        s2->att = std::make_unique<ButtonAtt> (proc.apvts, "bypass", s2->btn);
        addAndMakeVisible (s2->btn);
        sws[(size_t) bypass] = std::move (s2);
    }

    setResizable (true, true);
    setResizeLimits (720, 432, 1800, 1080);
    getConstrainer()->setFixedAspectRatio (1200.0 / 720.0);
    setSize (1200, 720);
    startTimerHz (24);
}

RigEditor::~RigEditor() { stopTimer(); setLookAndFeel (nullptr); }

void RigEditor::pickIR (int which)
{
    chooser = std::make_unique<juce::FileChooser> ("Scegli una risposta all'impulso (IR) del cabinet", juce::File(), "*.wav;*.aif;*.aiff");
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
        [this, which] (const juce::FileChooser& fc)
        {
            auto f = fc.getResult();
            if (f.existsAsFile())
            {
                proc.loadIR (which, f);
                if (auto* p = proc.apvts.getParameter (which == 0 ? "cabBlue" : "cabRed")) p->setValueNotifyingHost (p->convertTo0to1 (3.0f));
                repaint();
            }
        });
}

void RigEditor::timerCallback()
{
    auto decay = [] (float& m, float v) { const float db = juce::Decibels::gainToDecibels (v, -90.0f); const float t = juce::jlimit (0.0f, 1.0f, (db + 60.0f) / 60.0f); m = t > m ? t : m * 0.9f; };
    decay (mB, proc.meterBlue.exchange (0)); decay (mR, proc.meterRed.exchange (0));
    decay (mY, proc.meterYellow.exchange (0)); decay (mBus, proc.meterBus.exchange (0));
    repaint();
}

//==============================================================================
void RigEditor::drawLeds (juce::Graphics& g, juce::Rectangle<float> r, float v, int n, juce::Colour c, bool horizontal)
{
    for (int i = 0; i < n; ++i)
    {
        const bool lit = v * (float) n > (float) i + 0.2f;
        const float step = (horizontal ? r.getWidth() : r.getHeight()) / (float) n;
        juce::Rectangle<float> led = horizontal ? juce::Rectangle<float> (r.getX() + step * (float) i, r.getY(), step - 2.0f * s, r.getHeight())
                                                : juce::Rectangle<float> (r.getX(), r.getBottom() - step * (float) (i + 1), r.getWidth(), step - 2.0f * s);
        g.setColour (lit ? c : c.withAlpha (0.16f));
        g.fillRoundedRectangle (led, 2.0f * s);
        if (lit) { g.setColour (c.withAlpha (0.25f)); g.fillRoundedRectangle (led.expanded (2.0f * s), 3.0f * s); }
    }
}

void RigEditor::drawPedal (juce::Graphics& g, const Pedal& pd, float sc)
{
    auto r = pd.rect * sc;
    g.setColour (juce::Colours::black.withAlpha (0.5f));
    g.fillRoundedRectangle (r.translated (3.0f * sc, 4.0f * sc), 12.0f * sc);
    g.setGradientFill (juce::ColourGradient (pd.body.brighter (0.12f), r.getX(), r.getY(), pd.body.darker (0.3f), r.getX(), r.getBottom(), false));
    g.fillRoundedRectangle (r, 12.0f * sc);
    g.setColour (pd.accent.withAlpha (0.55f));
    g.drawRoundedRectangle (r.reduced (0.5f), 12.0f * sc, 1.6f);
    for (auto p : { r.getTopLeft() + juce::Point<float> (12, 12), r.getTopRight() + juce::Point<float> (-12, 12),
                    r.getBottomLeft() + juce::Point<float> (12, -12), r.getBottomRight() + juce::Point<float> (-12, -12) })
    { g.setColour (juce::Colour (0xff050507)); g.fillEllipse (p.x - 3.5f * sc, p.y - 3.5f * sc, 7.0f * sc, 7.0f * sc); g.setColour (juce::Colour (0xff3b3b44)); g.drawEllipse (p.x - 3.5f * sc, p.y - 3.5f * sc, 7.0f * sc, 7.0f * sc, 1.0f); }
    g.setColour (pd.accent);
    g.setFont (mkFont (17.0f * sc, true));
    g.drawText (pd.title, (int) (r.getX() + 24 * sc), (int) (r.getY() + 14 * sc), (int) (260 * sc), (int) (24 * sc), juce::Justification::centredLeft);
    g.setColour (pd.accent.withAlpha (0.45f));
    g.fillRect (r.getX() + 24 * sc, r.getY() + 40 * sc, 60 * sc, 2.0f * sc);
}

void RigEditor::drawCables (juce::Graphics& g, float sc)
{
    auto poly = [&] (juce::Colour c, std::initializer_list<juce::Point<float>> pts)
    {
        juce::Path p; bool first = true; juce::Point<float> last, prev;
        for (auto q : pts) { juce::Point<float> sp (q.x * sc, q.y * sc); if (first) { p.startNewSubPath (sp); first = false; } else p.lineTo (sp); prev = last; last = sp; }
        g.setColour (c.withAlpha (0.28f));
        g.strokePath (p, juce::PathStrokeType (9.0f * sc, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        g.setColour (c);
        g.strokePath (juce::Path (p), juce::PathStrokeType (3.4f * sc, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        // punta di freccia
        auto d = last - prev; const float len = std::sqrt (d.x * d.x + d.y * d.y);
        if (len > 0.1f)
        {
            d = d / len; const juce::Point<float> n (-d.y, d.x);
            juce::Path a; a.addTriangle (last.x + d.x * 7 * sc, last.y + d.y * 7 * sc, last.x - d.x * 5 * sc + n.x * 7 * sc, last.y - d.y * 5 * sc + n.y * 7 * sc,
                                         last.x - d.x * 5 * sc - n.x * 7 * sc, last.y - d.y * 5 * sc - n.y * 7 * sc);
            g.fillPath (a);
        }
    };
    // ingresso (basso) -> compressore/pitch
    poly (juce::Colour (0xffe9e9ef), { {728, 716}, {728, 700} });
    // compressore/pitch -> driver DI (giallo e blu), -> crossover (rosso)
    poly (kYellow, { {612, 372}, {612, 364}, {461, 364}, {461, 296}, {454, 296} });
    poly (kBlue,   { {624, 372}, {624, 367}, {466, 367}, {466, 306}, {454, 306} });
    poly (kRed,    { {838, 372}, {838, 358} });
    // driver DI -> preamp (blu)
    poly (kBlue,   { {120, 358}, {120, 372} });
    // uscite verso il bus
    poly (kYellow, { {300, 358}, {300, 366} });
    juce::ignoreUnused (g);
}

void RigEditor::paint (juce::Graphics& g)
{
    s = (float) getWidth() / 1200.0f;
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff17171d), 0, 0, juce::Colour (0xff09090c), 0, (float) getHeight(), false));
    g.fillAll();

    // intestazione
    g.setColour (juce::Colour (0xff0d0d11));
    g.fillRect (0.0f, 0.0f, (float) getWidth(), 70.0f * s);
    g.setColour (kRed);
    g.fillRect (0.0f, 70.0f * s, (float) getWidth(), 2.0f * s);
    if (logo.isValid()) g.drawImage (logo, juce::Rectangle<float> (12 * s, 5 * s, 60 * s, 60 * s), juce::RectanglePlacement::centred);
    g.setColour (juce::Colours::white);
    g.setFont (mkFont (30.0f * s, true));
    g.drawText ("REBELS", (int) (82 * s), (int) (8 * s), (int) (160 * s), (int) (36 * s), juce::Justification::centredLeft);
    g.setColour (kRed);
    g.drawText ("RIG", (int) (202 * s), (int) (8 * s), (int) (100 * s), (int) (36 * s), juce::Justification::centredLeft);
    g.setColour (juce::Colour (0xff8d8d99));
    g.setFont (mkFont (11.0f * s));
    g.drawText ("BASS PEDALBOARD  -  3 PARALLEL CHANNELS  -  ONE BUS", (int) (84 * s), (int) (44 * s), (int) (420 * s), (int) (16 * s), juce::Justification::centredLeft);

    // cassa della pedaliera
    g.setColour (juce::Colour (0xff0b0b0e));
    g.fillRoundedRectangle (12 * s, 80 * s, 884 * s, 632 * s, 14 * s);
    g.setColour (juce::Colour (0xff2a2a31));
    g.drawRoundedRectangle (12 * s, 80 * s, 884 * s, 632 * s, 14 * s, 2.0f);

    for (auto& pd : pedals) drawPedal (g, pd, s);
    drawCables (g, s);

    // sezioni del pre
    {
        auto r = pedals[2].rect * s;
        g.setColour (juce::Colour (0xff4aa3ff)); g.setFont (mkFont (11.5f * s, true));
        g.drawText ("CLEAN CHANNEL", (int) (r.getX() + 30 * s), (int) (r.getY() + 52 * s), (int) (180 * s), (int) (16 * s), juce::Justification::centredLeft);
        g.drawText ("DRIVE CHANNEL", (int) (r.getX() + 280 * s), (int) (r.getY() + 52 * s), (int) (180 * s), (int) (16 * s), juce::Justification::centredLeft);
        g.setColour (juce::Colour (0xff2a2a33));
        g.fillRect (r.getX() + 256 * s, r.getY() + 56 * s, 1.5f * s, 230 * s);
    }
    // X-drive: logo X e LED
    {
        auto r = pedals[1].rect * s;
        g.setColour (kRed.withAlpha (0.07f));
        g.setFont (mkFont (170.0f * s, true));
        g.drawText ("X", r.toNearestInt().withTrimmedLeft ((int) (r.getWidth() * 0.35f)), juce::Justification::centred);
        const float lowGR = juce::jlimit (0.0f, 1.0f, proc.grLow.load() / 18.0f), hi = juce::jlimit (0.0f, 1.0f, proc.lvlHigh.load());
        drawLeds (g, { r.getX() + 24 * s, r.getY() + 58 * s, 22 * s, 100 * s }, lowGR, 7, kRed, false);
        drawLeds (g, { r.getX() + 62 * s, r.getY() + 58 * s, 22 * s, 100 * s }, hi, 7, juce::Colour (0xffff6a2a), false);
        g.setColour (juce::Colour (0xff9a9aa6)); g.setFont (mkFont (10.0f * s, true));
        g.drawText ("LOW", (int) (r.getX() + 16 * s), (int) (r.getY() + 162 * s), (int) (38 * s), (int) (12 * s), juce::Justification::centred);
        g.drawText ("HIGH", (int) (r.getX() + 54 * s), (int) (r.getY() + 162 * s), (int) (38 * s), (int) (12 * s), juce::Justification::centred);
    }
    // display del compressore/pitch
    {
        auto r = pedals[3].rect * s;
        juce::Rectangle<float> lcd (r.getX() + 18 * s, r.getY() + 44 * s, 280 * s, 48 * s);
        g.setColour (juce::Colour (0xff0b1410)); g.fillRoundedRectangle (lcd, 5 * s);
        g.setColour (juce::Colour (0xff2a3a32)); g.drawRoundedRectangle (lcd, 5 * s, 1.2f);
        auto val = [this] (int i) { return proc.apvts.getRawParameterValue (rig::kDefs[i].id)->load(); };
        const bool cOn = val (rig::compOn) > 0.5f, pOn = val (rig::pitchOn) > 0.5f;
        g.setFont (mkFont (14.0f * s, true));
        g.setColour (cOn ? juce::Colour (0xff6dff9a) : juce::Colour (0xff3d5a48));
        g.drawText ("COMP " + juce::String (cOn ? "ON " : "OFF") + "  " + juce::String (val (rig::compRatio), 1) + ":1", (int) (lcd.getX() + 10 * s), (int) (lcd.getY() + 6 * s), (int) (200 * s), (int) (20 * s), juce::Justification::centredLeft);
        g.setColour (pOn ? juce::Colour (0xff6dff9a) : juce::Colour (0xff3d5a48));
        const int st = juce::roundToInt (val (rig::pitchShift));
        g.drawText ("PITCH " + juce::String (pOn ? "ON " : "OFF") + "  " + juce::String (st >= 0 ? "+" : "") + juce::String (st) + " st", (int) (lcd.getX() + 10 * s), (int) (lcd.getY() + 25 * s), (int) (200 * s), (int) (20 * s), juce::Justification::centredLeft);
        drawLeds (g, { lcd.getRight() - 62 * s, lcd.getY() + 10 * s, 52 * s, 8 * s }, juce::jlimit (0.0f, 1.0f, proc.grComp.load() / 12.0f), 6, juce::Colour (0xffff5a3c), true);
        g.setColour (juce::Colour (0xff6dff9a).withAlpha (0.6f)); g.setFont (mkFont (9.5f * s));
        g.drawText ("GR", (int) (lcd.getRight() - 62 * s), (int) (lcd.getY() + 20 * s), (int) (52 * s), (int) (12 * s), juce::Justification::centredLeft);
    }

    // mixer / bus
    {
        auto r = mixerRect;
        g.setColour (juce::Colour (0xff111116)); g.fillRoundedRectangle (r, 12 * s);
        g.setColour (juce::Colour (0xff2a2a31)); g.drawRoundedRectangle (r, 12 * s, 1.5f);
        g.setColour (kRed); g.setFont (mkFont (14.0f * s, true));
        g.drawText ("BUS MIX", (int) (r.getX() + 16 * s), (int) (r.getY() + 10 * s), (int) (200 * s), (int) (22 * s), juce::Justification::centredLeft);
        const juce::Colour cols[3] = { kBlue, kRed, kYellow }; const char* names[3] = { "BLUE", "RED", "YELLOW" };
        const float vals[3] = { mB, mR, mY };
        for (int i = 0; i < 3; ++i)
        {
            const float x0 = r.getX() + (12 + 88 * (float) i) * s;
            g.setColour (cols[i]); g.setFont (mkFont (12.0f * s, true));
            g.drawText (names[i], (int) x0, (int) (r.getY() + 34 * s), (int) (88 * s), (int) (16 * s), juce::Justification::centred);
            drawLeds (g, { x0 + 68 * s, r.getY() + 62 * s, 8 * s, 236 * s }, vals[i], 14, cols[i], false);
        }
        g.setColour (juce::Colour (0xff9a9aa6)); g.setFont (mkFont (11.0f * s, true));
        g.drawText ("OUT", (int) (r.getX() + 16 * s), (int) (r.getBottom() - 60 * s), (int) (60 * s), (int) (14 * s), juce::Justification::centredLeft);
        drawLeds (g, { r.getX() + 16 * s, r.getBottom() - 42 * s, 256 * s, 12 * s }, mBus, 20, juce::Colour (0xff6dff9a), true);
        g.setColour (juce::Colour (0xff77778a)); g.setFont (mkFont (10.0f * s));
        for (int i = 0; i < 2; ++i)
        {
            auto name = proc.irPath[i].isEmpty() ? juce::String ("no IR") : juce::File (proc.irPath[i]).getFileName();
            g.drawText (name, (int) (r.getX() + (12 + 88 * (float) i) * s), (int) (r.getY() + 434 * s), (int) (88 * s), (int) (12 * s), juce::Justification::centred);
        }
    }
}

void RigEditor::resized()
{
    s = (float) getWidth() / 1200.0f;
    using namespace rig;
    mixerRect = { 900 * s, 88 * s, 288 * s, 612 * s };
    sws[(size_t) bypass]->btn.setBounds ((int) (1070 * s), (int) (18 * s), (int) (118 * s), (int) (34 * s));

    for (auto& pd : pedals)
    {
        const auto r = pd.rect * s;
        for (auto& k : pd.knobs)
        {
            auto& kn = *knobs[(size_t) k.param];
            const float cx = r.getX() + k.x * s, cy = r.getY() + k.y * s, cw = 66 * s, kd = 46 * s;
            kn.label.setFont (mkFont (11.0f * s, true));
            kn.label.setBounds (juce::Rectangle<float> (cx - cw * 0.5f, cy - kd * 0.5f - 17 * s, cw, 14 * s).toNearestInt());
            kn.slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, (int) cw, (int) (14 * s));
            kn.slider.setBounds (juce::Rectangle<float> (cx - cw * 0.5f, cy - kd * 0.5f, cw, kd + 15 * s).toNearestInt());
        }
        for (auto& c : pd.combos)
        {
            auto& cb = *combos[(size_t) c.param];
            const float cx = r.getX() + c.x * s, cy = r.getY() + c.y * s;
            cb.label.setFont (mkFont (11.0f * s, true));
            cb.label.setBounds (juce::Rectangle<float> (cx - c.w * 0.5f * s, cy - 28 * s, c.w * s, 14 * s).toNearestInt());
            cb.box.setBounds (juce::Rectangle<float> (cx - c.w * 0.5f * s, cy - 12 * s, c.w * s, 24 * s).toNearestInt());
        }
        for (auto& sw : pd.switches)
            sws[(size_t) sw.param]->btn.setBounds (juce::Rectangle<float> (r.getX() + sw.x * s - 30 * s, r.getY() + sw.y * s - 22 * s, 60 * s, 58 * s).toNearestInt());
    }

    const int lv[3] = { blueLevel, redLevel, yellowLevel };
    for (int i = 0; i < 3; ++i)
    {
        const float x0 = mixerRect.getX() + (12 + 88 * (float) i) * s, y0 = mixerRect.getY();
        auto& f = *knobs[(size_t) lv[i]];
        f.slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, (int) (70 * s), (int) (14 * s));
        f.slider.setBounds (juce::Rectangle<float> (x0 + 2 * s, y0 + 58 * s, 66 * s, 270 * s).toNearestInt());
        const int ids[3] = { blueMute + i, blueSolo + i, bluePhase + i };
        for (int j = 0; j < 3; ++j)
            sws[(size_t) ids[j]]->btn.setBounds (juce::Rectangle<float> (x0 + (6 + 26 * (float) j) * s, y0 + 336 * s, 24 * s, 22 * s).toNearestInt());
    }
    const int cps[3] = { cabBlue, cabRed, ySource };
    for (int i = 0; i < 3; ++i)
    {
        const float x0 = mixerRect.getX() + (12 + 88 * (float) i) * s, y0 = mixerRect.getY();
        auto& cb = *combos[(size_t) cps[i]];
        cb.label.setFont (mkFont (10.0f * s, true));
        cb.label.setBounds (juce::Rectangle<float> (x0, y0 + 364 * s, 84 * s, 13 * s).toNearestInt());
        cb.box.setBounds (juce::Rectangle<float> (x0 + 3 * s, y0 + 379 * s, 78 * s, 24 * s).toNearestInt());
        if (i < 2) irBtn[i].setBounds (juce::Rectangle<float> (x0 + 3 * s, y0 + 408 * s, 78 * s, 22 * s).toNearestInt());
    }
    auto& m = *knobs[(size_t) master];
    m.label.setFont (mkFont (11.0f * s, true));
    m.label.setBounds (juce::Rectangle<float> (mixerRect.getCentreX() - 40 * s, mixerRect.getY() + 462 * s, 80 * s, 14 * s).toNearestInt());
    m.slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, (int) (70 * s), (int) (14 * s));
    m.slider.setBounds (juce::Rectangle<float> (mixerRect.getCentreX() - 38 * s, mixerRect.getY() + 478 * s, 76 * s, 62 * s).toNearestInt());
}
