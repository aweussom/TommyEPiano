# TommyTines

Electric pianos as one VST3 plug-in for Windows 11: six Rhodes, Wurlitzer 200A, Hohner Pianet T,
Hohner Clavinet D6 three FM pianos (DX, TX, Bells) and a Rhodes with FM in layers. A fork of
[ToneWerk](https://github.com/Michi71/ToneWerk), GPL-3.0-or-later. Nothing to download, no account.

Its grand pianos have moved to TommyGrand (`../../piano/TommyGrand`). The panel and the effects are in `../../common`.

Load: 0.4-3.3 % of one core with 1 to 24 keys held (Ryzen 9 5950X, 48 kHz, blocks of 256, 2026-12-17).

## Building

From `instruments/`, with what `common/README.md` lists:

```
pwsh -File common\build.ps1 elpiano\TommyTines -Test
```

`engine/` holds the sound, `product/Product.cpp` everything the panel shows, `docs/INSTRUMENTS.md` the instruments and controls.
Credits: `CREDITS.md`.
