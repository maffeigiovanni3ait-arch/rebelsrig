#include "RigProcessor.h"
#include "RigEditor.h"

namespace rig
{
    // id, nome, tipo, min, max, default, skew, step, etichetta, scelte
    const PDef kDefs[kNumParams] =
    {
        { "inGain",  "Input",  TFloat, -24, 24, 0, 1, 0, " dB", nullptr },
        { "master",  "Master", TFloat, -24, 12, 0, 1, 0, " dB", nullptr },

        { "compOn",      "Comp On",       TBool,  0, 1, 1, 1, 0, "", nullptr },
        { "compSens",    "Comp Sens",     TFloat, 0, 100, 45, 1, 0, " %", nullptr },
        { "compRatio",   "Comp Ratio",    TFloat, 1.5f, 20, 4, 0.5f, 0, ":1", nullptr },
        { "compAttack",  "Comp Attack",   TFloat, 1, 60, 12, 0.5f, 0, " ms", nullptr },
        { "compRelease", "Comp Release",  TFloat, 20, 800, 200, 0.5f, 0, " ms", nullptr },
        { "compLevel",   "Comp Level",    TFloat, -12, 12, 0, 1, 0, " dB", nullptr },
        { "pitchOn",     "Pitch On",      TBool,  0, 1, 0, 1, 0, "", nullptr },
        { "pitchShift",  "Pitch Shift",   TFloat, -12, 12, 0, 1, 1, " st", nullptr },
        { "pitchMix",    "Pitch Mix",     TFloat, 0, 100, 100, 1, 0, " %", nullptr },

        { "ddOn",        "Driver On",     TBool,  0, 1, 1, 1, 0, "", nullptr },
        { "ddLevel",     "Driver Level",  TFloat, -24, 12, 0, 1, 0, " dB", nullptr },
        { "ddBlend",     "Driver Blend",  TFloat, 0, 100, 55, 1, 0, " %", nullptr },
        { "ddTreble",    "Driver Treble", TFloat, -12, 12, 3, 1, 0, " dB", nullptr },
        { "ddPresence",  "Driver Presence", TFloat, 0, 100, 40, 1, 0, " %", nullptr },
        { "ddDrive",     "Driver Drive",  TFloat, 0, 100, 25, 1, 0, " %", nullptr },
        { "ddMid",       "Driver Mid",    TFloat, -12, 12, 0, 1, 0, " dB", nullptr },
        { "ddBass",      "Driver Bass",   TFloat, -12, 12, 0, 1, 0, " dB", nullptr },
        { "ddBassFreq",  "Driver Bass Freq", TChoice, 0, 1, 0, 1, 0, "", "40 Hz|80 Hz" },
        { "ddMidFreq",   "Driver Mid Freq",  TChoice, 0, 2, 1, 1, 0, "", "250 Hz|500 Hz|1 kHz" },

        { "pmMute",      "Preamp Mute",   TBool,  0, 1, 0, 1, 0, "", nullptr },
        { "pmDriveOn",   "Preamp Drive On", TBool, 0, 1, 1, 1, 0, "", nullptr },
        { "pmGain",      "Preamp Gain",   TFloat, -12, 18, 0, 1, 0, " dB", nullptr },
        { "pmComp",      "Preamp Comp",   TFloat, 0, 100, 25, 1, 0, " %", nullptr },
        { "pmBass",      "Preamp Bass",   TFloat, -12, 12, 4, 1, 0, " dB", nullptr },
        { "pmNotch",     "Preamp Notch",  TFloat, 0, 100, 0, 1, 0, " %", nullptr },
        { "pmMid",       "Preamp Mid",    TFloat, -12, 12, 1, 1, 0, " dB", nullptr },
        { "pmMidFreq",   "Preamp Mid Freq", TChoice, 0, 1, 0, 1, 0, "", "350 Hz|1.5 kHz" },
        { "pmTreble",    "Preamp Treble", TFloat, -12, 12, 2, 1, 0, " dB", nullptr },
        { "pmTrebleFreq","Preamp Treble Freq", TChoice, 0, 1, 1, 1, 0, "", "1.5 kHz|5 kHz" },
        { "pmDrive",     "Preamp Drive",  TFloat, 0, 100, 18, 1, 0, " %", nullptr },
        { "pmLowCut",    "Preamp Drive Low Cut", TFloat, 60, 800, 250, 0.5f, 0, " Hz", nullptr },
        { "pmTone",      "Preamp Drive Tone", TFloat, 0, 100, 50, 1, 0, " %", nullptr },
        { "pmDriveLevel","Preamp Drive Level", TFloat, -24, 12, 0, 1, 0, " dB", nullptr },
        { "pmBlend",     "Preamp Blend",  TFloat, 0, 100, 40, 1, 0, " %", nullptr },
        { "pmMaster",    "Preamp Master", TFloat, -24, 12, 0, 1, 0, " dB", nullptr },

        { "xdOn",        "X-Drive On",    TBool,  0, 1, 1, 1, 0, "", nullptr },
        { "xdLowFreq",   "X-Drive Low Freq",  TFloat, 60, 400, 200, 0.6f, 0, " Hz", nullptr },
        { "xdHighFreq",  "X-Drive High Freq", TFloat, 250, 1500, 500, 0.5f, 0, " Hz", nullptr },
        { "xdLowComp",   "X-Drive Low Comp",  TFloat, 0, 100, 80, 1, 0, " %", nullptr },
        { "xdLowLevel",  "X-Drive Low Level", TFloat, -24, 12, 0, 1, 0, " dB", nullptr },
        { "xdMidLevel",  "X-Drive Mid Level", TFloat, -24, 6, -8, 1, 0, " dB", nullptr },
        { "xdHighLevel", "X-Drive High Level",TFloat, -24, 12, -3, 1, 0, " dB", nullptr },
        { "xdHighDrive", "X-Drive High Drive",TFloat, 0, 100, 35, 1, 0, " %", nullptr },
        { "xdModel",     "X-Drive Model", TChoice, 0, 5, 0, 1, 0, "", "Tube 1|Tube 2|Tube 3|Solid 1|Solid 2|Fuzz" },
        { "xdMaster",    "X-Drive Master",TFloat, -24, 12, 0, 1, 0, " dB", nullptr },

        { "cabBlue",     "Blue Cab",      TChoice, 0, 3, 1, 1, 0, "", "Off|Cab A|Cab B|IR" },
        { "cabRed",      "Red Cab",       TChoice, 0, 3, 0, 1, 0, "", "Off|Cab A|Cab B|IR" },
        { "ySource",     "Yellow Source", TChoice, 0, 2, 1, 1, 0, "", "Clean|Driver|Both" },
        { "blueLevel",   "Blue Level",    TFloat, -60, 12, 0, 1, 0, " dB", nullptr },
        { "redLevel",    "Red Level",     TFloat, -60, 12, -4, 1, 0, " dB", nullptr },
        { "yellowLevel", "Yellow Level",  TFloat, -60, 12, -8, 1, 0, " dB", nullptr },
        { "blueMute",    "Blue Mute",     TBool, 0, 1, 0, 1, 0, "", nullptr },
        { "redMute",     "Red Mute",      TBool, 0, 1, 0, 1, 0, "", nullptr },
        { "yellowMute",  "Yellow Mute",   TBool, 0, 1, 0, 1, 0, "", nullptr },
        { "blueSolo",    "Blue Solo",     TBool, 0, 1, 0, 1, 0, "", nullptr },
        { "redSolo",     "Red Solo",      TBool, 0, 1, 0, 1, 0, "", nullptr },
        { "yellowSolo",  "Yellow Solo",   TBool, 0, 1, 0, 1, 0, "", nullptr },
        { "bluePhase",   "Blue Phase",    TBool, 0, 1, 0, 1, 0, "", nullptr },
        { "redPhase",    "Red Phase",     TBool, 0, 1, 0, 1, 0, "", nullptr },
        { "yellowPhase", "Yellow Phase",  TBool, 0, 1, 0, 1, 0, "", nullptr },
        { "bypass",      "Bypass",        TBool, 0, 1, 0, 1, 0, "", nullptr },
    };

