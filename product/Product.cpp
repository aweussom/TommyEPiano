// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 Michi71
// Changed 2026-12-17: gathered from ToneWerk's Parameters.cpp, PresetManager.cpp and PluginEditor.cpp
// Product.cpp - TommyEPiano: the electric pianos (Rhodes, Wurlitzer, Pianet) and the Clavinet
#include <Parameters.h>

#include <hybrid_engine.h>

namespace tw::engines
{
std::unique_ptr<SoundEngine> createTinesEngine (const Setup& setup, std::string* error);
std::unique_ptr<SoundEngine> createReedsEngine (const Setup& setup, std::string* error);
std::unique_ptr<SoundEngine> createFmEngine (const Setup& setup, std::string* error);
std::unique_ptr<SoundEngine> createLayerEngine (const Setup& setup, std::string* error);
} // namespace tw::engines

namespace tw
{
namespace ids
{
    inline constexpr const char* hardness = "voicing_hardness";
    inline constexpr const char* decay = "voicing_decay";
    inline constexpr const char* unison = "voicing_unison";
    inline constexpr const char* stretch = "voicing_stretch";
    inline constexpr const char* hammerMass = "voicing_hammer_mass";
    inline constexpr const char* strikePoint = "voicing_strike_point";
    inline constexpr const char* gauge = "voicing_gauge";
    inline constexpr const char* pickupGap = "voicing_pickup_gap";
    inline constexpr const char* pickupOffset = "voicing_pickup_offset";
    inline constexpr const char* tonebarDetune = "voicing_tonebar_detune";
    inline constexpr const char* damperRelease = "voicing_damper_release";
    inline constexpr const char* balance = "voicing_balance";
} // namespace ids

namespace
{
enum Family { Tines, Reeds, Clavinet, Fm, Layer };

std::unique_ptr<engines::SoundEngine> create (int family, const engines::Setup& setup, std::string* error)
{
    switch (family)
    {
        case Tines: return engines::createTinesEngine (setup, error);
        case Reeds: return engines::createReedsEngine (setup, error);
        case Fm: return engines::createFmEngine (setup, error);
        case Layer: return engines::createLayerEngine (setup, error);
        default: return engines::createHybridEngine (setup, error);
    }
}

std::vector<FactoryPreset> presets()
{
    return {
        { "Mark I Stage", "mark1", {} },
        // the effect presets 2-3.5 dB down: a chord at velocity 100 already had the limiter working ("[.presetlevels]")
        { "Mark I Vari-Pan", "mark1", { { ids::fxOn, 1 }, { ids::panOn, 1 }, { ids::panRate, 3.5f }, { ids::panDepth, 70 },
                                          { ids::delayOn, 0 }, { ids::volume, -3 } } },
        { "Mark II Phaser", "mark2", { { ids::fxOn, 1 }, { ids::panOn, 0 }, { ids::phaserOn, 1 }, { ids::phaserRate, 0.6f },
                                         { ids::phaserDepth, 60 }, { ids::delayMix, 15 }, { ids::volume, -2 } } },
        { "Mark V", "mark5", {} },
        { "Mark 7 Chorus", "mark7", { { ids::fxOn, 1 }, { ids::panOn, 0 }, { ids::chorusOn, 1 }, { ids::chorusRate, 0.7f },
                                        { ids::chorusDepth, 2.5f }, { ids::delayMix, 15 }, { ids::volume, -3.5f } } },
        { "Mark 8 (MK8 chain)", "mark8", { { ids::fxOn, 1 }, { ids::volume, -2.5f } } },
        { "Sparkle Top", "sparkletop", {} },
        { "Wurlitzer 200A", "wurli", {} },
        { "Wurlitzer Chorus", "wurli", { { ids::fxOn, 1 }, { ids::panOn, 0 }, { ids::chorusOn, 1 }, { ids::chorusRate, 0.8f },
                                           { ids::chorusDepth, 3 }, { ids::delayMix, 15 }, { ids::volume, -3.5f } } },
        { "Pianet T", "pianet", {} },
        // 4 dB down: drive, compressor make-up and the mid boost brought it to the soft clip even when played softly
        { "Clavinet Funk", "clavinet", { { ids::fxOn, 1 }, { ids::panOn, 0 }, { ids::delayOn, 0 }, { ids::fxDrive, 40 },
                                           { ids::compAmount, 60 }, { ids::fxMid, 4 }, { ids::fxMidFreq, 1200 },
                                           { ids::volume, -4 } } },
        // since 0.3: voicing, the velocity curve, transpose and tune in use (new ones go at the end: the place in the
        // list is the MIDI program)
        { "Mark I Bark", "mark1", { { ids::hardness, 60 }, { ids::pickupOffset, 0.35f }, { ids::pickupGap, -30 },
                                     { ids::velocityCurve, -15 }, { ids::fxOn, 1 }, { ids::panOn, 0 }, { ids::delayOn, 0 },
                                     { ids::fxDrive, 35 }, { ids::fxTreble, 5 }, { ids::fxBass, -2 }, { ids::volume, -3 } } },
        { "Mark I Ballad", "mark1", { { ids::hardness, -80 }, { ids::pickupGap, 80 }, { ids::velocityCurve, 25 },
                                       { ids::humanize, 60 }, { ids::reverbOn, 1 }, { ids::reverbMix, 22 },
                                       { ids::reverbSize, 55 }, { ids::reverbDecay, 2.0f }, { ids::reverbPredelay, 25 } } },
        { "Mark II Suitcase Tremolo", "mark2", { { ids::fxOn, 1 }, { ids::panOn, 1 }, { ids::panWave, 3 }, { ids::panRate, 5.5f },
                                                  { ids::panDepth, 60 }, { ids::delayOn, 0 }, { ids::fxDrive, 15 },
                                                  { ids::fxBass, 4 }, { ids::volume, -1.5f } } },
        { "Mark V Glass", "mark5", { { ids::hardness, 40 }, { ids::strikePoint, 40 }, { ids::fxOn, 1 }, { ids::panOn, 0 },
                                      { ids::delayOn, 0 }, { ids::fxDrive, 10 }, { ids::chorusOn, 1 }, { ids::chorusRate, 0.5f },
                                      { ids::chorusDepth, 2 }, { ids::reverbOn, 1 }, { ids::reverbMix, 18 },
                                      { ids::reverbDecay, 1.8f }, { ids::volume, -1.5f } } },
        { "Sparkle Top Dream", "sparkletop", { { ids::fxOn, 1 }, { ids::panOn, 0 }, { ids::fxDrive, 10 }, { ids::chorusOn, 1 },
                                                { ids::chorusRate, 0.4f }, { ids::chorusDepth, 3 }, { ids::delayOn, 1 },
                                                { ids::delayTime, 0.38f }, { ids::delayFeedback, 40 }, { ids::delayMix, 28 },
                                                { ids::delayPingPong, 1 }, { ids::reverbOn, 1 }, { ids::reverbMix, 30 },
                                                { ids::reverbSize, 80 }, { ids::reverbDecay, 4.0f }, { ids::reverbPredelay, 30 },
                                                { ids::volume, -1.5f } } },
        { "Wurlitzer Overdrive", "wurli", { { ids::hardness, 40 }, { ids::fxOn, 1 }, { ids::panOn, 0 }, { ids::delayOn, 0 },
                                             { ids::fxDrive, 70 }, { ids::fxMid, 3 }, { ids::fxMidFreq, 900 },
                                             { ids::compAmount, 50 }, { ids::volume, -5 } } },
        { "Wurlitzer Tremolo", "wurli", { { ids::fxOn, 1 }, { ids::panOn, 1 }, { ids::panWave, 3 }, { ids::panRate, 6.0f },
                                           { ids::panDepth, 55 }, { ids::delayOn, 0 }, { ids::fxDrive, 20 },
                                           { ids::reverbOn, 1 }, { ids::reverbMix, 12 }, { ids::reverbSize, 30 },
                                           { ids::reverbDecay, 1.0f }, { ids::volume, -2 } } },
        { "Pianet Echo", "pianet", { { ids::fxOn, 1 }, { ids::panOn, 0 }, { ids::fxDrive, 15 }, { ids::delayOn, 1 },
                                      { ids::delayTime, 0.33f }, { ids::delayFeedback, 35 }, { ids::delayMix, 30 },
                                      { ids::delayPingPong, 1 }, { ids::reverbOn, 1 }, { ids::reverbMix, 15 }, { ids::volume, -3 } } },
        { "Clavinet Octave Bass", "clavinet", { { ids::transpose, -12 }, { ids::hardness, -40 }, { ids::fxOn, 1 }, { ids::panOn, 0 },
                                                 { ids::delayOn, 0 }, { ids::fxDrive, 20 }, { ids::fxBass, 4 },
                                                 { ids::fxTreble, -3 }, { ids::compAmount, 50 } } },
        { "Clavinet Phaser", "clavinet", { { ids::fxOn, 1 }, { ids::panOn, 0 }, { ids::delayOn, 0 }, { ids::fxDrive, 20 },
                                            { ids::phaserOn, 1 }, { ids::phaserRate, 0.4f }, { ids::phaserDepth, 70 },
                                            { ids::volume, -1 } } },
        // seven Rhodes intros after the patches of a sample pack: effects as in the patch, then voicing, tone controls,
        // Vari-Pan depth and level fitted to the pack's recordings (third-octave spectrum, left/right balance, RMS)
        { "Just The 2 Of Us", "mark1", { { ids::volume, 6 }, { ids::fxOn, 1 }, { ids::fxDrive, 0 },
                                               { ids::fxEnvelope, 0 }, { ids::fxBass, 1.5f }, { ids::fxMid, -2 },
                                               { ids::fxMidFreq, 315 }, { ids::fxTreble, -6 }, { ids::panOn, 1 },
                                               { ids::panRate, 1.49f }, { ids::panDepth, 40 }, { ids::compOn, 0 },
                                               { ids::chorusOn, 0 }, { ids::phaserOn, 1 }, { ids::phaserRate, 0.33f },
                                               { ids::phaserDepth, 84 }, { ids::delayOn, 0 }, { ids::reverbOn, 1 },
                                               { ids::reverbMix, 26.3f }, { ids::reverbSize, 80 },
                                               { ids::reverbDecay, 2.81f }, { ids::reverbPredelay, 0 },
                                               { ids::pickupGap, -35 }, { ids::pickupOffset, 0.12f } } },
        { "100 Ways", "mark1", { { ids::volume, -0.9f }, { ids::fxOn, 1 }, { ids::fxDrive, 0 },
                                       { ids::fxEnvelope, 0 }, { ids::fxBass, 4.7f }, { ids::fxMid, 0.8f },
                                       { ids::fxMidFreq, 631 }, { ids::fxTreble, -0.8f }, { ids::panOn, 0 },
                                       { ids::compOn, 0 }, { ids::chorusOn, 0 }, { ids::phaserOn, 1 },
                                       { ids::phaserRate, 0.53f }, { ids::phaserDepth, 71.1f }, { ids::delayOn, 0 },
                                       { ids::reverbOn, 0 }, { ids::hardness, -30 }, { ids::pickupGap, 40 } } },
        { "How Deep Is Your Love", "mark1", { { ids::volume, 3.8f }, { ids::fxOn, 1 }, { ids::fxDrive, 0 },
                                                    { ids::fxEnvelope, 0 }, { ids::fxBass, -5.2f },
                                                    { ids::fxMid, 1.6f }, { ids::fxMidFreq, 763 },
                                                    { ids::fxTreble, 4 }, { ids::panOn, 1 }, { ids::panRate, 1.73f },
                                                    { ids::panDepth, 43.8f }, { ids::compOn, 0 }, { ids::chorusOn, 0 },
                                                    { ids::phaserOn, 1 }, { ids::phaserRate, 0.5f },
                                                    { ids::phaserDepth, 71.1f }, { ids::delayOn, 0 },
                                                    { ids::reverbOn, 1 }, { ids::reverbMix, 26.3f },
                                                    { ids::reverbSize, 80 }, { ids::reverbDecay, 2.81f },
                                                    { ids::reverbPredelay, 0 }, { ids::pickupGap, 30 } } },
        { "You Are The Sunshine Of My Life", "mark1", { { ids::volume, 2.4f }, { ids::fxOn, 1 },
                                                              { ids::fxDrive, 0 }, { ids::fxEnvelope, 0 },
                                                              { ids::fxBass, -3.9f }, { ids::fxMid, 0.4f },
                                                              { ids::fxMidFreq, 763 }, { ids::fxTreble, 4 },
                                                              { ids::panOn, 1 }, { ids::panRate, 2.44f },
                                                              { ids::panDepth, 33.7f }, { ids::compOn, 0 },
                                                              { ids::chorusOn, 0 }, { ids::phaserOn, 0 },
                                                              { ids::delayOn, 0 }, { ids::reverbOn, 0 },
                                                              { ids::hardness, -60 }, { ids::pickupGap, 40 },
                                                              { ids::pickupOffset, -0.26f } } },
        { "Riders On The Storm", "mark5", { { ids::volume, -2.4f }, { ids::fxOn, 1 }, { ids::fxDrive, 12.8f },
                                                  { ids::fxEnvelope, 0 }, { ids::fxBass, 3.4f }, { ids::fxMid, -6.6f },
                                                  { ids::fxMidFreq, 631 }, { ids::fxTreble, -1.3f }, { ids::panOn, 1 },
                                                  { ids::panRate, 3.04f }, { ids::panDepth, 48.9f },
                                                  { ids::compOn, 0 }, { ids::chorusOn, 0 }, { ids::phaserOn, 0 },
                                                  { ids::delayOn, 0 }, { ids::reverbOn, 0 }, { ids::pickupGap, 40 },
                                                  { ids::pickupOffset, -0.26f } } },
        { "Just The Way You Are", "mark7", { { ids::volume, -5 }, { ids::fxOn, 1 }, { ids::fxDrive, 10.3f },
                                                   { ids::fxEnvelope, 0 }, { ids::fxBass, -2.2f },
                                                   { ids::fxMid, 1.9f }, { ids::fxMidFreq, 590 }, { ids::fxTreble, 8 },
                                                   { ids::panOn, 1 }, { ids::panRate, 3.04f },
                                                   { ids::panDepth, 19.6f }, { ids::compOn, 0 }, { ids::chorusOn, 0 },
                                                   { ids::phaserOn, 1 }, { ids::phaserRate, 0.34f },
                                                   { ids::phaserDepth, 71.1f }, { ids::delayOn, 0 },
                                                   { ids::reverbOn, 0 }, { ids::hardness, 90 },
                                                   { ids::pickupGap, -20 }, { ids::pickupOffset, -0.26f } } },
        { "Livin For The City", "sparkletop", { { ids::volume, -6.7f }, { ids::fxOn, 1 },
                                                      { ids::fxDrive, 11.6f }, { ids::fxEnvelope, 0 },
                                                      { ids::fxBass, 9.4f }, { ids::fxMid, -10 },
                                                      { ids::fxMidFreq, 2000 }, { ids::fxTreble, -1.3f },
                                                      { ids::panOn, 1 }, { ids::panRate, 1.7f }, { ids::panDepth, 50 },
                                                      { ids::compOn, 0 }, { ids::chorusOn, 0 }, { ids::phaserOn, 0 },
                                                      { ids::delayOn, 0 }, { ids::reverbOn, 0 }, { ids::hardness, 60 },
                                                      { ids::pickupGap, 30 }, { ids::pickupOffset, 0.06f } } },
        // 2026-12-17: the electric pianos the arranger styles use most. The Suitcase is a Mark I with its own amplifier
        { "Suitcase Soft", "mark1", { { ids::volume, -3 }, { ids::hardness, -50 }, { ids::fxOn, 1 }, { ids::panOn, 0 }, { ids::delayOn, 0 },
                                        { ids::fxDrive, 10 }, { ids::fxBass, 2 }, { ids::fxTreble, -1 } } },
        { "Suitcase Hard", "mark1", { { ids::volume, -7 }, { ids::hardness, 50 }, { ids::pickupOffset, 0.2f }, { ids::fxOn, 1 }, { ids::panOn, 0 },
                                        { ids::delayOn, 0 }, { ids::fxDrive, 30 }, { ids::fxTreble, 3 } } },
        { "Suitcase Warm", "mark1", { { ids::volume, -3.5f }, { ids::hardness, -70 }, { ids::pickupGap, 40 }, { ids::fxOn, 1 }, { ids::panOn, 0 },
                                        { ids::delayOn, 0 }, { ids::fxDrive, 10 }, { ids::fxBass, 4 }, { ids::fxTreble, -4 } } },
        { "Suitcase Soft Pan", "mark1", { { ids::volume, 3 }, { ids::hardness, -50 }, { ids::fxOn, 1 }, { ids::panOn, 1 }, { ids::panRate, 4.0f },
                                            { ids::panDepth, 55 }, { ids::delayOn, 0 }, { ids::fxDrive, 10 }, { ids::fxBass, 2 },
                                            { ids::fxTreble, -1 } } },
        { "Vintage Drive", "mark2", { { ids::volume, -8 }, { ids::hardness, 30 }, { ids::fxOn, 1 }, { ids::panOn, 0 }, { ids::delayOn, 0 }, { ids::fxDrive, 55 },
                                        { ids::fxBass, -2 } } },
        // FM, since 2026-12-17
        { "TX Warm", "fm_tx", { { ids::hardness, -60 }, { ids::reverbOn, 1 }, { ids::reverbMix, 14 } } }, // 33
        { "TX Bright", "fm_tx", { { ids::hardness, 60 }, { ids::reverbOn, 1 }, { ids::reverbMix, 12 } } },
        { "TX Mellow", "fm_tx", { { ids::hardness, -140 }, { ids::reverbOn, 1 }, { ids::reverbMix, 18 } } },
        { "DX Production", "fm_dx", { { ids::volume, 2 }, { ids::hardness, 30 }, { ids::fxOn, 1 }, { ids::panOn, 0 }, { ids::delayOn, 0 }, { ids::fxDrive, 0 }, { ids::chorusOn, 1 },
                                        { ids::chorusRate, 0.6f }, { ids::chorusDepth, 2 } } },
        { "DX Ballad", "fm_dx", { { ids::hardness, -50 }, { ids::decay, 30 }, { ids::fxOn, 1 }, { ids::panOn, 0 }, { ids::delayOn, 0 }, { ids::fxDrive, 0 }, { ids::chorusOn, 1 },
                                    { ids::chorusRate, 0.4f }, { ids::chorusDepth, 2.5f }, { ids::reverbOn, 1 }, { ids::reverbMix, 24 }, { ids::reverbDecay, 2.4f } } },
        { "DX Sweet", "fm_dx", { { ids::hardness, -110 }, { ids::reverbOn, 1 }, { ids::reverbMix, 16 } } },
        { "DX Ballad Bells", "fm_bells", { { ids::reverbOn, 1 }, { ids::reverbMix, 24 }, { ids::reverbDecay, 2.6f } } },
        { "FM Modern", "fm_bells", { { ids::hardness, -70 }, { ids::fxOn, 1 }, { ids::panOn, 0 }, { ids::delayOn, 0 }, { ids::fxDrive, 0 }, { ids::compOn, 1 }, { ids::compAmount, 30 } } },
        // Rhodes and FM in layers
        { "Galaxy EP", "rhodes_fm", { { ids::fxOn, 1 }, { ids::panOn, 0 }, { ids::delayOn, 0 }, { ids::fxDrive, 0 }, { ids::chorusOn, 1 }, { ids::chorusRate, 0.5f },
                                        { ids::chorusDepth, 2 }, { ids::reverbOn, 1 }, { ids::reverbMix, 18 }, { ids::reverbDecay, 2.0f } } }, // 41
    };
}

Control knob (const char* id, const char* name, const char* label, const char* help, float lo, float hi, const char* unit, int decimals = 0)
{
    return { id, name, label, help, ControlKind::Number, lo, hi, 0.0f, unit, decimals };
}
} // namespace

const Product& product()
{
    static const Product p {
        "TommyTines", "TOMMYEPIANO", "PHYSICAL KEYS", "Tine, reed, string and FM.",
        "Electric pianos for playing along: Rhodes, Wurlitzer and Pianet as physical models, a Clavinet, and FM. "
        "A fork of ToneWerk. GPL-3.0-or-later.",
        { "Sound engines: ToneWerk by Michi71 (GPL-3.0-or-later). Wurlitzer pickup: the tables of openwurli (GPL-3.0-or-later).",
            "Clavinet, from a free recording: Lith\xe2\x80\x99s Realistic Clavinet by Lithalean/Mike77154 (CC BY 3.0).",
            "FM core: msfa by Google and Pascal Gauthier, from Dexed (Apache-2.0); the voices are our own." },
        { { "openwurli", "https://github.com/hal0zer0/openwurli" } },

        "VOICING", "The character beneath the keys", "Reset to calibrated",
        "EFFECT CHAIN", "Reverb is independent of FX bypass",
        true, true,

        {
            { "TINE PIANOS", "TINE PIANO", "Hammer, tine & tonebar. Every note, a physical system.", "PHYSICAL MODEL", "Physical model \xc2\xb7 Rhodes",
                { { "HAMMER", { ids::hardness, ids::hammerMass } }, { "TINE", { ids::strikePoint, ids::gauge } },
                    { "PICKUP", { ids::pickupGap, ids::pickupOffset } }, { "RESONANCE", { ids::tonebarDetune, ids::damperRelease } } } },
            { "REED PIANOS", "REED PIANO", "Hammer and reed. Every note, a physical system.", "PHYSICAL MODEL", "Physical model \xc2\xb7 reed piano",
                { { "HAMMER", { ids::hardness, ids::hammerMass } }, { "REED", { ids::strikePoint, ids::gauge } },
                    { "PICKUP", { ids::pickupGap, ids::pickupOffset } }, { "DAMPER", { ids::damperRelease } } },
                { { ids::gauge, "Reed Gauge" } },
                { { ids::strikePoint, "Where the hammer or pad meets the reed: changes which overtones the strike excites." },
                    { ids::gauge, "Reed thickness (the reed is re-tuned): thicker rings longer and purer." } } },
            { "CLAVINET", "CLAVINET", "A sampled attack that crossfades into computed modes.", "SAMPLED + MODES", "Hybrid: sampled attack, computed modes",
                { { "ATTACK", { ids::hardness } }, { "DECAY", { ids::decay } }, { "TUNING", { ids::unison, ids::stretch } } },
                {},
                { { ids::hardness, "Hardness: the timbre of a harder or softer strike (32 velocity steps per 100 %)." } } },
            { "FM PIANOS", "FM PIANO", "Sines that move each other's phase: the electric piano of the eighties.", "FM SYNTHESIS", "FM synthesis \xc2\xb7 six operators",
                { { "BRIGHTNESS", { ids::hardness } }, { "DECAY", { ids::decay, ids::damperRelease } }, { "TUNING", { ids::unison, ids::stretch } } },
                { { ids::hardness, "Brightness" }, { ids::unison, "Detune" } },
                { { ids::hardness, "How far the modulators move the carriers: 6 dB per 100 %, brighter or rounder." },
                    { ids::unison, "How far apart the two layers are tuned (TX and Bells; DX has one)." } } },
            { "LAYERS", "LAYERED PIANO", "A Rhodes and an FM piano under the same keys.", "MODEL + FM", "Physical model and FM synthesis",
                { { "LAYERS", { ids::balance } }, { "ATTACK", { ids::hardness } }, { "DAMPER", { ids::damperRelease } } } },
        },

        // The physical models keep the levels their engines calibrate (the median of C3-C5 at velocity 100 on one target); the trim
        // brings the Clavinet to them. The last number is how far each plays from the level the MK8 chain is fitted to (both
        // measured by ToneWerk's author, 2026-11-24).
        {
            { Tines, "mark1", "Rhodes Mark I", 0.0f, -1.2f },
            { Tines, "mark2", "Rhodes Mark II", 0.0f, -1.3f },
            { Tines, "mark5", "Rhodes Mark V", 0.0f, -1.0f },
            { Tines, "mark7", "Rhodes Mark 7", 0.0f, -0.8f },
            { Tines, "mark8", "Rhodes Mark 8", 0.0f, -6.9f },
            { Tines, "sparkletop", "Rhodes Sparkle Top", 0.0f, -1.7f },
            { Reeds, "wurli", "Wurlitzer 200A", 0.0f, -1.3f },
            { Reeds, "pianet", "Hohner Pianet T", 0.0f, -0.7f },
            { Clavinet, "clavinet", "Hohner Clavinet D6", 3.0f, -3.4f },
            { Fm, "fm_dx", "FM Piano DX", -10.5f, -2.0f },
            { Fm, "fm_tx", "FM Piano TX", -10.5f, -2.0f },
            { Fm, "fm_bells", "FM Piano Bells", -10.5f, -2.0f },
            { Layer, "rhodes_fm", "Rhodes + FM", 1.0f, -2.0f },
        },

        // A heavier hammer and a thinner tine or reed stop at +100 % and -30 %: further, with a hard hammer, the contact of the
        // models runs away (engine/adapters)
        {
            knob (ids::hardness, "Hardness", "Hardness", "Hardness of the hammer tip or felt: +100 % halves the contact time, a brighter attack.", -200, 200, "%"),
            knob (ids::hammerMass, "Hammer Mass", "Mass", "Hammer weight (the Pianet: how firmly the pad sticks): heavier strikes longer and darker.", -80, 100, "%"),
            knob (ids::strikePoint, "Strike Point", "Strike Point", "Where the hammer meets the tine: changes which overtones the strike excites.", -50, 100, "%"),
            knob (ids::gauge, "Tine/Reed Gauge", "Tine Gauge", "Tine diameter (the tine is re-tuned): thicker rings longer and purer.", -30, 100, "%"),
            knob (ids::pickupGap, "Pickup Gap", "Pickup Gap", "Width of the pickup's field: narrower is brighter with more bite, wider is softer.", -80, 300, "%"),
            knob (ids::pickupOffset, "Pickup Offset", "Pickup Offset", "Moves the pickup off the rest position (the bark): more offset, more even overtones. CC1 moves it live.", -1, 1, "", 2),
            knob (ids::tonebarDetune, "Tonebar Detune", "Tonebar", "Tuning of the tonebar against the tine, in cents.", -50, 50, "ct", 1),
            knob (ids::damperRelease, "Damper Release", "Damper", "How long a note rings on after the key is released.", -90, 300, "%"),
            knob (ids::decay, "Decay", "Decay", "Decay time of every mode: +100 % doubles it.", -90, 300, "%"),
            knob (ids::unison, "Unison", "Unison", "Spread of the strings of one note: more beating and shimmer.", -100, 200, "%"),
            knob (ids::stretch, "Stretch", "Stretch", "Stretch tuning about C4, in cents per octave.", -20, 20, "ct/oct", 1),
            knob (ids::balance, "Layer Balance", "Balance", "The Rhodes against FM: -100 % is only the Rhodes, +100 % only FM.", -100, 100, "%"),
        },

        mk8Modules(), strikeCells(), presets(), {}, create,
    };
    return p;
}
} // namespace tw
