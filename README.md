# TommyEPiano

**[Download TommyEPiano for Windows (TommyEPiano-Setup.exe, 12 MB)](https://github.com/aweussom/TommyEPiano/releases/latest/download/TommyEPiano-Setup.exe)**,
or [all the Tommy instruments at once](https://github.com/aweussom/TommyCommon/releases/latest/download/TommyInstruments-Setup.exe) (a small installer that lets you tick the ones you want and fetches them).
Windows 10 or 11, 64-bit; it installs the VST3 plug-in where every host looks for it. Windows may say the installer is from an
unknown publisher (it is not code-signed): click *More info*, then *Run anyway*. Uninstall it under *Settings > Apps*.

Electric pianos as one VST3 instrument for Windows 11. A fork of [ToneWerk](https://github.com/Michi71/ToneWerk), GPL-3.0-or-later.
The sound is computed; only the Clavinet starts from recorded attacks.

| | |
|---|---|
| Rhodes | Mark I, Mark II, Mark V, Mark 7, Mark 8, Sparkle Top |
| Other electric pianos | Wurlitzer 200A, Hohner Pianet T |
| Clavinet | Hohner Clavinet D6 |
| FM | Piano DX, Piano TX, Piano Bells |
| Layered | Rhodes + FM |

Acoustic pianos are in TommyPiano, organs in TommyOrgan.

**What it is for.** It was made for playing along with Yamaha arranger styles (Genos, and older Tyros and PSR styles) in a fork of
[JJazzLab](https://github.com/jjazzboss/JJazzLab): presets after the electric pianos those styles use most, at one level with the other Tommy instruments. It is an ordinary VST3 plug-in, though, and plays in any host, for anything.

## Installing

The plug-in is the folder `TommyEPiano.vst3` (18 MB), with everything inside: no runtime, sample library or other file is needed.
`build.ps1 <folder> -Install` copies it to `%LOCALAPPDATA%\Programs\Common\VST3`. For another PC, copy the whole folder to the same place there,
not only the file of the same name inside it.

## Playing

Every control can be learned to a MIDI controller: right-click it. The panel has presets, reverb and an effect chain. CC11 is expression, CC64 the sustain pedal.

**Factory presets (42), with their MIDI program numbers from 0:** 0 Mark I Stage, 1 Mark I Vari-Pan, 2 Mark II Phaser, 3 Mark V, 4 Mark 7 Chorus, 5 Mark 8 (MK8 chain), 6 Sparkle Top, 7 Wurlitzer 200A, 8 Wurlitzer Chorus, 9 Pianet T, 10 Clavinet Funk, 11 Mark I Bark, 12 Mark I Ballad, 13 Mark II Suitcase Tremolo, 14 Mark V Glass, 15 Sparkle Top Dream, 16 Wurlitzer Overdrive, 17 Wurlitzer Tremolo, 18 Pianet Echo, 19 Clavinet Octave Bass, 20 Clavinet Phaser, 21 Just The 2 Of Us, 22 100 Ways, 23 How Deep Is Your Love, 24 You Are The Sunshine Of My Life, 25 Riders On The Storm, 26 Just The Way You Are, 27 Livin For The City, 28 Suitcase Soft, 29 Suitcase Hard, 30 Suitcase Warm, 31 Suitcase Soft Pan, 32 Vintage Drive, 33 TX Warm, 34 TX Bright, 35 TX Mellow, 36 DX Production, 37 DX Ballad, 38 DX Sweet, 39 DX Ballad Bells, 40 FM Modern, 41 Galaxy EP.

A program change loads one only when the parameter **MIDI Program Change** is on. It is off from the start and is found in the host's parameter list.

Load: 0.4 to 3.3 % of one core with 1 to 24 keys held (Ryzen 9 5950X, 48 kHz, blocks of 256, 2026-12-17).

## Building

The folder belongs in `instruments/elpiano/`, beside `instruments/common`, which has the panel, the effects and the build script. From `instruments/`, with what
`common/README.md` lists:

```
pwsh -File common\build.ps1 elpiano\TommyEPiano -Test
```

`engine/` holds the sound, `product/Product.cpp` everything the panel shows, `docs/INSTRUMENTS.md` the instruments and controls.

Open work: `TODO.md`. Tried and dropped: `TODONT.md`. Credits: `CREDITS.md`.

## Code signing policy

Free code signing provided by [SignPath.io](https://about.signpath.io/), certificate by [SignPath Foundation](https://signpath.org/).
Releases are built on GitHub from this repository (`.github/workflows/release.yml`) and signed only from those builds.

- Committers and reviewers: [aweussom](https://github.com/aweussom)
- Approvers: [aweussom](https://github.com/aweussom)

**Privacy policy:** this program will not transfer any information to other networked systems unless specifically requested by the
user or the person installing or operating it.
