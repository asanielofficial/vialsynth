# VialSynth

VialSynth is a wavetable synthesizer plugin. It is built from GPLv3 synthesizer source code by way of
[VialFX](https://github.com/asanielofficial/vialfx), the effect plugin made from the same code (see
[NOTICE.md](NOTICE.md) for the origin of the code).

> **Install with [VialLauncher](https://github.com/asanielofficial/VialLauncher).** It installs VialSynth and keeps it
> up to date. There are no installers; the [releases](https://github.com/asanielofficial/vialsynth/releases) also have
> plain zips if you prefer to copy the files yourself.
>
> **Formats.** VST3 and CLAP for Windows, macOS and Linux, plus an Audio Unit (AU) for macOS, LV2 for Linux and a
> standalone app for all three. See the [release notes](.github/release-notes/1.4.md) for what is in the latest version.

![VialSynth main window](docs/images/main-window.png)

## Features

- Three wavetable oscillators and a sample oscillator, with a 3D wavetable display and editor.
- Spectral and Distort table windows for each oscillator: load tables, drag to morph, and modulate their knobs.
- Two filters, an effects rack (chorus, compressor, delay, distortion, EQ, filter, flanger, phaser, reverb, morph, pitch shifter, utility, freq shifter, vibrato, tremolo and resonator, plus effect packs such as Ultracomb), 32 LFOs, 32 envelopes, 16 random LFOs and 8 macros, with point modulation.
- A skin editor and resizable window; skins load from `.vialskin` and `.vitalskin` files.
- No account and no web service: VialSynth never connects to a server.

## Install

Use [VialLauncher](https://github.com/asanielofficial/VialLauncher), or unzip a release zip and copy the plugin to its
folder, then rescan plugins in your DAW:

| Format | Windows | macOS | Linux |
| --- | --- | --- | --- |
| VST3 | `C:\Program Files\Common Files\VST3` | `/Library/Audio/Plug-Ins/VST3` | `~/.vst3` |
| CLAP | `C:\Program Files\Common Files\CLAP` | `/Library/Audio/Plug-Ins/CLAP` | `~/.clap` |
| AU | | `/Library/Audio/Plug-Ins/Components` | |
| LV2 | | | `~/.lv2` |

The standalone app needs no installation. The builds are unsigned: on Windows choose More info > Run anyway, on
macOS right-click and choose Open the first time (or `xattr -dr com.apple.quarantine <file>`).

## Documentation

- [Using VialSynth](docs/using.md)
- [Skins and the skin editor](docs/skins.md)
- [Building from source](docs/building.md)
- [Release notes](.github/release-notes/)

## How it relates to VialFX

VialSynth starts from VialFX's tree and turns it back into a synth:

- **Oscillators and the ADVANCED tab come from the original synthesizer source.** The three wavetable oscillators,
  the sample oscillator, their wavetable editor and 3D display, and the ADVANCED tab (including the advanced
  settings for each oscillator) are the original files again, not the effect plugin's variants. The only
  differences are the skin loader below and the name written into exported wavetable files.
- **The new skin loader is kept.** Choosing *Custom* in the ADVANCED tab's skin selector opens the file chooser
  every time, including when a custom skin is already loaded, and it accepts both `.vialskin` and the older
  `.vitalskin` files.
- **Sign-in is compiled out** (`NO_AUTH=1` in every plugin and standalone build file), and the web-service
  addresses in the source are empty, so builds do not contact any server.
- The effect plugin target (`effects/`) is not part of this repository. It lives on in VialFX.

## Known gaps

- **CI.** The workflows under `.github/workflows/` build the synth plugin (`plugin/`) on Linux, Windows and macOS:
  VST3 and CLAP everywhere, an AU on macOS and an LV2 on Linux as zips. Installation is handled by VialLauncher; there are no installers. The CLAP is made with
  [clap-juce-extensions](https://github.com/free-audio/clap-juce-extensions) (`plugin/clap`), the LV2 with the wrapper
  bundled in JUCE (`plugin/builds/linux_vst/lv2.mk`). They are manual (Actions tab). Releases use the notes in
  `.github/release-notes/<version>.md`.
- **No VST2 yet.** Only the VST3 is built. The VST2 target needs Steinberg's VST2 SDK, which is not public, and
  `JUCE_VST3_CAN_REPLACE_VST2` is switched off for the same reason. [vst2sdk](https://github.com/Xaymar/vst2sdk)
  (BSD-3-Clause, header-only) is a possible replacement, but it uses its own names, not Steinberg's, so JUCE's
  VST2 wrapper (about 100 identifiers) would need an adapter layer first.
- **Names.** The plugin is called VialSynth and builds as `VialSynth.vst3`, `VialSynth.so` and so on (set by
  `pluginName` and `targetName` in `plugin/vital.jucer`, and mirrored in the checked-in Linux, Windows, macOS and
  iOS build files). The project files keep the name `Vial` (`Vial.sln`, `Vial.xcodeproj`, the "Vial - VST3"
  targets), because renaming the Projucer project itself would rename all of them. The plugin's four-character
  code (`Vial`) is unchanged. The Debian packaging, standalone, headless and test projects still
  carry the older names (and the original author's name in their project files). The CI branding check covers
  `src/`, `plugin/`, the `Makefile` and this README, and the built VST3 binaries.
- **FX-only code remains as dead code.** Branches guarded by `VITAL_FX` (the effect rack, table modes, spectral
  morph, vocoder, sidechain) are still in `src/` but are not compiled into the synth.
- **Presets.** No presets are included (see the conditions in [NOTICE.md](NOTICE.md)).

## Building

See [docs/building.md](docs/building.md). On Linux: `make vst3 CONFIG=Release` after installing the dependencies listed
there.

## Acknowledgements

**Matt Tytel.** VialSynth would not exist without him. It is built on the open-source synthesizer code he wrote and released under the GPLv3: the audio engine, the oscillators, the modulation system and the interface. Thank you for sharing that work openly so that others can learn from it and build on it. VialSynth is an independent project and is not affiliated with or endorsed by him.

**VialFX.** The project, tooling and skin editor it grew from.

## License

GPLv3, see [LICENSE](LICENSE). If you distribute builds you must comply with that license, including making
the corresponding source available.

Additional conditions inherited with the source code are listed in [NOTICE.md](NOTICE.md).
