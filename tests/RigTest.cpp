#include "RigProcessor.h"
#include <chrono>
#include <fstream>
#include <iostream>
#include <functional>

static const double sr = 48000.0;
static float dbOf (double x) { return (float) (20.0 * std::log10 (x + 1e-12)); }
static void setP (RigProcessor& p, const char* id, float plain) { auto* q = p.apvts.getParameter (id); q->setValueNotifyingHost (q->convertTo0to1 (plain)); }

static double toneAmp (const std::vector<float>& x, int start, int n, double f)
{
    double re = 0, im = 0, sw = 0;
    for (int i = 0; i < n; ++i)
    {
        const double w = 0.5 - 0.5 * std::cos (2 * juce::MathConstants<double>::pi * i / (n - 1));
        const double ph = 2 * juce::MathConstants<double>::pi * f * (start + i) / sr;
        re += x[(size_t) (start + i)] * w * std::cos (ph); im += x[(size_t) (start + i)] * w * std::sin (ph); sw += w;
    }
    return 2.0 * std::sqrt (re * re + im * im) / sw;
}

static std::vector<float> sines (int n, std::initializer_list<std::pair<double, double>> comps)   // (frequenza, ampiezza)
{
    std::vector<float> v ((size_t) n, 0.0f);
    for (int i = 0; i < n; ++i) { double s = 0; for (auto& c : comps) s += c.second * std::sin (2 * juce::MathConstants<double>::pi * c.first * i / sr); v[(size_t) i] = (float) s; }
    return v;
}

static std::vector<float> run (RigProcessor& p, const std::vector<float>& in, int block = 256, int ch = 1)
{
    const int total = (int) in.size();
    juce::AudioBuffer<float> buf (ch, total);
    for (int c = 0; c < ch; ++c) std::copy (in.begin(), in.end(), buf.getWritePointer (c));
    juce::MidiBuffer mb;
    for (int pos = 0; pos < total; pos += block)
    { juce::AudioBuffer<float> blk (buf.getArrayOfWritePointers(), ch, pos, juce::jmin (block, total - pos)); p.processBlock (blk, mb); }
    return std::vector<float> (buf.getReadPointer (0), buf.getReadPointer (0) + total);
}

static std::unique_ptr<RigProcessor> make (std::function<void (RigProcessor&)> cfg = {}, double rate = sr, int block = 256, int ch = 1)
{
    auto p = std::make_unique<RigProcessor>();
    p->setPlayConfigDetails (ch, ch, rate, block);
    p->prepareToPlay (rate, block);
    if (cfg) cfg (*p);
    return p;
}

// tutti i livelli a 0 dB, solo il canale scelto (0 blu, 1 rosso, 2 giallo) e comp/pitch spenti
static void only (RigProcessor& p, int ch)
{
    setP (p, "blueLevel", 0); setP (p, "redLevel", 0); setP (p, "yellowLevel", 0); setP (p, "master", 0);
    setP (p, "compOn", 0); setP (p, "pitchOn", 0);
    setP (p, ch == 0 ? "blueSolo" : ch == 1 ? "redSolo" : "yellowSolo", 1);
}

// guadagno (dB) misurato a una frequenza con un'ampiezza data
static float gainAt (std::function<void (RigProcessor&)> cfg, double f, double amp)
{
    auto p = make (cfg);
    auto in = sines ((int) sr, { { f, amp } });
    auto out = run (*p, in);
    return dbOf (toneAmp (out, 24000, 16384, f) / amp);
}

