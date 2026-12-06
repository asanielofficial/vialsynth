# Skins

VialSynth can be re-coloured and re-laid-out with skins, and it ships with a skin editor.

## Loading a skin

Open the **ADVANCED** tab and use the skin selector (the **SKIN** box at the bottom of the Display section).

![ADVANCED tab](images/advanced-tab.png)

Use the skin selector. Choosing *Custom* opens the file chooser every time, even
when a custom skin is already loaded. It accepts `.vialskin` and the older `.vitalskin` files. VialFX skins load too,
because the file format is unchanged.

## Skin editor bins

The skin editor groups the interface into bins. They now describe the synth rather than the effect plugin:

| Bin | Covers |
| --- | --- |
| Global | the base skin |
| Header | logo, header |
| Oscillators | the three wavetable oscillators and the sample oscillator together |
| Oscillators 1-3 | sub-bin: the three wavetable oscillators (they share one skin section) |
| Sample | sub-bin: the sample oscillator |
| Filters | filters 1 and 2, effects filter |
| Envelopes | envelopes |
| LFO / Random | LFOs, random LFOs |
| Voice / MIDI | voice, macros, keyboard |
| Effects | all effect modules together |
| Chorus, Compressor, Delay, Distortion, Equalizer, Filter, Flanger, Phaser, Reverb | sub-bins, one per effect |
| Matrix / Mod | modulation drag and drop, modulation matrix |
| Browser | preset and popup browsers |
| Overlays / Advanced | overlays, the ADVANCED tab, the wavetable editor |

The three wavetable oscillators share a single skin section, so they are skinned together. Giving each its own bin
would need new section overrides, which changes the skin file format.

The skin file format is unchanged, so VialFX skins still load. The overrides for VialFX's extra effect modules
(Morph, Pitch Shifter, Utility, Freq Shifter, Vibrato, Tremolo) stay in the format but have no bin here, because
VialSynth has no such sections.