    juce::AudioProcessorValueTreeState::ParameterLayout createLayout()
    {
        juce::AudioProcessorValueTreeState::ParameterLayout layout;
        for (int i = 0; i < kNumParams; ++i)
        {
            const auto& d = kDefs[i];
            if (d.type == TFloat)
            {
                auto attrs = juce::AudioParameterFloatAttributes()
                    .withLabel (juce::String (d.label).trim())
                    .withStringFromValueFunction ([] (float v, int) { return juce::String (v, 1); });
                layout.add (std::make_unique<juce::AudioParameterFloat> (
                    juce::ParameterID { d.id, 1 }, d.name,
                    juce::NormalisableRange<float> (d.minV, d.maxV, d.step, d.skew), d.def, attrs));
            }
            else if (d.type == TBool)
                layout.add (std::make_unique<juce::AudioParameterBool> (juce::ParameterID { d.id, 1 }, d.name, d.def > 0.5f));
            else
                layout.add (std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { d.id, 1 }, d.name,
                            juce::StringArray::fromTokens (d.choices, "|", ""), (int) d.def));
        }
        return layout;
    }
}

//==============================================================================
void RigProcessor::Biquad::highPass (double s, float f, float q) noexcept
{
    f = juce::jlimit (5.0f, (float) (s * 0.45), f);
    const float w = juce::MathConstants<float>::twoPi * f / (float) s, c = std::cos (w), sn = std::sin (w), al = sn / (2 * q);
    set ((1 + c) * 0.5f, -(1 + c), (1 + c) * 0.5f, 1 + al, -2 * c, 1 - al);
}
void RigProcessor::Biquad::lowPass (double s, float f, float q) noexcept
{
    f = juce::jlimit (5.0f, (float) (s * 0.45), f);
    const float w = juce::MathConstants<float>::twoPi * f / (float) s, c = std::cos (w), sn = std::sin (w), al = sn / (2 * q);
    set ((1 - c) * 0.5f, 1 - c, (1 - c) * 0.5f, 1 + al, -2 * c, 1 - al);
}
void RigProcessor::Biquad::peak (double s, float f, float q, float gDb) noexcept
{
    f = juce::jlimit (5.0f, (float) (s * 0.45), f);
    const float A = std::pow (10.0f, gDb / 40.0f);
    const float w = juce::MathConstants<float>::twoPi * f / (float) s, c = std::cos (w), sn = std::sin (w), al = sn / (2 * q);
    set (1 + al * A, -2 * c, 1 - al * A, 1 + al / A, -2 * c, 1 - al / A);
}
void RigProcessor::Biquad::lowShelf (double s, float f, float gDb) noexcept
{
    f = juce::jlimit (5.0f, (float) (s * 0.45), f);
    const float A = std::pow (10.0f, gDb / 40.0f);
    const float w = juce::MathConstants<float>::twoPi * f / (float) s, c = std::cos (w), sn = std::sin (w);
    const float sA = 2.0f * std::sqrt (A) * (sn * 0.5f * std::sqrt (2.0f));
    set (A * ((A + 1) - (A - 1) * c + sA), 2 * A * ((A - 1) - (A + 1) * c), A * ((A + 1) - (A - 1) * c - sA),
         (A + 1) + (A - 1) * c + sA, -2 * ((A - 1) + (A + 1) * c), (A + 1) + (A - 1) * c - sA);
}
void RigProcessor::Biquad::highShelf (double s, float f, float gDb) noexcept
{
    f = juce::jlimit (5.0f, (float) (s * 0.45), f);
    const float A = std::pow (10.0f, gDb / 40.0f);
    const float w = juce::MathConstants<float>::twoPi * f / (float) s, c = std::cos (w), sn = std::sin (w);
    const float sA = 2.0f * std::sqrt (A) * (sn * 0.5f * std::sqrt (2.0f));
    set (A * ((A + 1) + (A - 1) * c + sA), -2 * A * ((A - 1) + (A + 1) * c), A * ((A + 1) + (A - 1) * c - sA),
         (A + 1) - (A - 1) * c + sA, 2 * ((A - 1) - (A + 1) * c), (A + 1) - (A - 1) * c - sA);
}

