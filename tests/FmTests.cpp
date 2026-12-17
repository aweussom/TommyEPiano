// SPDX-License-Identifier: GPL-3.0-or-later
// FmTests.cpp - the FM pianos (engine/adapters/fm_engine.cpp): tuning, touch, brightness, decay, pedals, folding
#include "../../../common/tests/TestHelpers.h"

using namespace tommy_test;

#include <catch2/catch_test_macros.hpp>
#include <juce_dsp/juce_dsp.h>

#include <cmath>

namespace
{
using juce::MidiMessage;
Event on (double at, int note, int velocity = 100) { return { at, MidiMessage::noteOn (1, note, juce::uint8 (velocity)) }; }
Event off (double at, int note) { return { at, MidiMessage::noteOff (1, note) }; }
Event cc (double at, int number, int value) { return { at, MidiMessage::controllerEvent (1, number, value) }; }

void ready (PluginProcessor& p, const char* instrument)
{
    start (p, 48000.0);
    REQUIRE (waitForInstrument (p));
    setParam (p, "instrument", float (tw::instrumentIndex (instrument)));
    setParam (p, "humanize", 0.0f);
    REQUIRE (waitForInstrument (p));
    render (p, 0.5, {});
}
double level (const Audio& a, double from, double to)
{
    double sum = 0;
    for (auto i = size_t (from * 48000); i < size_t (to * 48000); ++i)
        sum += double (a.left[i]) * a.left[i] + double (a.right[i]) * a.right[i];
    return 10.0 * std::log10 (sum / ((to - from) * 96000) + 1e-15);
}
Audio play (PluginProcessor& p, std::vector<Event> events, double seconds)
{
    auto a = render (p, seconds, events);
    render (p, 1.5, { cc (0.0, 64, 0), { 0.0, MidiMessage::allNotesOff (1) } });
    return a;
}
constexpr int kOrder = 15, kSize = 1 << kOrder;
std::vector<float> spectrum (const Audio& a, double from) // power, 1.46 Hz a bin
{
    std::vector<float> x (2 * kSize, 0.0f);
    for (int i = 0; i < kSize; ++i)
        x[size_t (i)] = a.left[size_t (from * 48000) + size_t (i)] + a.right[size_t (from * 48000) + size_t (i)];
    juce::dsp::WindowingFunction<float> (kSize, juce::dsp::WindowingFunction<float>::blackmanHarris).multiplyWithWindowingTable (x.data(), kSize);
    juce::dsp::FFT (kOrder).performFrequencyOnlyForwardTransform (x.data());
    x.resize (kSize / 2);
    for (auto& v : x)
        v *= v;
    return x;
}
double hertz (int note) { return 440.0 * std::pow (2.0, (note - 69) / 12.0); }
double overtones (const std::vector<float>& s, double f) // all above the fundamental against it, dB
{
    const double bin = 48000.0 / kSize;
    double low = 0, high = 0;
    for (size_t i = 10; i < s.size(); ++i)
        (double (i) * bin < 1.5 * f ? low : high) += s[i];
    return 10.0 * std::log10 (high / low);
}
constexpr const char* kAll[] { "fm_dx", "fm_tx", "fm_bells" };
} // namespace

TEST_CASE ("FM: in tune, and nothing folds back among the partials", "[fm]")
{
    for (const auto* id : kAll)
    {
        PluginProcessor p;
        ready (p, id);
        for (const int note : { 45, 69, 88, 96, 104 })
        {
            const auto s = spectrum (play (p, { on (0.0, note, 127) }, 1.0), 0.05);
            const double bin = 48000.0 / kSize, f = hertz (note);
            double up = 0, down = 0, between = 0, all = 0;
            for (size_t i = 8; i < s.size(); ++i)
            {
                const double h = double (i) * bin / f, far = std::abs (h - std::round (h)) * f;
                all += s[i];
                if (far > std::max (12.0, 0.02 * f * h))
                    between += s[i];
                if (std::abs (double (i) * bin - f) < 10.0)
                    up += double (i) * bin * s[i], down += s[i];
            }
            const double cents = 1200.0 * std::log2 (up / down / f), folded = 10.0 * std::log10 (between / all + 1e-15);
            WARN (id << " note " << note << ": " << cents << " cents, between the partials " << folded << " dB");
            CHECK (std::abs (cents) < 4.0);
            CHECK (folded < -50.0);
        }
    }
}

