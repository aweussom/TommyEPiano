# TommyTines

Physically modelled electric pianos (Rhodes, Wurlitzer, Pianet) and a Clavinet, a fork of
ToneWerk. Forked 2026-12-17 from 0.5.2 (`12d3a44`), branch `tommy`, remote `upstream`. The work item is `T-001`
in the main repo, another repository, under `brain/todo/`; that repo's `AGENTS.md` and
doctrine apply here too.

## Where things are

`C:/devel/aweussom/cplusplus/instruments/`, one folder per instrument (the user, 2026-12-17):
`piano/` (Resonant Grand), `elpiano/` (this folder's parent), `organ/`. Each holds our fork
beside the clones it is read against. JUCE is at `C:/devel/aweussom/cplusplus/JUCE`.

## Direction (the user, 2026-12-17)

This serves the project "make JJazzLab suck a little less" (`C:/devel/aweussom/java/JJazzLab`;
another harness works there). It plays today through MODO Bass and MODO Drum CS and the
UJAM guitars. The instruments are for people who cannot buy anything "proper". The aim
is the least possible hassle for those who use the user's JJazzLab.

**The user's JJazzLab is free and open source, under JJazzLab's own licence (decided
2026-12-17, later the same day).** Where reused instrument code brings a stricter
licence with it (GPL-2, GPL-3, AGPL), that is accepted. An instrument that is its own
plug-in keeps its own licence and does not change JJazzLab's.

**The bar is "good enough", not perfection (the user, 2026-12-17).** What it is for:
backing to practise to, and backing for a new performer's first appearances, with an
acoustic guitar, a piano or a voice. The open modelled instruments that exist are very
likely good enough as they are. So fitting and measuring are done only where the
user's ears find a fault, never to get closer to a reference for its own sake.

**As simple to install as possible (the user, 2026-12-17).** MODO Drum CS and MODO
Bass CS are simple enough and stay; their full versions, with many kits and basses,
are on sale about four times a year for those who want more. Our own instruments must
be no harder: one installer or one folder, no account, no sample download, sound at
once with no setup.

**VST3 only, Windows 11 only (the user, 2026-12-17).** No CLAP, Audio Unit, LV2 or
standalone program, no macOS or Linux build. **What an upstream has beyond that is deleted
in our fork** (the user, later the same day), not just switched off.

The way of working: give the open instruments that exist a careful hand, in our own
forks, with one user interface on them. Pull requests against other people's code are
not a priority: upstream may take from our repositories what it likes (the user, same
day). **So a fork under its upstream's licence (GPL, AGPL) is acceptable, and
writing from scratch to stay MIT is no longer the default.** "The licence wall" below
still says what follows from each choice.

## Decided (the user, 2026-12-17)

- **TommyTines is a fork of ToneWerk** (`../ToneWerk`, GPL-3.0-or-later, so TommyTines
  is GPL-3.0-or-later). This replaces the Resonant Grand fork decided earlier the same
  day, superseded here.
- **Calibrated against samples from the Genos.** No recording enters the signal path.
  Recommended reading of that, in T-001: ToneWerk's own calibrated presets stay, and a
  preset per Genos voice fits velocity, level, voicing and output.
- the host hosts it as a VST3 like any other instrument; nothing of it goes into
  the main repo's `engine/`.
- Its engines are copies of its author's private code bases (`../ToneWerk/CLAUDE.md`):
  new versions arrive upstream as whole copies. Keep our engine changes few and marked.
- ToneWerk's calibration tool and reference samples are not in its repository
  `[OBSERVED 2026-12-17]`; we write our own fitting tool, in the main repo's `_bench/`.

## One look for all our instruments

The user wants, in time, the same user interface on piano, electric piano, organ and
whatever follows (2026-12-17), by forking the others or writing our own. So the shell
and the interface are written once and kept apart from each instrument's sound code.
**Done 2026-12-17: the shared part is `../../common`, taken from ToneWerk and therefore
GPL-3.0-or-later.** Plain drawn JUCE controls, nothing photorealistic (the user, 2026-12-17).
Before that it was recommended, not decided, that the shared part be MIT. MIT code may go into a GPL fork
(ToneWerk, OpenB3) as well as into an instrument of our own; GPL code cannot go the
other way.

## The licence wall (as it stood before the fork was chosen)

With TommyTines a GPL-3 fork of ToneWerk, code from frodhes and bark-ep (GPL-3.0-only)
may also be used in it. The text below was written when MIT was the aim; it still
holds for anything meant to stay MIT, such as the shared user interface.

The four neighbours in `../` are all GPL-3: ToneWerk (GPL-3.0-or-later), frodhes and
bark-ep (GPL-3.0-only), EP-MK1 (GPL-3) `[OBSERVED 2026-12-17, their LICENSE files]`.
Resonant Grand is MIT. So:

- **No code, no generated tables, no calibrated numbers are copied from them.** One
  copied file makes TommyTines GPL-3. That may be acceptable one day; it is the owner's
  decision and it has not been made.
- They are read for what they teach: which physics matters, which papers, what was
  measured, what failed. Equations from papers are written from the paper.
- Our numbers come from our own captures.
- ToneWerk's `reeds/src/core/pickup_tables.h` is a third party's table (openwurli,
  GPL-3.0-or-later). Frodhes' name and logo are not licensed at all.

## What the neighbours teach

Read 2026-12-17: every model document and the sound-producing code of each. Not read:
firmware platform code, UI, hardware test tools, effects, generated tables (most of
the 450,000 lines).

| Repo | What it is | Read this |
|---|---|---|
| `ToneWerk` | JUCE plug-in, C++, double precision. The closest to what we want | `engine/tines/src/core/key_voice.cpp` (voice), `tine_designer.cpp` (beam), `params.h` (every parameter, with what the recordings showed); `engine/reeds/` for the Wurlitzer |
| `frodhes` | Integer firmware for small hardware, plus a desktop plug-in. The best written-down reasoning | `docs/model/PLAN.md` (decisions D1 to D7), `IMPLEMENTATION-v3.md` §7 (reference recordings, capture spec), `tools/pickup.py`, `hammer.py`, `tine_fe.py`, `tinebar.py`, `rhodes_model.py` |
| `bark-ep` | Fork of frodhes 0.9.13 with Wurlitzer 140B and 200A | `docs/model/RHODES_PHYSICS.md`, `WURLITZER_PHYSICS.md`: the whole model as mathematics |
| `EP-MK1` | Pure Data patch, 2019. Hammer, tone bar, tine, pickup as resonators and a `tanh` | `tutorial/`. Little to learn beyond the other three |

Where two independent projects agree `[OBSERVED 2026-12-17, ToneWerk and frodhes source]`:

- **Modal synthesis.** A key is a handful of damped oscillators, not a grid. The modes
  come from a finite-element beam (Euler-Bernoulli, Hermite elements) with the tuning
  spring as a point mass, solved once per key, retuned so the fundamental is exact.
- **The overtones are not the bare beam's.** A bare clamped beam gives 6.27 and 17.5
  times the fundamental. With the tuning spring the measured tine has them near 7.1 and
  20 (frodhes `PLAN.md` D3) or 7.45 and 22.5 (ToneWerk `params.h`, from strike clicks).
- **The tonebar is a second mode close to the fundamental,** with its own decay. That
  gives the slow beating and the two-stage decay.
- **The pickup is where the sound is made.** Output is the difference of a flux
  function between two samples, `Phi(x[n]) - Phi(x[n-1])`. `Phi` is even about the pole
  axis; the tine rests off the axis. Soft strikes stay on one flank (clean), hard ones
  cross the axis (bark, second harmonic). Two laws in use: `(1 + s^2)^-1.5` (ToneWerk)
  and a closed-form pole flux (frodhes `tools/pickup.py`).
- **Hunt-Crossley hammer contact,** stiffening felt or neoprene with hysteresis. Harder
  strike, shorter contact, brighter attack. Tip hardness changes in bands up the keys.
- **Fitted per key against dry recordings at 44.1 kHz.** Nobody got there from physics
  alone: decay times, pickup offsets and hammer hardness are all fitted curves.

Where they differ, and what we take:

- **Hammer: computed live.** Frodhes precomputes force pulses because its chip has no
  floating point; ToneWerk integrates the contact per sample with 2 to 32 sub-steps.
  Resonant Grand already has a live contact solver, so live.
- **Wurlitzer pickup: three different laws** (a 2-D field solve in frodhes
  `tools/reed_pickup.py`, an arctan form in bark-ep, openwurli's tables in ToneWerk).
  Not settled. The reed has no tonebar, the pickup is electrostatic, odd harmonics
  dominate on hard strikes, and bass notes start flat and rise (bark-ep says 28 cents
  on the lowest keys `[DOCUMENTED bark-ep WURLITZER_PHYSICS.md §4.2, not checked]`).
- **Small things that are audible** (ToneWerk `params.h`, each with a note on what the
  recordings showed): the harp ringing from the blow, the thump at key release, the
  twang when the damper lands, the pedal clunk, each key a little off in tuning and
  level, no two strikes identical.

A fallback, if a pure model does not get close enough: ToneWerk's hybrid voices play a
short sampled attack that crossfades into computed modes. We will have the samples.

## Captures

The fit needs dry mono recordings: no effects, no EQ, gain never changed between
files, many velocities per note, held to silence, plus releases and re-strikes.
Frodhes' capture spec (`../frodhes/docs/model/IMPLEMENTATION-v3.md` §7.4) is a good
checklist; T-001 holds ours. Their trust rules (§7.2) say which kind of recording may
be used for which measurement; the same care applies to Genos voices, which are
Yamaha's processed samples of an instrument and not the instrument.

## Working here

- Build and test: `README.md`. The shell's rules: `../../common/CLAUDE.md`.
- `engine/{tines,reeds}/src/core` are upstream's copies; each library renames `pmp` to its own
  namespace. Our only change there is the vector type for MSVC, marked `TOMMY`.
- The models run at 44.1 kHz, their calibration rate. A hard or heavy hammer or a thin tine needs
  32 sub-steps (`engine/adapters`): with two the contact ran away to infinity.

- Follow ToneWerk's own `CLAUDE.md` in files that come from it: parameter IDs and the
  order of instruments are saved in projects and are never renamed or reordered; do
  not restyle. Keep its history, licence and SPDX headers. The name ToneWerk is its
  author's; ours is TommyTines.
- Every claim about how a real instrument or a Genos voice behaves carries its source:
  a paper, a measurement of ours with its date, or `[GUESS]`.