float RigProcessor::Comp::process (float x, float thrDb, float ratio, float atkC, float relC, float makeupDb) noexcept
{
    const float lv = 20.0f * std::log10 (std::abs (x) + 1.0e-9f);
    const float over = lv - thrDb;
    float target = 0.0f;
    if (over > 3.0f) target = over * (1.0f - 1.0f / ratio);
    else if (over > -3.0f) { const float t = over + 3.0f; target = (t * t / 12.0f) * (1.0f - 1.0f / ratio); }
    const float c = target > gr ? atkC : relC;
    gr = target + (gr - target) * c;
    return x * std::pow (10.0f, (makeupDb - gr) * 0.05f);
}

namespace
{
    inline float lcosh (float x) noexcept { const float a = std::abs (x); return a + std::log1p (std::exp (-2.0f * a)) - 0.6931472f; }
    inline float dbToLin (float db) noexcept { return std::pow (10.0f, db * 0.05f); }
    inline float softLimit (float x) noexcept
    {
        constexpr float t = 0.9f; const float a = std::abs (x);
        if (a <= t) return x;
        const float o = t + (1.0f - t) * std::tanh ((a - t) / (1.0f - t));
        return x < 0 ? -o : o;
    }

    // forme d'onda saturanti e relative primitive (per l'anti-aliasing ADAA di primo ordine)
    inline float fn (int m, float x) noexcept
    {
        switch (m)
        {
            case 0: return std::tanh (x + 0.2f) - std::tanh (0.2f);
            case 1: { const float u = x + 0.1f, v = 0.1f; return u / (1 + std::abs (u)) - v / (1 + v); }
            case 2: return 0.63662f * std::atan (1.5708f * x);
            case 3: return juce::jlimit (-1.0f, 1.0f, x);
            case 4: return std::tanh (x);
            default: return (x < 0 ? -1.0f : 1.0f) * (1.0f - std::exp (-std::abs (x)));
        }
    }
    inline float Fn (int m, float x) noexcept
    {
        switch (m)
        {
            case 0: return lcosh (x + 0.2f) - x * std::tanh (0.2f);
            case 1: { const float u = x + 0.1f, a = std::abs (u); return (a - std::log1p (a)) - x * (0.1f / 1.1f); }
            case 2: { const float u = 1.5708f * x; return 0.40528f * (u * std::atan (u) - 0.5f * std::log1p (u * u)); }
            case 3: { const float a = std::abs (x); return a <= 1.0f ? 0.5f * x * x : a - 0.5f; }
            case 4: return lcosh (x);
            default: { const float a = std::abs (x); return a + std::exp (-a) - 1.0f; }
        }
    }
}

