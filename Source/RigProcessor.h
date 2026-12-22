#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <atomic>
#include <vector>

namespace rig
{
    // Indice dei parametri (stesso ordine della tabella in RigProcessor.cpp)
    enum P
    {
        inGain, master,
        // blocco compressore + pitch shifter (primo pedale, in serie su tutti i canali)
        compOn, compSens, compRatio, compAttack, compRelease, compLevel, pitchOn, pitchShift, pitchMix,
        // driver DI
        ddOn, ddLevel, ddBlend, ddTreble, ddPresence, ddDrive, ddMid, ddBass, ddBassFreq, ddMidFreq,
        // pre a due canali (clean + drive)
        pmMute, pmDriveOn, pmGain, pmComp, pmBass, pmNotch, pmMid, pmMidFreq, pmTreble, pmTrebleFreq,
        pmDrive, pmLowCut, pmTone, pmDriveLevel, pmBlend, pmMaster,
        // crossover: bassi compressi e puliti, alti distorti
        xdOn, xdLowFreq, xdHighFreq, xdLowComp, xdLowLevel, xdMidLevel, xdHighLevel, xdHighDrive, xdModel, xdMaster,
        // cabinet e mixer
        cabBlue, cabRed, ySource, blueLevel, redLevel, yellowLevel,
        blueMute, redMute, yellowMute, blueSolo, redSolo, yellowSolo, bluePhase, redPhase, yellowPhase,
        bypass,
        kNumParams
    };

    enum Type { TFloat, TBool, TChoice };

    struct PDef
    {
        const char* id;
        const char* name;
        Type type;
        float minV, maxV, def, skew, step;
        const char* label;
        const char* choices;     // "a|b|c" per TChoice
    };

    extern const PDef kDefs[kNumParams];
    juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
}

//==============================================================================
class RigProcessor : public juce::AudioProcessor, private juce::AsyncUpdater
{
public:
    RigProcessor();
    ~RigProcessor() override = default;

    void prepareToPlay (double sampleRate, int maxBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "REBELS Rig"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 1.5; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return "Default"; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;
    juce::AudioProcessorParameter* getBypassParameter() const override { return bypassParam; }

    // IR cabinet: which 0 = blu, 1 = rosso
    void loadIR (int which, const juce::File& file);
    int irSize (int which) const { return (int) conv[which].getCurrentIRSize(); }
    juce::String irPath[2];

    juce::AudioProcessorValueTreeState apvts;

    // per l'interfaccia
    std::atomic<float> meterBlue { 0 }, meterRed { 0 }, meterYellow { 0 }, meterBus { 0 }, grComp { 0 }, grLow { 0 }, lvlHigh { 0 };

private:
    void handleAsyncUpdate() override { setLatencySamples (pendingLatency.load()); }

    // ---------------------------------------------------------------- DSP
    struct Biquad
    {
        float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, z1 = 0, z2 = 0;
        void reset() { z1 = z2 = 0; }
        float process (float x) noexcept { const float y = b0 * x + z1; z1 = b1 * x - a1 * y + z2; z2 = b2 * x - a2 * y; return y; }
        void set (float nb0, float nb1, float nb2, float a0, float na1, float na2) noexcept
        { const float i = 1.0f / a0; b0 = nb0 * i; b1 = nb1 * i; b2 = nb2 * i; a1 = na1 * i; a2 = na2 * i; }
        void highPass (double sr, float f, float q = 0.7071f) noexcept;
        void lowPass (double sr, float f, float q = 0.7071f) noexcept;
        void peak (double sr, float f, float q, float gainDb) noexcept;
        void lowShelf (double sr, float f, float gainDb) noexcept;
        void highShelf (double sr, float f, float gainDb) noexcept;
    };

    struct Lr4 { Biquad a, b; float process (float x) noexcept { return b.process (a.process (x)); } void reset() { a.reset(); b.reset(); } };

    struct Comp
    {
        float gr = 0;
        float process (float x, float thrDb, float ratio, float atkC, float relC, float makeupDb) noexcept;
    };

    struct Adaa
    {
        float x1 = 0, F1 = 0;
        float process (float x, int model) noexcept;
    };

    struct Pitch
    {
        std::vector<float> buf; int mask = 0, w = 0; float ph = 0.0f; int nw = 2048;
        void prepare (int window, int maxLen);
        float process (float x, float ratio) noexcept;
    };

    struct CabChain { Biquad f[5]; int type = -1; void setType (int t, double sr); float process (float x) noexcept; };

    static constexpr int kChunk = 32;
    static constexpr int kSub = 512;

    float raw (int i) const { return raws[(size_t) i]->load(); }

    std::array<std::atomic<float>*, rig::kNumParams> raws {};
    juce::AudioParameterBool* bypassParam = nullptr;
    std::array<juce::SmoothedValue<float>, rig::kNumParams> smooth;

    double sr = 44100.0;
    std::atomic<int> pendingLatency { 0 };
    int reportedLatency = 0;

    // stato
    Comp zoomComp, pmCompor, xdLowCompor;
    Pitch pitch;
    std::vector<float> pitchDry; int pitchDryW = 0, pitchDryMask = 0;
    Biquad f_ddBass, f_ddMid, f_ddTreble, f_ddPres;
    Adaa ddSat, pmSat, xdSat;
    Biquad f_pmBass, f_pmNotch, f_pmMid, f_pmTreble, f_pmHp, f_pmTone;
    Lr4 xLow1, xHigh1, xMid2, xHigh2, xApL, xApH;
    std::array<CabChain, 2> cab;
    juce::dsp::Convolution conv[2];
    float yellowHP = 0;
    int lastBassFreq = -1;

    // buffer di lavoro del sotto-blocco
    float bBlue[kSub], bRed[kSub], bYel[kSub];

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RigProcessor)
};
