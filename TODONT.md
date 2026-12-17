# Tried, or looked at, and not done

## The grand pianos in this plug-in

**Verdict: moved to TommyGrand** (2026-12-17), before any project was saved with them. Two plug-ins with the same pianos would be two
places to look.

## Two FM pairs of equal strength, a few cents apart

**Verdict: no** (2026-12-17). With carriers 0.42 and 0.32 at +1.5 and -2 cents, C4 cancelled itself after a second: -23.5 dB, against -9.3 with
the detuned pair at 0.16. The second layer of TX and Bells is weaker (0.4) for the same reason, and so the sum in mono keeps its level.

## FM Piano TX under a Rhodes

**Verdict: no** (2026-12-17). Their fundamentals cancel: C5 fell 13 dB below the two added. A weaker fundamental still gave 13 dB at C6. The layer has
its own FM voice, built on the octave (`fm_layer`), and opposite polarity: the deepest dip on eight keys is then 0.6 dB.

## Yamaha's factory patches

**Verdict: no.** They are Yamaha's data. The voices in `engine/adapters/fm_engine.cpp` are written from scratch.

## Dexed's own note class (`dx7note.cc`)

**Verdict: no.** It brings tuning tables, MTS-ESP and portamento. The core and the envelopes are enough, and frequency and index are set in hertz
and radians.

Build and shell: `../../common/TODONT.md`.