float RigProcessor::Adaa::process (float x, int model) noexcept
{
    const float F = Fn (model, x), dx = x - x1;
    const float y = std::abs (dx) < 1.0e-4f ? fn (model, 0.5f * (x + x1)) : (F - F1) / dx;
    x1 = x; F1 = F;
    return y;
}

void RigProcessor::Pitch::prepare (int window, int maxLen)
{
    nw = window;
    int n = 1; while (n < maxLen + 8) n <<= 1;
    buf.assign ((size_t) n, 0.0f); mask = n - 1; w = 0; ph = 0.0f;
}

float RigProcessor::Pitch::process (float x, float ratio) noexcept
{
    buf[(size_t) w] = x; w = (w + 1) & mask;
    ph += (1.0f - ratio) / (float) nw;
    ph -= std::floor (ph);
    float out = 0.0f;
    for (int k = 0; k < 2; ++k)
    {
        float p = ph + 0.5f * (float) k; p -= std::floor (p);
        const float d = p * (float) nw + 2.0f;
        const int i = (int) d; const float f = d - (float) i;
        const int p0 = (w - 1 - i) & mask, p1 = (p0 - 1) & mask;
        const float s = buf[(size_t) p0] * (1.0f - f) + buf[(size_t) p1] * f;
        out += s * (0.5f - 0.5f * std::cos (juce::MathConstants<float>::twoPi * p));
    }
    return out;
}

