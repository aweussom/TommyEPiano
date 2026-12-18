# The instruments

TommyEPiano plays presets of ToneWerk's engines (versions: [engine/UPSTREAM.md](../engine/UPSTREAM.md)). The index in the
instrument choice is saved in projects and presets; new instruments go at the end of the list in `product/Product.cpp`.

| # | Instrument | Engine preset | Engine | Voice | Keys | Rate |
|---|---|---|---|---|---|---|
| 0 | Rhodes Mark I | `mark1` | Rhodes | physical model | E1–E7 | 44.1 kHz |
| 1 | Rhodes Mark II | `mark2` | Rhodes | physical model | E1–E7 | 44.1 kHz |
| 2 | Rhodes Mark V | `mark5` | Rhodes | physical model | E1–E7 | 44.1 kHz |
| 3 | Rhodes Mark 7 | `mark7` | Rhodes | physical model | E1–E7 | 44.1 kHz |
| 4 | Rhodes Mark 8 | `mark8` | Rhodes | physical model | E1–E7 | 44.1 kHz |
| 5 | Rhodes Sparkle Top | `sparkletop` | Rhodes | physical model | E1–E7 | 44.1 kHz |
| 6 | Wurlitzer 200A | `wurli` | reed pianos | physical model | A1–C7 | 44.1 kHz |
| 7 | Hohner Pianet T | `pianet` | reed pianos | physical model | F1–E6 | 44.1 kHz |
| 8 | Hohner Clavinet D6 | `clavinet` | hybrid | hybrid | E1–E7 | host rate (bank 44.1 kHz) |
| 9 | FM Piano DX | `fm_dx` | FM | six operators | A0–C8 | 44.1 kHz |
| 10 | FM Piano TX | `fm_tx` | FM | six operators | A0–C8 | 44.1 kHz |
| 11 | FM Piano Bells | `fm_bells` | FM | six operators | A0–C8 | 44.1 kHz |
| 12 | Rhodes + FM | `rhodes_fm` | both | model and FM | E1–E7 | 44.1 kHz |

- **Physical models** (the Rhodes and reed engines): every key is a physical system of hammer (or the Pianet's pad), tine or reed and
  pickup; no samples. The presets are calibrated key by key against recordings at 44.1 kHz. The Pianet has no sustain pedal (the
  pad is the damper); CC1 moves the pickups live (the "bark").
- **Hybrid voices** (the hybrid engine): a short PCM attack from the bank crossfades into 48 computed modes per key; decay, damper,
  half pedal are computed. The bank is built into the plug-in; no
  bank files are needed at run time.
- **FM** (`engine/adapters/fm_engine.cpp`): three pairs of sines. Brightness (`voicing_hardness`) is 6 dB of modulation index per 100 %,
  Decay and Damper stretch the times, Detune (`voicing_unison`) moves the second layer of TX and Bells, Stretch is cents an octave.

## Voicing

The controls act on top of the calibrated preset; all at 0 is the preset as calibrated. The panel shows the controls of the
instrument's engine.

| Control | Parameter | Rhodes | Wurlitzer, Pianet | Hybrid voices |
|---|---|---|---|---|
| Hardness | `voicing_hardness` | hammer tip, +100 % = half the contact time | felt, or the pad's tear time | timbre of 32 velocity steps harder per +100 % |
| Mass | `voicing_hammer_mass` | hammer weight | hammer weight, or the pad's adhesion | – |
| Strike Point | `voicing_strike_point` | contact point on the tine | contact point on the reed | – |
| Tine/Reed Gauge | `voicing_gauge` | tine diameter (re-tuned) | reed thickness (re-tuned) | – |
| Pickup Gap | `voicing_pickup_gap` | field width, wider = softer | slot or field width | – |
| Pickup Offset | `voicing_pickup_offset` | offset x₀/w added to the preset | the same | – |
| Tonebar | `voicing_tonebar_detune` | tonebar tuning [cent] | – | – |
| Damper | `voicing_damper_release` | decay time with the damper on | the same | – |
| Decay | `voicing_decay` | – | – | T60 of every mode × 2^(decay/100) |
| Unison | `voicing_unison` | – | – | spread of the modes of one partial |
| Stretch | `voicing_stretch` | – | – | stretch about C4 [cent/octave] |

## Licences

The code of the engines is GPL-3.0-or-later; `engine/reeds/src/core/pickup_tables.h` holds the tables of
[openwurli](https://github.com/hal0zer0/openwurli) (GPL-3.0-or-later). The physical models carry no recordings; they were
calibrated against recordings that stay outside the repositories.

The Clavinet's bank (`engine/banks`) is built from a free recording and is covered by its licence, not by the GPL:

| Bank | Recording | Licence |
|---|---|---|
| `clav.bank` | "Lith's Realistic Clavinet" by Lithalean/Mike77154 (musical-artifacts) | CC BY 3.0 |

A distributed binary contains the bank; CC BY requires the attribution above to go with it.