static double estPitch (const float* x, int N, double fmin, double fmax)
{
    const int lagMin = (int) std::floor (sr / fmax) - 1, lagMax = (int) std::ceil (sr / fmin) + 1, M = N - lagMax - 2;
    std::vector<double> r ((size_t) lagMax + 2, 0.0);
    double e0 = 0; for (int i = 0; i < M; ++i) e0 += (double) x[i] * x[i];
    if (e0 < 1e-9) return 0.0;
    for (int lag = lagMin; lag <= lagMax + 1; ++lag)
    { double s = 0, e1 = 0; for (int i = 0; i < M; ++i) { s += (double) x[i] * x[i + lag]; e1 += (double) x[i + lag] * x[i + lag]; } r[(size_t) lag] = s / std::sqrt (e0 * e1 + 1e-18); }
    double gm = 0; for (int lag = lagMin; lag <= lagMax; ++lag) gm = juce::jmax (gm, r[(size_t) lag]);
    for (int lag = lagMin + 1; lag <= lagMax; ++lag)
        if (r[(size_t) lag] >= 0.9 * gm && r[(size_t) lag] >= r[(size_t) lag - 1] && r[(size_t) lag] >= r[(size_t) lag + 1])
        {
            const double a = r[(size_t) lag - 1], b = r[(size_t) lag], c = r[(size_t) lag + 1], den = a + c - 2 * b;
            return sr / (lag + (std::abs (den) > 1e-12 ? 0.5 * (a - c) / den : 0.0));
        }
    return 0.0;
}