void RigProcessor::CabChain::setType (int t, double s)
{
    type = t;
    for (auto& b : f) b.reset();
    if (t == 1)        // "Cab A": 4x10 di carattere
    {
        f[0].highPass (s, 45.0f); f[1].peak (s, 110.0f, 0.9f, 3.0f); f[2].peak (s, 700.0f, 1.0f, -2.0f);
        f[3].peak (s, 2500.0f, 1.2f, 2.0f); f[4].lowPass (s, 5500.0f);
    }
    else if (t == 2)   // "Cab B": 8x10 di carattere
    {
        f[0].highPass (s, 35.0f); f[1].peak (s, 80.0f, 0.9f, 4.0f); f[2].peak (s, 400.0f, 1.0f, -2.0f);
        f[3].peak (s, 1800.0f, 1.0f, 1.5f); f[4].lowPass (s, 4500.0f);
    }
}
float RigProcessor::CabChain::process (float x) noexcept
{
    for (auto& b : f) x = b.process (x);
    return x;
}

//==============================================================================
RigProcessor::RigProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "RIG", rig::createLayout())
{
    for (int i = 0; i < rig::kNumParams; ++i) raws[(size_t) i] = apvts.getRawParameterValue (rig::kDefs[i].id);
    bypassParam = dynamic_cast<juce::AudioParameterBool*> (apvts.getParameter ("bypass"));
}

bool RigProcessor::isBusesLayoutSupported (const BusesLayout& l) const
{
    const auto in = l.getMainInputChannelSet(), out = l.getMainOutputChannelSet();
    return in == out && (in == juce::AudioChannelSet::mono() || in == juce::AudioChannelSet::stereo());
}

void RigProcessor::prepareToPlay (double sampleRate, int)
{
    sr = sampleRate;
    for (int i = 0; i < rig::kNumParams; ++i)
        if (rig::kDefs[i].type == rig::TFloat)
        {
            smooth[(size_t) i].reset (sr, 0.04);
            smooth[(size_t) i].setCurrentAndTargetValue (raw (i));
        }

    const int window = (int) std::lround (0.07 * sr);
    pitch.prepare (window, window + 16);
    pitchDryW = 0;
    { int n = 1; while (n < window + 64) n <<= 1; pitchDry.assign ((size_t) n, 0.0f); pitchDryMask = n - 1; }

    for (auto* b : { &f_ddBass, &f_ddMid, &f_ddTreble, &f_ddPres, &f_pmBass, &f_pmNotch, &f_pmMid, &f_pmTreble, &f_pmHp, &f_pmTone }) b->reset();
    for (auto* l : { &xLow1, &xHigh1, &xMid2, &xHigh2, &xApL, &xApH }) l->reset();
    zoomComp = {}; pmCompor = {}; xdLowCompor = {}; ddSat = {}; pmSat = {}; xdSat = {};
    for (auto& c : cab) { c = {}; c.type = -1; }

    juce::dsp::ProcessSpec spec { sr, (juce::uint32) kSub, 1 };
    for (auto& c : conv) { c.prepare (spec); c.reset(); }

    reportedLatency = raw (rig::pitchOn) > 0.5f ? window / 2 + 2 : 0;
    pendingLatency = reportedLatency;
    setLatencySamples (reportedLatency);
}

void RigProcessor::loadIR (int which, const juce::File& f)
{
    which = juce::jlimit (0, 1, which);
    if (! f.existsAsFile()) return;
    conv[which].loadImpulseResponse (f, juce::dsp::Convolution::Stereo::no, juce::dsp::Convolution::Trim::yes, 0,
                                     juce::dsp::Convolution::Normalise::yes);
    irPath[which] = f.getFullPathName();
}

