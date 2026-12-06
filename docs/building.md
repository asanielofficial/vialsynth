# Building VialSynth

VialSynth is built with JUCE 6 from checked-in project files. No account or web service is involved (`NO_AUTH=1`
is set in every build file).

The simplest way to build every platform is the GitHub Actions workflows in `.github/workflows/`. Run `build.yml`
from the Actions tab (it is manual), or `test-build.yml` for a quick check on a branch.

## Linux

```
sudo apt-get install build-essential pkg-config libasound2-dev libjack-jackd2-dev libfreetype6-dev libgl1-mesa-dev \
  libcurl4-openssl-dev libx11-dev libxext-dev libxinerama-dev libxrandr-dev libxcursor-dev
make vst3 CONFIG=Release        # VST3
make lv2 CONFIG=Release         # LV2
make standalone CONFIG=Release  # standalone app
```

Results are under `plugin/builds/linux_vst/build/`, `plugin/builds/linux_lv2/build/` and
`standalone/builds/linux/build/`.

## CLAP

The CLAP is made with [clap-juce-extensions](https://github.com/free-audio/clap-juce-extensions) through CMake:

```
cmake -S plugin/clap -B clap-build -DCMAKE_BUILD_TYPE=Release -DPATH_TO_CLAP_EXTENSIONS=/path/to/clap-juce-extensions
cmake --build clap-build --target VialSynth_CLAP
```

`build.yml` pins the extensions to a known commit; use the same one.

## Windows

Open the project in `plugin/builds/vs17` (VST3) or `standalone/builds/vs17` with Visual Studio 2022 and build the
Release x64 configuration, or run `msbuild` on the `.vcxproj` as `build.yml` does.

## macOS

`plugin/builds/osx/Vial.xcodeproj` has the VST3 and AU targets; `standalone/builds/osx` has the standalone app.

## Releases

`release.yml` takes a `version`, builds every format and attaches `VialSynth-<version>-<os>-<format>.zip` files to a
release. It needs notes in `.github/release-notes/<version>.md` and reads the displayed version from
`kVialFxVersion` in `src/interface/editor_sections/about_section.cpp`.
