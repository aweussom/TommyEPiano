// SPDX-License-Identifier: GPL-3.0-or-later
// fm_engine.cpp - FM electric pianos on msfa, the six-operator core of Dexed (Apache-2.0, engine/fm/msfa).
// The voices are our own, written as three pairs of operators in physical units; none is a factory patch of a synthesizer.
#include <sound_engine.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <memory>
#include <mutex>

#include "msfa/env.h"
#include "msfa/exp2.h"
#include "msfa/fm_core.h"
#include "msfa/sin.h"

namespace tw::engines
{
namespace
{
    constexpr double kRate = 44100.0; // msfa keeps its rate in globals: one rate for all instances
    constexpr int kLow = 21, kHigh = 108, kVoices = 64;

    // an operator that decays in two slopes, straight lines in dB
    struct Line
    {
        double fast, knee, slow; // dB a second, dB down where the slow one takes over, dB a second
    };
    // a sine (the carrier) whose phase another sine moves
    struct Pair
    {
        double ratio, cents, amplitude, touch; // touch: dB between velocity 127 and 32
        Line line;
        double modRatio, index, modTouch; // index: radians at velocity 127, C4
        Line modLine;
        double indexPerOctave; // dB, above C4 (below it a tenth of that the other way: more, and the fundamental goes)
    };
    struct Voicing
    {
        const char* id;
        std::array<Pair, 3> pairs; // the modulator of the third feeds back on itself
        int feedback;              // 0 none, 1 to 7
        double spread, pan;        // a second layer, weaker, this many cents off and this far to the right; 0: none
        double release;            // dB a second
    };
    // Pairs of one pitch beat against each other: the detuned one is the weakest, so a held note swells by a few dB and never vanishes
    constexpr Voicing kVoicings[] {
        { "fm_dx", { { { 1, 0, 0.30, 15, { 11, 14, 6 }, 14, 0.95, 19, { 60, 30, 25 }, -4 },
                         { 1, 0, 0.42, 16, { 9, 18, 5 }, 1, 2.30, 17, { 12, 12, 5 }, -5 },
                         { 1, 2.2, 0.16, 14, { 7, 16, 5 }, 1, 1.30, 12, { 9, 12, 5 }, -5 } } }, 5, 0, 0, 160 },
        { "fm_tx", { { { 1, 0, 0.26, 15, { 12, 14, 6 }, 14, 0.60, 19, { 55, 28, 25 }, -4 },
                         { 1, 0, 0.46, 15, { 8, 18, 5 }, 1, 1.95, 18, { 11, 14, 5 }, -5 },
                         { 2, -1.0, 0.10, 24, { 16, 18, 8 }, 1, 0.80, 14, { 14, 12, 6 }, -6 } } }, 3, 5, 0.7, 150 },
        { "fm_bells", { { { 4, 1.0, 0.13, 21, { 13, 16, 7 }, 14, 0.95, 14, { 35, 24, 14 }, -5 },
                            { 1, 0, 0.50, 15, { 8, 18, 5 }, 1, 1.60, 16, { 11, 12, 5 }, -5 },
                            { 1, -1.8, 0.15, 14, { 10, 16, 6 }, 7, 0.80, 14, { 28, 24, 16 }, -5 } } }, 0, 4, 0.7, 110 },
        // under a Rhodes (layer_engine.cpp): built on the octave, or the two fundamentals cancel each other
        { "fm_layer", { { { 2, 0, 0.17, 12, { 11, 14, 6 }, 14, 1.10, 16, { 50, 28, 25 }, -4 },
                            { 2, 0.8, 0.20, 15, { 8, 18, 5 }, 1, 1.50, 14, { 10, 14, 5 }, -4 },
                            { 3, -1.0, 0.09, 20, { 13, 18, 8 }, 1, 1.00, 14, { 14, 12, 6 }, -5 } } }, 3, 7, 0.7, 150 },
    };

    int rateOf (double dbPerSecond) // the DX rate, 0 to 99, nearest to a slope
    {
        const double wanted = dbPerSecond / 6.0206 * (1 << 24) * N / kRate;
        int best = 0;
        double least = 1e9;
        for (int q = 0; q < 64; ++q)
            if (const double d = std::abs (std::log (double ((4 + (q & 3)) << (2 + LG_N + (q >> 2))) / wanted)); d < least)
                least = d, best = q;
        return std::min (99, (best * 64 + 40) / 41);
    }
    void start (Env& env, double gain, const Line& line, double speed, double release)
    {
        const int rates[4] { 96, rateOf (line.fast * speed), rateOf (line.slow * speed), rateOf (release) };
        const int levels[4] { 99, std::clamp (int (std::lround (99 - line.knee / 0.75)), 0, 99), 0, 0 };
        const double level = (14.0 + std::log2 (std::max (gain, 1e-5))) * 256.0 + 224.0; // 256 steps an octave, Env::advance takes 224 off
        env.init (rates, levels, std::clamp (int (std::lround (level)), 0, 127 * 32), 0);
    }