//==============================================================================
void RigProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    using namespace rig;
    juce::ScopedNoDenormals noDenormals;

    const int total = buffer.getNumSamples();
    const int nch = juce::jmin (2, buffer.getNumChannels());
    if (nch < 1 || total < 1 || pitch.buf.empty()) return;
    if (raw (bypass) > 0.5f) return;

    for (int i = 0; i < kNumParams; ++i)
        if (kDefs[i].type == TFloat) smooth[(size_t) i].setTargetValue (raw (i));

    const bool pitchEnabled = raw (pitchOn) > 0.5f;
    const int pLat = pitch.nw / 2 + 2;
    const int wantLat = pitchEnabled ? pLat : 0;
    if (wantLat != reportedLatency) { reportedLatency = wantLat; pendingLatency = wantLat; triggerAsyncUpdate(); }

    float* ch0 = buffer.getWritePointer (0);
    float* ch1 = nch > 1 ? buffer.getWritePointer (1) : nullptr;

    float pkB = 0, pkR = 0, pkY = 0, pkBus = 0;

    for (int base = 0; base < total; base += kSub)
    {
        const int sub = juce::jmin (kSub, total - base);

        // ---------------- passo A: catena fino ai tre canali (prima dei cabinet)
        int pos = 0;
        while (pos < sub)
        {
            const int len = juce::jmin (kChunk, sub - pos);
            float v[kNumParams];
            for (int i = 0; i < kNumParams; ++i)
                v[i] = kDefs[i].type == TFloat ? smooth[(size_t) i].skip (len) : raw (i);

            const float inG = dbToLin (v[inGain]);
            // compressore del primo pedale
            const float cThr = -(v[compSens] * 0.01f) * 36.0f;
            const float cRatio = v[compRatio];
            const float cAtk = std::exp (-1.0f / (v[compAttack] * 0.001f * (float) sr));
            const float cRel = std::exp (-1.0f / (v[compRelease] * 0.001f * (float) sr));
            const float cMake = 0.35f * (-cThr) * (1.0f - 1.0f / cRatio) + v[compLevel];
            const bool cOn = v[compOn] > 0.5f;
            const float pRatio = std::pow (2.0f, v[pitchShift] / 12.0f);
            const float pMix = v[pitchMix] * 0.01f;

            // driver DI
            const bool ddEn = v[ddOn] > 0.5f;
            const float bf = (int) v[ddBassFreq] == 0 ? 40.0f : 80.0f;
            static const float mf[3] = { 250.0f, 500.0f, 1000.0f };
            f_ddBass.lowShelf (sr, bf, v[ddBass]);
            f_ddMid.peak (sr, mf[juce::jlimit (0, 2, (int) v[ddMidFreq])], 0.9f, v[ddMid]);
            f_ddTreble.highShelf (sr, 3500.0f, v[ddTreble]);
            f_ddPres.highShelf (sr, 5000.0f, v[ddPresence] * 0.09f);
            const float ddD = v[ddDrive] * 0.01f, ddG = 1.0f + 24.0f * ddD * std::sqrt (ddD), ddMk = 1.0f / std::sqrt (ddG);
            const float ddBl = v[ddBlend] * 0.01f, ddLv = dbToLin (v[ddLevel]);

            // pre a due canali
            const bool pmMuted = v[pmMute] > 0.5f, pmDrv = v[pmDriveOn] > 0.5f;
            const float pmGn = dbToLin (v[pmGain]);
            const float pmThr = -(v[pmComp] * 0.01f) * 30.0f;
            const float pmAtk = std::exp (-1.0f / (0.015f * (float) sr)), pmRel = std::exp (-1.0f / (0.15f * (float) sr));
            const float pmMk = 0.4f * (-pmThr) * (1.0f - 1.0f / 3.0f);
            f_pmBass.lowShelf (sr, 80.0f, v[pmBass]);
            f_pmNotch.peak (sr, 400.0f, 1.2f, -v[pmNotch] * 0.12f);
            f_pmMid.peak (sr, (int) v[pmMidFreq] == 0 ? 350.0f : 1500.0f, 0.8f, v[pmMid]);
            f_pmTreble.highShelf (sr, (int) v[pmTrebleFreq] == 0 ? 1500.0f : 5000.0f, v[pmTreble]);
            f_pmHp.highPass (sr, v[pmLowCut]);
            f_pmTone.lowPass (sr, 1500.0f * std::pow (8.0f, v[pmTone] * 0.01f));
            const float pD = v[pmDrive] * 0.01f, pG = 1.0f + 18.0f * pD * std::sqrt (pD), pMk2 = 1.0f / std::sqrt (pG);
            const float pDl = dbToLin (v[pmDriveLevel]), pBl = pmDrv ? v[pmBlend] * 0.01f : 0.0f, pMa = dbToLin (v[pmMaster]);

            // crossover
            const bool xdEn = v[xdOn] > 0.5f;
            const float f1 = v[xdLowFreq], f2 = juce::jmax (v[xdHighFreq], f1 * 1.25f);
            auto lr4 = [this] (Lr4& l, bool hp, float f)
            {
                if (hp) l.a.highPass (sr, f); else l.a.lowPass (sr, f);
                l.b.b0 = l.a.b0; l.b.b1 = l.a.b1; l.b.b2 = l.a.b2; l.b.a1 = l.a.a1; l.b.a2 = l.a.a2;   // solo coefficienti: lo stato resta
            };
            lr4 (xLow1, false, f1); lr4 (xHigh1, true, f1);
            lr4 (xMid2, false, f2); lr4 (xHigh2, true, f2);
            lr4 (xApL, false, f2);  lr4 (xApH, true, f2);
            const float lc = v[xdLowComp] * 0.01f;
            const float xThr = -6.0f - lc * 30.0f, xRatio = 2.0f + lc * 8.0f;
            const float xAtk = std::exp (-1.0f / (0.006f * (float) sr)), xRel = std::exp (-1.0f / (0.12f * (float) sr));
            const float xMk = 0.5f * (-xThr) * (1.0f - 1.0f / xRatio) * (lc > 0.01f ? 1.0f : 0.0f);
            const float xLo = dbToLin (v[xdLowLevel]), xMd = dbToLin (v[xdMidLevel]), xHi = dbToLin (v[xdHighLevel]), xMa = dbToLin (v[xdMaster]);
            const float hd = v[xdHighDrive] * 0.01f, xG = 1.0f + 20.0f * hd * std::sqrt (hd), xMk2 = 1.0f / std::sqrt (xG);
            const int xModel = juce::jlimit (0, 5, (int) v[xdModel]);
            const int ySrc = (int) v[ySource];

            for (int i = 0; i < len; ++i)
            {
                const size_t idx = (size_t) (base + pos + i);
                const float x = (ch1 ? 0.5f * (ch0[idx] + ch1[idx]) : ch0[idx]) * inG;

                // ---- primo pedale: compressore e poi pitch shifter, in serie
                float z = x;
                if (cOn) z = zoomComp.process (z, cThr, cRatio, cAtk, cRel, cMake);
                pitchDry[(size_t) pitchDryW] = z; pitchDryW = (pitchDryW + 1) & pitchDryMask;
                const float wet = pitch.process (z, pRatio);
                if (pitchEnabled)
                {
                    const float dry = pitchDry[(size_t) ((pitchDryW - 1 - pLat) & pitchDryMask)];
                    z = wet * pMix + dry * (1.0f - pMix);
                }

                // ---- driver DI (alimenta il canale blu e, se scelto, il giallo)
                float dd = z;
                if (ddEn)
                {
                    const float s = f_ddTreble.process (f_ddMid.process (f_ddBass.process (z)));
                    float sat = ddSat.process (s * ddG, 0) * ddMk;
                    sat = f_ddPres.process (sat);
                    dd = (s * (1.0f - ddBl) + sat * ddBl) * ddLv;
                }

                // ---- CANALE BLU: pre a due canali
                float blue = 0.0f;
                if (! pmMuted)
                {
                    float s = dd * pmGn;
                    if (v[pmComp] > 0.5f) s = pmCompor.process (s, pmThr, 3.0f, pmAtk, pmRel, pmMk);
                    s = f_pmTreble.process (f_pmMid.process (f_pmNotch.process (f_pmBass.process (s))));
                    float drv = 0.0f;
                    if (pmDrv) drv = f_pmTone.process (pmSat.process (f_pmHp.process (s) * pG, 0) * pMk2) * pDl;
                    blue = (s * (1.0f - 0.5f * pBl) + drv * pBl) * pMa;
                }

                // ---- CANALE ROSSO: crossover (bassi compressi e puliti, alti distorti)
                float red = z;
                if (xdEn)
                {
                    const float low1 = xLow1.process (z);
                    const float rest = xHigh1.process (z);
                    const float mid = xMid2.process (rest);
                    const float high = xHigh2.process (rest);
                    const float lowAp = xApL.process (low1) + xApH.process (low1);     // compensazione di fase del secondo crossover
                    const float lowC = xdLowCompor.process (lowAp, xThr, xRatio, xAtk, xRel, xMk) * xLo;
                    const float hiD = xdSat.process (high * xG, xModel) * xMk2 * xHi;
                    red = (lowC + mid * xMd + hiD) * xMa;
                    lvlHigh.store (0.99f * lvlHigh.load() + 0.01f * std::abs (hiD) * 4.0f);
                }

                // ---- CANALE GIALLO: DI
                const float yel = ySrc == 0 ? z : (ySrc == 1 ? dd : 0.5f * (z + dd));

                bBlue[pos + i] = blue; bRed[pos + i] = red; bYel[pos + i] = yel;
            }
            pos += len;
        }
        grComp = zoomComp.gr; grLow = xdLowCompor.gr;

        // ---------------- passo B: cabinet (blu e rosso)
        float* arrs[2] = { bBlue, bRed };
        const int types[2] = { (int) raw (cabBlue), (int) raw (cabRed) };
        for (int c = 0; c < 2; ++c)
        {
            if (types[c] == 1 || types[c] == 2)
            {
                if (cab[(size_t) c].type != types[c]) cab[(size_t) c].setType (types[c], sr);
                for (int i = 0; i < sub; ++i) arrs[c][i] = cab[(size_t) c].process (arrs[c][i]);
            }
            else if (types[c] == 3)
            {
                float* ptrs[1] = { arrs[c] };
                juce::dsp::AudioBlock<float> blk (ptrs, 1, (size_t) sub);
                conv[c].process (juce::dsp::ProcessContextReplacing<float> (blk));
            }
        }

        // ---------------- passo C: mixer e uscita
        const bool anySolo = raw (blueSolo) > 0.5f || raw (redSolo) > 0.5f || raw (yellowSolo) > 0.5f;
        auto chanGain = [&] (int lvl, int mute, int solo, int phase)
        {
            const bool audible = anySolo ? raw (solo) > 0.5f : raw (mute) < 0.5f;
            const float L = smooth[(size_t) lvl].getCurrentValue();
            return audible && L > -59.5f ? dbToLin (L) * (raw (phase) > 0.5f ? -1.0f : 1.0f) : 0.0f;
        };
        const float gB = chanGain (blueLevel, blueMute, blueSolo, bluePhase);
        const float gR = chanGain (redLevel, redMute, redSolo, redPhase);
        const float gY = chanGain (yellowLevel, yellowMute, yellowSolo, yellowPhase);
        const float gM = dbToLin (smooth[(size_t) master].getCurrentValue());

        for (int i = 0; i < sub; ++i)
        {
            const float b = bBlue[i] * gB, r = bRed[i] * gR, y = bYel[i] * gY;
            pkB = juce::jmax (pkB, std::abs (b)); pkR = juce::jmax (pkR, std::abs (r)); pkY = juce::jmax (pkY, std::abs (y));
            float o = (b + r + y) * gM;
            if (! (std::abs (o) < 8.0f)) o = 0.0f;
            o = softLimit (o);
            pkBus = juce::jmax (pkBus, std::abs (o));
            const size_t idx = (size_t) (base + i);
            ch0[idx] = o;
            if (ch1) ch1[idx] = o;
        }
    }

    meterBlue = pkB; meterRed = pkR; meterYellow = pkY; meterBus = pkBus;
}

//==============================================================================
juce::AudioProcessorEditor* RigProcessor::createEditor() { return new RigEditor (*this); }

void RigProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    auto state = apvts.copyState();
    state.setProperty ("irBlue", irPath[0], nullptr);
    state.setProperty ("irRed", irPath[1], nullptr);
    if (auto xml = state.createXml()) copyXmlToBinary (*xml, dest);
}

void RigProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (apvts.state.getType()))
        {
            auto tree = juce::ValueTree::fromXml (*xml);
            apvts.replaceState (tree);
            for (int c = 0; c < 2; ++c)
            {
                const auto path = tree.getProperty (c == 0 ? "irBlue" : "irRed").toString();
                if (path.isNotEmpty()) loadIR (c, juce::File (path));
            }
        }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new RigProcessor(); }