TEST_CASE ("FM: a harder touch is louder and brighter, without jumps", "[fm]")
{
    for (const auto* id : kAll)
    {
        PluginProcessor p;
        ready (p, id);
        for (const int note : { 36, 60, 84 })
        {
            double last = 0, least = 100, most = -100;
            for (int v = 8; v <= 127; v += 7)
            {
                const double now = level (play (p, { on (0.0, note, v) }, 0.5), 0.0, 0.5);
                if (v > 8)
                    least = std::min (least, now - last), most = std::max (most, now - last);
                last = now;
            }
            const double soft = overtones (spectrum (play (p, { on (0.0, note, 30) }, 1.0), 0.0), hertz (note)), hard = overtones (spectrum (play (p, { on (0.0, note, 120) }, 1.0), 0.0), hertz (note));
            WARN (id << " note " << note << ": steps of 7 " << least << " to " << most << " dB, to " << last << "; overtones " << soft << " to " << hard << " dB");
            CHECK (least > 0.0);
            CHECK (most < 8.0);
            CHECK (hard > soft + 3.0);
        }
    }
}

TEST_CASE ("FM: notes die away, the key damps them, the pedal holds them", "[fm]")
{
    for (const auto* id : kAll)
    {
        PluginProcessor p;
        ready (p, id);
        const auto held = play (p, { on (0.0, 60) }, 8.0);
        const double start = level (held, 0.05, 0.3);
        WARN (id << ": C4 held, dB under the strike at 1, 3 and 7 s: " << level (held, 1, 1.2) - start << ", " << level (held, 3, 3.2) - start << ", " << level (held, 7, 7.2) - start);
        double rise = -100; // the beating of the pairs
        for (double s = 0.3; s < 4.0; s += 0.1)
            rise = std::max (rise, level (held, s + 0.1, s + 0.2) - level (held, s, s + 0.1));
        WARN (id << ": the largest rise in a tenth of a second " << rise << " dB");
        CHECK (rise < 2.0);
        CHECK (level (held, 3, 3.2) < start - 12.0);
        CHECK (level (held, 3, 3.2) > start - 45.0);
        const auto damped = play (p, { on (0.0, 60), off (0.5, 60) }, 1.5), pedal = play (p, { cc (0.0, 64, 127), on (0.01, 60), off (0.5, 60) }, 1.5);
        CHECK (level (damped, 1.1, 1.4) < start - 60.0);
        CHECK (std::abs (level (pedal, 1.1, 1.4) - level (held, 1.1, 1.4)) < 1.0);
    }
}

TEST_CASE ("Layers: the balance goes from the Rhodes to FM, and the two do not cancel", "[fm]")
{
    auto strike = [] (const char* instrument, float balance, int note) {
        PluginProcessor p;
        ready (p, instrument);
        setParam (p, "voicing_balance", balance);
        REQUIRE (waitForInstrument (p));
        render (p, 0.5, {});
        return play (p, { on (0.0, note) }, 4.5);
    };
    for (const int note : { 41, 48, 55, 60, 65, 72, 79, 84 })
    {
        const auto rhodes = strike ("mark1", 0, note), fm = strike ("rhodes_fm", 100, note), both = strike ("rhodes_fm", 0, note);
        CHECK (std::abs (level (strike ("rhodes_fm", -100, note), 0, 1) - level (rhodes, 0, 1) - 1.0) < 0.5);
        double dip = 100; // against the two added without regard to phase
        for (double s = 0; s < 4.0; s += 0.1)
            dip = std::min (dip, level (both, s, s + 0.1) - 10.0 * std::log10 (0.5 * std::pow (10.0, level (rhodes, s, s + 0.1) / 10) + 0.5 * std::pow (10.0, level (fm, s, s + 0.1) / 10)));
        WARN ("note " << note << ": Rhodes " << level (rhodes, 0, 1) << ", FM " << level (fm, 0, 1) << ", both " << level (both, 0, 1) << " dB; deepest dip " << dip << " dB");
        CHECK (dip > -8.0);
    }
}
