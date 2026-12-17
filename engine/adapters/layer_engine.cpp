// SPDX-License-Identifier: GPL-3.0-or-later
// layer_engine.cpp - a Rhodes and an FM piano under the same keys
#include <sound_engine.h>

#include <algorithm>
#include <array>
#include <cmath>

namespace tw::engines
{
std::unique_ptr<SoundEngine> createTinesEngine (const Setup& setup, std::string* error);
std::unique_ptr<SoundEngine> createFmEngine (const Setup& setup, std::string* error);

namespace
{
    class LayerEngine final : public SoundEngine
    {
    public:
        LayerEngine (std::unique_ptr<SoundEngine> tines, std::unique_ptr<SoundEngine> fm) : parts_ { std::move (tines), std::move (fm) } {}

        double rateFor (double host) const override { return parts_[0]->rateFor (host); } // both compute at 44.1 kHz
        void prepare (double rate) override { each ([&] (auto& p) { p.prepare (rate); }); }
        void noteOn (int channel, int note, int velocity) override { each ([&] (auto& p) { p.noteOn (channel, note, velocity); }); }
        void noteOff (int channel, int note) override { each ([&] (auto& p) { p.noteOff (channel, note); }); }
        void controller (int cc, int value) override { each ([&] (auto& p) { p.controller (cc, value); }); }
        void allNotesOff() override { each ([] (auto& p) { p.allNotesOff(); }); }
        void setControl (int index, float value) override { each ([&] (auto& p) { p.setControl (index, value); }); }
        void process (float* left, float* right, int frames) override
        {
            parts_[0]->process (left, right, frames);
            for (int at = 0; at < frames; at += int (left_.size()))
            {
                const int n = std::min (frames - at, int (left_.size()));
                parts_[1]->process (left_.data(), right_.data(), n);
                for (int i = 0; i < n; ++i)
                    left[at + i] -= left_[size_t (i)], right[at + i] -= right_[size_t (i)]; // minus: the bass of the two starts in opposite phase
            }
        }
        int activeKeys() const override { return std::max (parts_[0]->activeKeys(), parts_[1]->activeKeys()); }
        int lowestKey() const override { return parts_[0]->lowestKey(); } // the Rhodes' keys: outside them half of the sound is missing
        int highestKey() const override { return parts_[0]->highestKey(); }

    private:
        template <class F> void each (F f)
        {
            for (auto& p : parts_)
                f (*p);
        }
        std::array<std::unique_ptr<SoundEngine>, 2> parts_;
        std::array<float, 256> left_ {}, right_ {};
    };
} // namespace

std::unique_ptr<SoundEngine> createLayerEngine (const Setup& setup, std::string* error)
{
    const double balance = std::clamp (setup.value ("voicing_balance") / 100.0, -1.0, 1.0); // equal power: -1 only the Rhodes, 1 only FM
    auto part = [&setup] (const char* preset, double trim, double share) {
        auto s = setup;
        s.preset = preset;
        s.trimDb += trim + 10.0 * std::log10 (std::max (share, 1e-9));
        return s;
    };
    auto tines = createTinesEngine (part ("mark1", 0.0, 0.5 * (1.0 - balance)), error);
    auto fm = createFmEngine (part ("fm_layer", -10.5, 0.5 * (1.0 + balance)), error); // the trim of the other FM pianos (product/Product.cpp)
    if (tines == nullptr || fm == nullptr)
        return nullptr;
    return std::make_unique<LayerEngine> (std::move (tines), std::move (fm));
}
} // namespace tw::engines