    struct Note
    {
        int key = -1;
        bool down = false, sounding = false;
        unsigned age = 0;
        float gain = 1, fade = 0; // fade: taken off the gain every sample, for a note that gives way
        int blocks = 0, layers = 1;
        Env env[2][6];
        FmOpParams op[2][6];
        int32_t feedback[2][2];
    };

    class FmEngine final : public SoundEngine
    {
    public:
        FmEngine (const Setup& s, const Voicing& v) : voicing_ (v), trim_ (std::pow (10.0, s.trimDb / 20.0))
        {
            static std::once_flag once;
            std::call_once (once, [] { Exp2::init(); Sin::init(); Env::init_sr (kRate); });
            hard_ = s.value ("voicing_hardness") / 100.0;
            slower_ = 1.0 + s.value ("voicing_decay") / 100.0;
            damper_ = 1.0 + s.value ("voicing_damper_release") / 100.0;
            spread_ = voicing_.spread * (1.0 + s.value ("voicing_unison") / 100.0);
            stretch_ = s.value ("voicing_stretch");
            limit_ = s.maxVoices > 0 ? std::min (s.maxVoices, kVoices - 8) : kVoices - 8;
        }

        double rateFor (double) const override { return kRate; }
        void prepare (double) override {}

        void noteOn (int, int key, int velocity) override
        {
            if (key < kLow || key > kHigh)
                return;
            if (velocity <= 0)
                return noteOff (0, key);
            int playing = 0;
            Note *free = nullptr, *oldest = nullptr, *quietest = nullptr;
            for (auto& n : notes_)
            {
                if (!n.sounding)
                {
                    free = &n;
                    continue;
                }
                if (n.key == key && n.fade == 0)
                    giveWay (n);
                if (n.fade == 0)
                {
                    ++playing;
                    if (oldest == nullptr || n.age < oldest->age)
                        oldest = &n;
                }
                else if (quietest == nullptr || n.gain < quietest->gain)
                    quietest = &n;
            }
            if (playing >= limit_ && oldest != nullptr)
                giveWay (*oldest);
            begin (free != nullptr ? *free : quietest != nullptr ? *quietest : *oldest, key, velocity);
        }
        void noteOff (int, int key) override
        {
            for (auto& n : notes_)
                if (n.sounding && n.key == key && n.down)
                {
                    n.down = false;
                    if (!pedal_ && !held_[size_t (key)])
                        release (n);
                }
        }
        void controller (int cc, int value) override
        {
            if (cc == 64)
                pedal_ = value >= 64;
            else if (cc == 66)
            {
                const bool on = value >= 64;
                if (on && !sostenuto_)
                    for (const auto& n : notes_)
                        if (n.sounding && n.down)
                            held_[size_t (n.key)] = true;
                if (!on)
                    held_.fill (false);
                sostenuto_ = on;
            }
            else
                return;
            if (!pedal_)
                for (auto& n : notes_)
                    if (n.sounding && !n.down && !held_[size_t (n.key)])
                        release (n);
        }
        void allNotesOff() override
        {
            pedal_ = sostenuto_ = false;
            held_.fill (false);
            for (auto& n : notes_)
                if (n.sounding)
                {
                    n.down = false;
                    release (n);
                }
        }

        void process (float* left, float* right, int frames) override
        {
            for (int i = 0; i < frames; ++i)
            {
                if (at_ == N)
                    block();
                left[i] = left_[at_];
                right[i] = right_[at_++];
            }
        }
        int activeKeys() const override { return int (std::count_if (notes_.begin(), notes_.end(), [] (const Note& n) { return n.sounding; })); }
        int lowestKey() const override { return kLow; }
        int highestKey() const override { return kHigh; }

    private:
        static void release (Note& n)
        {
            for (auto& layer : n.env)
                for (auto& e : layer)
                    e.keydown (false);
        }
        static void giveWay (Note& n) { n.fade = float (1.0 / (0.008 * kRate)), n.down = false; }

