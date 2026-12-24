#pragma once
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <cmath>
#include <vector>

struct ReverbParams { float mix, decay, preDelay, damping, highCut, lowCut, size, width, gate; };

struct Delay {
    std::vector<float> b; int w = 0;
    void prepare (int n) { b.assign ((size_t) n + 4, 0.0f); w = 0; }
    void push (float x) { b[(size_t) w] = x; if (++w == (int) b.size()) w = 0; }
    float read (float d) const {                       // d >= 1, interpolado
        float p = (float) w - d; const int n = (int) b.size();
        while (p < 0) p += (float) n;
        int i = (int) p; const float f = p - (float) i; i %= n;
        return b[(size_t) i] + f * (b[(size_t) ((i + 1) % n)] - b[(size_t) i]);
    }
};

// FDN de 8 lineas con matriz Hadamard, difusion de entrada y modulacion suave
class ReverbEngine {
public:
    void prepare (double sampleRate, int blockSize, const ReverbParams& p) {
        fs = (float) sampleRate;
        for (auto& d : lines) d.prepare ((int) (0.2f * fs));
        for (auto& d : pre)   d.prepare ((int) (0.26f * fs));
        for (int c = 0; c < 2; ++c)
            for (int i = 0; i < 4; ++i) {
                apLen[c][i] = apMs[i] * (c ? 1.13f : 1.0f) * 0.001f * fs;
                ap[c][i].prepare ((int) apLen[c][i] + 2);
            }
        juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) blockSize, 2 };
        lc.prepare (spec); hc.prepare (spec);
        lc.setType (juce::dsp::StateVariableTPTFilterType::highpass);
        hc.setType (juce::dsp::StateVariableTPTFilterType::lowpass);
        for (auto* s : { &mix, &preS, &size, &width, &decay, &damp }) s->reset (sampleRate, 0.08);
        set (p, true); reset();
    }
    void reset() {
        for (auto& d : lines) std::fill (d.b.begin(), d.b.end(), 0.0f);
        for (auto& d : pre)   std::fill (d.b.begin(), d.b.end(), 0.0f);
        for (auto& c : ap) for (auto& d : c) std::fill (d.b.begin(), d.b.end(), 0.0f);
        lp.fill (0); lc.reset(); hc.reset(); env = 0; gateGain = 1; held = 0;
    }
    void set (const ReverbParams& p, bool now = false) {
        auto to = [now] (juce::SmoothedValue<float>& s, float v) { if (now) s.setCurrentAndTargetValue (v); else s.setTargetValue (v); };
        to (mix, p.mix * 0.01f); to (preS, juce::jmax (1.0f, p.preDelay * 0.001f * fs));
        to (size, p.size); to (width, p.width * 0.01f); to (decay, p.decay); to (damp, p.damping * 0.01f);
        hc.setCutoffFrequency (juce::jmin (p.highCut, fs * 0.45f));
        lc.setCutoffFrequency (p.lowCut);
        gateMs = p.gate;
    }
    void process (float* L, float* R, int n) {          // R puede ser nullptr (mono)
        for (int s = 0; s < n; ++s) {
            const float inL = L[s], inR = R ? R[s] : inL;
            const float pd = preS.getNextValue(), sz = size.getNextValue(), t60 = decay.getNextValue();
            const float a = std::exp (-juce::MathConstants<float>::twoPi * 18000.0f * std::pow (0.08f, damp.getNextValue()) / fs);
            float in[2] = { inL, inR };
            for (int c = 0; c < 2; ++c) {
                pre[c].push (in[c]);
                float x = pre[c].read (pd);
                for (int i = 0; i < 4; ++i) {             // difusores all-pass
                    const float d = ap[c][i].read (apLen[c][i]);
                    const float v = x + 0.62f * d;
                    ap[c][i].push (v); x = d - 0.62f * v;
                }
                in[c] = x;
            }
            phase += 0.55f / fs; if (phase >= 1.0f) phase -= 1.0f;
            std::array<float, 8> y;
            for (int i = 0; i < 8; ++i) {
                const float len = lineMs[i] * 0.001f * fs * sz;
                const float mod = 0.00012f * fs * std::sin (juce::MathConstants<float>::twoPi * (phase + (float) i * 0.125f));
                const float out = lines[(size_t) i].read (len + mod);
                lp[(size_t) i] = (1.0f - a) * out + a * lp[(size_t) i] + 1.0e-20f;
                y[(size_t) i] = lp[(size_t) i] * std::pow (10.0f, -3.0f * len / (t60 * fs));
            }
            float wl = 0, wr = 0;
            for (int i = 0; i < 8; ++i) {
                wl += y[(size_t) i] * ((i & 2) ? -1.0f : 1.0f);
                wr += y[(size_t) i] * ((i & 1) ? -1.0f : 1.0f);
            }
            for (int h = 1; h < 8; h *= 2)                // Hadamard rapida
                for (int i = 0; i < 8; ++i)
                    if (! (i & h)) { const float u = y[(size_t) i], v = y[(size_t) (i + h)]; y[(size_t) i] = u + v; y[(size_t) (i + h)] = u - v; }
            for (int i = 0; i < 8; ++i)
                lines[(size_t) i].push (y[(size_t) i] * 0.35355339f + in[i & 1] * 0.5f);

            wl = hc.processSample (0, lc.processSample (0, wl * 0.45f));
            wr = hc.processSample (1, lc.processSample (1, wr * 0.45f));

            if (gateMs > 0) {                             // reverb con puerta
                const float level = std::max (std::abs (inL), std::abs (inR));
                env = std::max (level, env * std::exp (-1.0f / (0.01f * fs)));
                if (env > 0.02f) held = (int) (gateMs * 0.001f * fs); else if (held > 0) --held;
                gateGain += ((held > 0 ? 1.0f : 0.0f) - gateGain) * (1.0f - std::exp (-1.0f / (0.004f * fs)));
                wl *= gateGain; wr *= gateGain;
            }
            const float w = width.getNextValue(), mid = 0.5f * (wl + wr), side = 0.5f * (wl - wr) * w;
            wl = mid + side; wr = mid - side;
            const float m = mix.getNextValue();
            const float dry = std::cos (m * juce::MathConstants<float>::halfPi), wet = std::sin (m * juce::MathConstants<float>::halfPi);
            L[s] = inL * dry + (R ? wl : mid) * wet;
            if (R) R[s] = inR * dry + wr * wet;
        }
    }
private:
    static constexpr float lineMs[8] = { 29.7f, 37.1f, 41.1f, 43.7f, 53.3f, 61.9f, 71.3f, 79.9f };
    static constexpr float apMs[4] = { 4.7f, 3.6f, 12.7f, 9.3f };
    float fs = 44100, apLen[2][4] {}, phase = 0, env = 0, gateGain = 1, gateMs = 0; int held = 0;
    std::array<Delay, 8> lines; Delay pre[2], ap[2][4]; std::array<float, 8> lp {};
    juce::dsp::StateVariableTPTFilter<float> lc, hc;
    juce::SmoothedValue<float> mix, preS, size, width, decay, damp;
};