int main()
{
    juce::ScopedJuceInitialiser_GUI init;
    int failures = 0;
    auto check = [&] (bool ok, const juce::String& m) { if (! ok) { ++failures; std::cout << "  FAIL: " << m << std::endl; } };

    //-------------------------------------------------------------------------
    std::cout << "== 1) Crossover (canale rosso): le tre bande sommate devono dare risposta piatta ==\n";
    {
        auto cfg = [] (RigProcessor& p) { only (p, 1); setP (p, "xdModel", 4); setP (p, "xdLowComp", 0); setP (p, "xdLowLevel", 0); setP (p, "xdMidLevel", 0); setP (p, "xdHighLevel", 0); setP (p, "xdHighDrive", 0); setP (p, "xdMaster", 0); };
        float lo = 99, hi = -99;
        for (double f : { 40.0, 70.0, 120.0, 200.0, 300.0, 500.0, 800.0, 1500.0, 4000.0 })
        {
            const float g = gainAt (cfg, f, 0.01);
            std::cout << "  " << f << " Hz: " << g << " dB\n";
            lo = juce::jmin (lo, g); hi = juce::jmax (hi, g);
        }
        check (hi - lo < 0.8f, "risposta del crossover non piatta");
    }

    std::cout << "\n== 2) Canale rosso: bassi compressi e puliti, alti distorti ==\n";
    {
        auto base = [] (RigProcessor& p) { only (p, 1); setP (p, "xdModel", 4); setP (p, "xdLowLevel", 0); setP (p, "xdMidLevel", 0); setP (p, "xdHighLevel", 0); };
        const float lowNoComp = gainAt ([&] (RigProcessor& p) { base (p); setP (p, "xdLowComp", 0); setP (p, "xdHighDrive", 0); }, 80.0, 0.5);
        const float lowComp   = gainAt ([&] (RigProcessor& p) { base (p); setP (p, "xdLowComp", 100); setP (p, "xdHighDrive", 0); }, 80.0, 0.5);
        const float khzNoComp = gainAt ([&] (RigProcessor& p) { base (p); setP (p, "xdLowComp", 0); setP (p, "xdHighDrive", 0); }, 1000.0, 0.1);
        const float khzComp   = gainAt ([&] (RigProcessor& p) { base (p); setP (p, "xdLowComp", 100); setP (p, "xdHighDrive", 0); }, 1000.0, 0.1);
        std::cout << "  80 Hz: senza comp " << lowNoComp << " dB, con Low Comp 100% " << lowComp << " dB (riduzione " << lowNoComp - lowComp << " dB)\n";
        std::cout << "  1 kHz: senza comp " << khzNoComp << " dB, con Low Comp 100% " << khzComp << " dB\n";
        check (lowNoComp - lowComp > 3.0f, "Low Comp non comprime i bassi");
        check (std::abs (khzNoComp - khzComp) < 0.6f, "Low Comp tocca anche gli alti");

        // distorsione: armoniche di un tono basso (devono restare pulite) e di un tono acuto (devono comparire)
        auto harm = [&] (double f, float drive, int lowComp2) {
            auto p = make ([&] (RigProcessor& q) { base (q); setP (q, "xdHighDrive", drive); setP (q, "xdLowComp", (float) lowComp2); });
            auto out = run (*p, sines ((int) sr, { { f, 0.4 } }));
            const double a1 = toneAmp (out, 24000, 16384, f), a3 = toneAmp (out, 24000, 16384, 3 * f), a2 = toneAmp (out, 24000, 16384, 2 * f);
            return dbOf (juce::jmax (a2, a3) / a1);
        };
        const float hLow = harm (80.0, 100, 0), hHigh = harm (1200.0, 80, 0);
        std::cout << "  armoniche relative: tono 80 Hz con High Drive 100% " << hLow << " dB (pulito), tono 1.2 kHz con High Drive 80% " << hHigh << " dB (distorto)\n";
        check (hLow < -35.0f, "i bassi non restano puliti");
        check (hHigh > -25.0f, "gli alti non distorcono");
    }

    std::cout << "\n== 3) Driver DI e pre: curve di tono ==\n";
    {
        auto dd = [] (RigProcessor& p) { only (p, 2); setP (p, "ySource", 1); setP (p, "ddBlend", 0); setP (p, "ddLevel", 0); setP (p, "ddMid", 0); setP (p, "ddBass", 0); setP (p, "ddTreble", 0); };
        const float flat = gainAt (dd, 1000, 0.05);
        const float trb = gainAt ([&] (RigProcessor& p) { dd (p); setP (p, "ddTreble", 12); }, 8000, 0.05);
        const float bas = gainAt ([&] (RigProcessor& p) { dd (p); setP (p, "ddBass", 12); setP (p, "ddBassFreq", 1); }, 30, 0.05);
        std::cout << "  Driver: 1 kHz " << flat << " dB; treble +12 -> 8 kHz " << trb << " dB; bass +12 -> 30 Hz " << bas << " dB\n";
        check (trb - flat > 9.0f, "treble del driver");
        check (bas - flat > 8.0f, "bass del driver");

        auto pm = [] (RigProcessor& p) { only (p, 0); setP (p, "ddOn", 0); setP (p, "cabBlue", 0); setP (p, "pmDriveOn", 0); setP (p, "pmBass", 0); setP (p, "pmMid", 0); setP (p, "pmTreble", 0); setP (p, "pmComp", 0); setP (p, "pmGain", 0); setP (p, "pmMaster", 0); };
        const float f1 = gainAt (pm, 1000, 0.05);
        const float pb = gainAt ([&] (RigProcessor& p) { pm (p); setP (p, "pmBass", 12); }, 30, 0.05);
        const float pn = gainAt ([&] (RigProcessor& p) { pm (p); setP (p, "pmNotch", 100); }, 400, 0.05);
        const float pt = gainAt ([&] (RigProcessor& p) { pm (p); setP (p, "pmTreble", 12); setP (p, "pmTrebleFreq", 1); }, 10000, 0.05);
        std::cout << "  Pre: 1 kHz " << f1 << " dB; bass +12 a 30 Hz " << pb << " dB; notch 100% a 400 Hz " << pn << " dB; treble +12 a 10 kHz " << pt << " dB\n";
        check (pb - f1 > 8.0f, "bass del pre");
        check (f1 - pn > 8.0f, "notch del pre");
        check (pt - f1 > 8.0f, "treble del pre");
        auto mute = make ([&] (RigProcessor& p) { pm (p); setP (p, "pmMute", 1); });
        auto mo = run (*mute, sines ((int) sr, { { 220.0, 0.3 } }));
        float pk = 0; for (int i = 30000; i < 48000; ++i) pk = juce::jmax (pk, std::abs (mo[(size_t) i]));
        check (pk < 1e-6f, "Mute del pre non silenzia");

        // canale drive del pre
        auto drv = [&] (float d) { auto p = make ([&] (RigProcessor& q) { pm (q); setP (q, "pmDriveOn", 1); setP (q, "pmDrive", d); setP (q, "pmBlend", 100); setP (q, "pmLowCut", 100); });
                                    auto out = run (*p, sines ((int) sr, { { 1000.0, 0.3 } })); return dbOf (toneAmp (out, 24000, 16384, 3000.0) / toneAmp (out, 24000, 16384, 1000.0)); };
        std::cout << "  Drive del pre: 3a armonica a 1 kHz con drive 5% " << drv (5) << " dB, con 90% " << drv (90) << " dB\n";
        check (drv (90) > drv (5) + 10.0f, "il drive del pre non distorce di piu'");
    }

    //-------------------------------------------------------------------------
    std::cout << "\n== 4) Pitch shifter (-2 semitoni su un basso a 110 Hz) ==\n";
    {
        auto p = make ([] (RigProcessor& q) { only (q, 2); setP (q, "ySource", 0); setP (q, "pitchOn", 1); setP (q, "pitchShift", -2); setP (q, "pitchMix", 100); });
        auto in = sines ((int) (sr * 2), { { 110.0, 0.3 }, { 220.0, 0.15 }, { 330.0, 0.1 } });
        auto out = run (*p, in);
        juce::MessageManager::getInstance()->runDispatchLoopUntil (60);
        const double f = estPitch (out.data() + 60000, 8192, 60.0, 400.0);
        const double target = 110.0 * std::pow (2.0, -2.0 / 12.0);
        std::cout << "  frequenza in uscita " << f << " Hz (attesa " << target << ") -> errore " << 1200.0 * std::log2 (f / target) << " ct; latenza dichiarata " << p->getLatencySamples() << " campioni (" << p->getLatencySamples() * 1000.0 / sr << " ms)\n";
        check (std::abs (1200.0 * std::log2 (f / target)) < 8.0, "pitch non corretto");
        check (p->getLatencySamples() > 0, "latenza del pitch non dichiarata");
        // regolarita' dell'ampiezza (finestre di 20 ms)
        double lo = 1e9, hi = 0;
        for (int s = 60000; s + 960 < 90000; s += 480) { double e = 0; for (int i = 0; i < 960; ++i) e += (double) out[(size_t) (s + i)] * out[(size_t) (s + i)]; e = std::sqrt (e / 960); lo = juce::jmin (lo, e); hi = juce::jmax (hi, e); }
        std::cout << "  variazione di livello tra finestre: " << dbOf (hi / lo) << " dB\n";
        check (dbOf (hi / lo) < 6.0f, "troppa modulazione di livello");
    }
    {
        // spostamento 0: uscita = ingresso ritardato della latenza
        auto p = make ([] (RigProcessor& q) { only (q, 2); setP (q, "ySource", 0); setP (q, "pitchOn", 1); setP (q, "pitchShift", 0); });
        auto in = sines ((int) sr, { { 110.0, 0.3 }, { 330.0, 0.1 } });
        auto out = run (*p, in);
        juce::MessageManager::getInstance()->runDispatchLoopUntil (60);
        const int L = p->getLatencySamples();
        float md = 0; for (int i = 20000; i < 40000; ++i) md = juce::jmax (md, std::abs (out[(size_t) (i + L)] - in[(size_t) i]));
        std::cout << "  shift 0: differenza dall'ingresso ritardato = " << md << "\n";
        check (md < 0.02f, "shift 0 non trasparente");
        // spento: latenza 0
        auto q = make (); auto out2 = run (*q, in); juce::MessageManager::getInstance()->runDispatchLoopUntil (30);
        check (q->getLatencySamples() == 0, "latenza non zero con pitch spento");
    }

    //-------------------------------------------------------------------------
    std::cout << "\n== 5) Mixer: livelli, mute, solo, fase ==\n";
    {
        auto yel = [] (RigProcessor& p) { only (p, 2); setP (p, "ySource", 0); setP (p, "yellowLevel", -6); };
        auto p = make (yel);
        auto in = sines ((int) sr, { { 200.0, 0.4 } });
        auto out = run (*p, in);
        const double a = toneAmp (out, 24000, 16384, 200.0) / 0.4;
        std::cout << "  solo giallo a -6 dB: guadagno " << dbOf (a) << " dB\n";
        check (std::abs (dbOf (a) + 6.0f) < 0.3f, "livello del canale giallo");
        auto ph = make ([&] (RigProcessor& q) { yel (q); setP (q, "yellowPhase", 1); });
        auto o2 = run (*ph, in);
        double corr = 0, e1 = 0, e2 = 0; for (int i = 24000; i < 40000; ++i) { corr += in[(size_t) i] * o2[(size_t) i]; e1 += in[(size_t) i] * in[(size_t) i]; e2 += o2[(size_t) i] * o2[(size_t) i]; }
        std::cout << "  inversione di fase: correlazione " << corr / std::sqrt (e1 * e2) << "\n";
        check (corr / std::sqrt (e1 * e2) < -0.99, "fase non invertita");
        auto mu = make ([&] (RigProcessor& q) { only (q, 2); setP (q, "yellowSolo", 0); setP (q, "blueMute", 1); setP (q, "redMute", 1); setP (q, "yellowMute", 1); });
        auto o3 = run (*mu, in); float pk = 0; for (int i = 30000; i < 48000; ++i) pk = juce::jmax (pk, std::abs (o3[(size_t) i]));
        check (pk < 1e-6f, "tutti i canali in mute non danno silenzio");
        // i tre canali insieme non devono mai dare NaN e sommano
        auto all = make ([] (RigProcessor& q) { setP (q, "compOn", 1); });
        auto o4 = run (*all, sines ((int) sr, { { 60.0, 0.3 }, { 120.0, 0.2 }, { 900.0, 0.1 } }));
        float pk4 = 0; bool ok = true; for (float v : o4) { if (! std::isfinite (v)) ok = false; pk4 = juce::jmax (pk4, std::abs (v)); }
        std::cout << "  tre canali insieme (impostazioni di default): picco " << dbOf (pk4) << " dBFS\n";
        check (ok && pk4 <= 1.0f && pk4 > 0.01f, "somma dei tre canali");
    }

    //-------------------------------------------------------------------------
    std::cout << "\n== 6) Cabinet integrati e IR ==\n";
    {
        auto cab = [] (int t) { return [t] (RigProcessor& p) { only (p, 0); setP (p, "ddOn", 0); setP (p, "pmDriveOn", 0); setP (p, "pmBass", 0); setP (p, "pmMid", 0); setP (p, "pmTreble", 0); setP (p, "pmComp", 0); setP (p, "cabBlue", (float) t); }; };
        const float off1k = gainAt (cab (0), 1000, 0.05), off10k = gainAt (cab (0), 10000, 0.05), a10k = gainAt (cab (1), 10000, 0.05), a30 = gainAt (cab (1), 30, 0.05), off30 = gainAt (cab (0), 30, 0.05);
        const float b10k = gainAt (cab (2), 10000, 0.05);
        std::cout << "  senza cab: 10 kHz " << off10k - off1k << " dB rel. 1 kHz; Cab A: 10 kHz " << a10k - off1k << " dB, 30 Hz " << a30 - off30 << " dB; Cab B: 10 kHz " << b10k - off1k << " dB\n";
        check (a10k < off10k - 6.0f && a30 < off30 - 3.0f && b10k < off10k - 8.0f, "i cabinet non filtrano come previsto");

        // IR: risposta con due impulsi (0 e 200 campioni, rapporto 0.5)
        juce::File ir = juce::File::getSpecialLocation (juce::File::tempDirectory).getChildFile ("rig_test_ir.wav");
        ir.deleteFile();
        {
            juce::WavAudioFormat wav; auto* os = new juce::FileOutputStream (ir);
            std::unique_ptr<juce::AudioFormatWriter> w (wav.createWriterFor (os, sr, 1, 24, {}, 0));
            juce::AudioBuffer<float> b (1, 600); b.clear(); b.setSample (0, 0, 0.8f); b.setSample (0, 200, 0.4f);
            w->writeFromAudioSampleBuffer (b, 0, 600);
        }
        auto p = make ([] (RigProcessor& q) { only (q, 0); setP (q, "ddOn", 0); setP (q, "pmDriveOn", 0); setP (q, "pmBass", 0); setP (q, "pmMid", 0); setP (q, "pmTreble", 0); setP (q, "pmComp", 0); setP (q, "cabBlue", 3); });
        p->loadIR (0, ir);
        std::vector<float> dummy (512, 0.0f);
        for (int t = 0; t < 200 && p->irSize (0) <= 1; ++t) { run (*p, dummy); juce::Thread::sleep (20); }
        std::cout << "  IR caricata: " << p->irSize (0) << " campioni\n";
        check (p->irSize (0) > 1, "IR non caricata");
        run (*p, std::vector<float> ((size_t) sr, 0.0f));          // lascia assestare le rampe dei parametri
        std::vector<float> imp ((int) sr / 2, 0.0f); imp[1000] = 0.1f;
        auto out = run (*p, imp);
        int i1 = 0; float m1 = 0; for (int i = 0; i < (int) out.size(); ++i) if (std::abs (out[(size_t) i]) > m1) { m1 = std::abs (out[(size_t) i]); i1 = i; }
        float m2 = 0; int i2 = 0; for (int i = i1 + 100; i < i1 + 300; ++i) if (std::abs (out[(size_t) i]) > m2) { m2 = std::abs (out[(size_t) i]); i2 = i; }
        std::cout << "  picchi dell'uscita a " << i1 << " e " << i2 << " (distanza " << i2 - i1 << ", rapporto " << m2 / m1 << ")\n";
        check (std::abs ((i2 - i1) - 200) <= 1 && std::abs (m2 / m1 - 0.5f) < 0.08f, "convoluzione con IR");
        // stato con IR
        juce::MemoryBlock mbk; p->getStateInformation (mbk);
        auto p2 = make (); p2->setStateInformation (mbk.getData(), (int) mbk.getSize());
        for (int t = 0; t < 200 && p2->irSize (0) <= 1; ++t) { run (*p2, dummy); juce::Thread::sleep (20); }
        check (p2->irPath[0] == ir.getFullPathName() && p2->irSize (0) > 1, "stato dell'IR non ripristinato");
        ir.deleteFile();
    }

    //-------------------------------------------------------------------------
    std::cout << "\n== 7) Robustezza: sample rate, blocchi, mono/stereo, parametri casuali, segnali estremi ==\n";
    {
        juce::Random rnd (2026);
        int cases = 0, bad = 0;
        for (double rate : { 22050.0, 44100.0, 48000.0, 96000.0, 192000.0 })
            for (int bs : { 1, 7, 64, 480, 1024, 4096 })
                for (int ch : { 1, 2 })
                    for (int sig = 0; sig < 3; ++sig)
                    {
                        auto p = make ([&] (RigProcessor& q) {
                            for (int i = 0; i < rig::kNumParams; ++i)
                            {
                                const auto& d = rig::kDefs[i];
                                if (i == rig::bypass) continue;
                                const float r = rnd.nextFloat();
                                float v = d.type == rig::TFloat ? d.minV + r * (d.maxV - d.minV) : d.type == rig::TBool ? (r > 0.7f ? 1.0f : 0.0f) : std::floor (r * (d.maxV + 1.0f));
                                if (d.type == rig::TChoice && i == rig::cabBlue + 0) v = juce::jmin (v, 2.0f);       // niente IR (non caricata)
                                if (d.type == rig::TChoice && i == rig::cabRed) v = juce::jmin (v, 2.0f);
                                if (d.type == rig::TBool && (i >= rig::blueSolo && i <= rig::yellowSolo)) v = 0.0f;
                                setP (q, d.id, v);
                            }
                        }, rate, bs, ch);
                        const int total = (int) juce::jmin (rate, 30000.0);
                        std::vector<float> in ((size_t) total);
                        for (int i = 0; i < total; ++i)
                            in[(size_t) i] = sig == 0 ? (float) (0.7 * std::sin (2 * juce::MathConstants<double>::pi * (60 + 200.0 * i / total) * i / rate))
                                           : sig == 1 ? rnd.nextFloat() * 2 - 1 : (((i / 80) % 2) ? 1.0f : -1.0f);
                        auto out = run (*p, in, bs, ch);
                        bool ok = true; float pk = 0; for (float v : out) { if (! std::isfinite (v)) ok = false; pk = juce::jmax (pk, std::abs (v)); }
                        ++cases; if (! ok || pk > 1.0001f) { ++bad; check (false, "rate " + juce::String (rate) + " bs " + juce::String (bs) + " ch " + juce::String (ch) + " sig " + juce::String (sig)); }
                    }
        std::cout << "  " << cases << " configurazioni casuali, " << bad << " problemi\n";
    }

    //-------------------------------------------------------------------------
    std::cout << "\n== 8) Costo CPU (48 kHz, blocco 128, tutto attivo + pitch) ==\n";
    {
        auto p = make ([] (RigProcessor& q) { setP (q, "pitchOn", 1); setP (q, "pitchShift", -2); setP (q, "cabBlue", 1); setP (q, "cabRed", 2); setP (q, "ySource", 2); }, sr, 128);
        auto in = sines ((int) sr * 10, { { 55.0, 0.3 }, { 110.0, 0.2 }, { 330.0, 0.1 } });
        auto t0 = std::chrono::high_resolution_clock::now(); run (*p, in, 128);
        const double sec = std::chrono::duration<double> (std::chrono::high_resolution_clock::now() - t0).count();
        std::cout << "  10 s di audio in " << sec << " s -> CPU ~ " << sec * 10 << " % di un core\n";
        check (sec < 3.0, "troppo lento");
    }

    //-------------------------------------------------------------------------
    {   // schermata
        auto p = make ([] (RigProcessor& q) { setP (q, "compOn", 1); setP (q, "pitchOn", 1); setP (q, "pitchShift", -2); });
        run (*p, sines ((int) sr, { { 55.0, 0.4 }, { 110.0, 0.25 }, { 330.0, 0.15 } }));
        std::unique_ptr<juce::AudioProcessorEditor> ed (p->createEditor());
        ed->setSize (1200, 720);
        auto* te = dynamic_cast<juce::Timer*> (ed.get());
        for (int i = 0; i < 12; ++i) { run (*p, sines (4800, { { 55.0, 0.4 }, { 110.0, 0.25 } })); te->timerCallback(); }
        auto img = ed->createComponentSnapshot (ed->getLocalBounds(), true, 1.0f);
        juce::File f ("/home/claude/rig-ui.png"); f.deleteFile(); juce::FileOutputStream fo (f);
        if (fo.openedOk()) juce::PNGImageFormat().writeImageToStream (img, fo);
    }

    std::cout << "\n" << (failures == 0 ? "TUTTI I TEST SUPERATI" : (juce::String (failures) + " TEST FALLITI")) << std::endl;
    return failures == 0 ? 0 : 1;
}
