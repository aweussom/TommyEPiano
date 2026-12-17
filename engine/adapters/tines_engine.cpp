// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Michi71
// Changed 2026-12-17 for the Tommy instruments (common/UPSTREAM.md)
// tines_engine.cpp - the Rhodes engine behind tw::engines::SoundEngine; built with pmp renamed to pmp_tines
#include <sound_engine.h>

#include <core/engine.h>

#include <algorithm>

namespace tw::engines
{
namespace
{
    constexpr double kRate = 44100.0; // the calibration rate of the presets (auto-voicing, the A/B against the recordings)

    class TinesEngine final : public SoundEngine
    {
    public:
        explicit TinesEngine (const pmp::Params& p) : engine_ (p) {} // prepared at 44.1 kHz

        double rateFor (double) const override { return kRate; }
        void prepare (double rate) override
        {
            if (rate != engine_.sampleRate())
                engine_.setSampleRate (rate);
        }
        void noteOn (int, int note, int velocity) override { engine_.noteOn (note, velocity); }
        void noteOff (int, int note) override { engine_.noteOff (note); }
        void controller (int cc, int value) override { engine_.processMidiController (cc, value); }
        void allNotesOff() override { engine_.allNotesOff(); }
        void process (float* left, float* right, int frames) override // the engine is mono
        {
            engine_.process (left, frames);
            std::copy_n (left, frames, right);
        }
        int activeKeys() const override { return engine_.activeKeys(); }
        int lowestKey() const override { return pmp::kFirstKey; }
        int highestKey() const override { return pmp::kLastKey; }

    private:
        pmp::Engine engine_;
    };
} // namespace

std::unique_ptr<SoundEngine> createTinesEngine (const Setup& setup, std::string* error)
{
    pmp::Params p;
    if (!p.loadPreset (setup.preset, error))
        return nullptr;
    auto v = [&setup] (const char* id) { return setup.value (id); };
    p.voicing.hammerHardness = v ("voicing_hardness");
    p.voicing.hammerMass = v ("voicing_hammer_mass");
    p.voicing.strikePoint = v ("voicing_strike_point");
    p.voicing.tineGauge = v ("voicing_gauge");
    p.voicing.pickupGap = v ("voicing_pickup_gap");
    p.voicing.pickupOffset = v ("voicing_pickup_offset");
    p.voicing.tonebarDetune = v ("voicing_tonebar_detune");
    p.voicing.damperRelease = v ("voicing_damper_release");
    if (!setup.strikeScatter)
        p.humanSpeed = 0.0f;
    // A harder or heavier hammer on a thinner tine stiffens the contact beyond what the engine's two sub-steps per sample
    // integrate: combined extremes ran away to inf (and a NaN reed position indexes the Wurlitzer's pickup table out of
    // bounds on x86). Within the plugin's ranges (mass up to +100 %, gauge down to -30 %) eight sub-steps keep every corner
    // finite; 32 leave a margin of four for other compilers and maths libraries. Neutral and softer voicings keep the
    // calibrated two, so the instruments as calibrated are unchanged.
    if (v ("voicing_hardness") > 0.0f || v ("voicing_hammer_mass") > 0.0f || v ("voicing_gauge") < 0.0f)
        p.hammerSubsteps = std::max (p.hammerSubsteps, 32.0f);
    p.trimDb += float (setup.trimDb);
    p.maxVoices = float (std::max (0, setup.maxVoices));
    return std::make_unique<TinesEngine> (p);
}
} // namespace tw::engines