        void begin (Note& n, int key, int velocity)
        {
            n.key = key;
            n.down = n.sounding = true;
            n.age = ++clock_;
            n.gain = 1;
            n.fade = 0;
            n.blocks = 0;
            n.layers = voicing_.spread > 0 ? 2 : 1;
            std::memset (n.feedback, 0, sizeof n.feedback);
            std::memset (n.op, 0, sizeof n.op);
            const double octaves = (key - 60) / 12.0, touch = std::log (velocity / 127.0) / std::log (32.0 / 127.0); // 0 at 127, 1 at 32
            const double speed = std::pow (2.0, 0.55 * octaves) / slower_;
            for (int layer = 0; layer < n.layers; ++layer)
                for (int p = 0; p < 3; ++p)
                {
                    const auto& v = voicing_.pairs[size_t (p)];
                    const double cents = v.cents + stretch_ * octaves + layer * spread_;
                    const double hz = 440.0 * std::pow (2.0, (key - 69) / 12.0 + cents / 1200.0);
                    const int modulator = 4 - 2 * p, carrier = modulator + 1; // msfa counts from operator 6; the third pair is 6 and 5
                    // hardness: 6 dB of index per 100 %, and less of it soft
                    const double db = -touch * v.modTouch + v.indexPerOctave * (octaves > 0 ? octaves : 0.1 * octaves) + 6.0 * hard_;
                    // the side bands fold over at the top: the index goes before they get there
                    const double top = hz * (v.ratio + v.modRatio), room = std::clamp ((19000.0 - top) / 5000.0, 0.0, 1.0);
                    const double index = std::min (v.index * std::pow (10.0, db / 20.0), 6.0) * room;
                    const double level = v.amplitude * std::pow (10.0, -touch * v.touch / 20.0) * (hz * v.ratio < 18000.0 ? 1.0 : 0.0);
                    start (n.env[layer][modulator], index / 6.283185307, v.modLine, speed, voicing_.release / damper_);
                    start (n.env[layer][carrier], level, v.line, speed, voicing_.release / damper_);
                    n.op[layer][modulator].freq = int32_t (std::lround (hz * v.modRatio / kRate * (1 << 24)));
                    n.op[layer][carrier].freq = int32_t (std::lround (hz * v.ratio / kRate * (1 << 24)));
                }
        }

        void block()
        {
            at_ = 0;
            std::fill (std::begin (left_), std::end (left_), 0.0f);
            std::fill (std::begin (right_), std::end (right_), 0.0f);
            for (auto& n : notes_)
            {
                if (!n.sounding)
                    continue;
                int32_t loudest = 0;
                const float from = n.gain;
                for (int layer = 0; layer < n.layers; ++layer)
                {
                    for (int i = 0; i < 6; ++i)
                        n.op[layer][i].level_in = n.env[layer][i].getsample();
                    std::memset (buffer_.get(), 0, N * sizeof (int32_t));
                    core_.render (buffer_.get(), n.op[layer], 4, n.feedback[layer], voicing_.feedback > 0 ? 8 - voicing_.feedback : 16); // 4: the fifth algorithm, three pairs
                    const double side = n.layers == 1 ? 0.0 : layer == 0 ? -0.3 * voicing_.pan : voicing_.pan, share = layer == 0 ? 1.0 : 0.4; // equal layers would cancel in mono
                    const float scale = float (share * trim_ / (1 << 24));
                    const float l = scale * float (std::sqrt (1.0 - side)), r = scale * float (std::sqrt (1.0 + side));
                    float gain = from;
                    for (int i = 0; i < N; ++i)
                    {
                        const int32_t x = buffer_.get()[i];
                        loudest = std::max (loudest, std::abs (x));
                        left_[i] += l * gain * float (x);
                        right_[i] += r * gain * float (x);
                        gain = std::max (0.0f, gain - n.fade);
                    }
                    n.gain = gain;
                }
                if ((++n.blocks > 64 && loudest < 160) || n.gain <= 0.0f) // -100 dB
                    n.sounding = false;
            }
        }

        const Voicing& voicing_;
        double trim_, hard_ = 0, slower_ = 1, damper_ = 1, spread_ = 0, stretch_ = 0;
        int limit_ = kVoices - 8, at_ = N;
        unsigned clock_ = 0;
        bool pedal_ = false, sostenuto_ = false;
        std::array<bool, 128> held_ {};
        std::array<Note, kVoices> notes_ {};
        FmCore core_;
        AlignedBuf<int32_t, N> buffer_;
        float left_[N] {}, right_[N] {};
    };
} // namespace

std::unique_ptr<SoundEngine> createFmEngine (const Setup& setup, std::string* error)
{
    for (const auto& v : kVoicings)
        if (setup.preset == v.id)
            return std::make_unique<FmEngine> (setup, v);
    if (error != nullptr)
        *error = "no FM voice named " + setup.preset;
    return nullptr;
}
} // namespace tw::engines
