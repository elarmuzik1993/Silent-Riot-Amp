# Silent Riot

**Silent Riot** is a free, open-source guitar amp simulator (VST3, AU and Standalone)
that models a classic small tube amp, with the Orange Tiny Terror as its reference: two
12AX7 preamp stages, a long-tail-pair phase inverter and a push-pull pair of EL84 power tubes. It has three knobs (GAIN, SHAPE,
VOLUME) and a 15W/7W switch. The amp is modelled stage by stage, including the power
supply, cathode sag and grid conduction, so it cleans up when you play softly, sags when
you dig in, and gets its feel from the circuit rather than from a fixed curve.

![Silent Riot main window](resources/images/silent-riot-main.png)

> **Status: pre-1.0.**
> - The tone is frozen for this release series (`tone-v1`); a later voicing would ship
>   as a clearly marked tone update, never silently.
> - There are no bundled speaker IRs yet. Use the built-in filter cabinet, or load your
>   own impulse responses.
> - Windows, Linux and macOS (11 or later, Apple Silicon and Intel). AU is macOS only.
> - Builds are not code-signed yet, so Windows may show a SmartScreen warning the first
>   time, and macOS blocks the download until you [clear it](#macos). Known issues are listed in the [CHANGELOG](CHANGELOG.md).

## Features

- **One amp, modelled in depth.** Koren tube models for every stage, an asymmetric
  long-tail-pair phase inverter, a cathode-biased EL84 push-pull output, and a power
  supply that droops and sags under load.
- **Three controls that interact like a real amp.** GAIN sets the preamp drive. SHAPE
  sweeps from warm and mid-forward to scooped. VOLUME drives the power stage, so it
  changes the feel as well as the level.
- **15W / 7W** power modes.
- **Cabinet:** a built-in filter cab, or your own WAV impulse responses, level-matched
  so switching between them doesn't jump in loudness.
- **Effects:** noise gate, stereo width, input/output trims, boost, tempo-syncable
  delay and spring reverb.
- **Always-on tuner** on the DI input. It still works with the amp muted.
- **Oversampling** at 2×, 4× or 8×, with an exact latency reported to the host. For now it is
  set from the host's parameter list (**Oversample**); an on-screen control is planned.

![The EFFECTS panel](resources/images/effects-panel.png)

## Install

Download the archive for your system from the
[latest release](https://github.com/elarmuzik1993/Silent-Riot-Amp/releases/latest),
unpack it, and copy the plugin into place (or build from source, below):

| OS | Plugin goes in | Standalone |
|---|---|---|
| Linux | `~/.vst3/` (per user) or `/usr/lib/vst3/` | run `Silent Riot` from the unpacked archive |
| Windows | `C:\Program Files\Common Files\VST3\` | run `Silent Riot.exe` |
| macOS | `Silent Riot.vst3` in `~/Library/Audio/Plug-Ins/VST3/`, `Silent Riot.component` (AU, for Logic Pro and GarageBand) in `~/Library/Audio/Plug-Ins/Components/` | move `Silent Riot.app` to Applications |

Then insert it on a mono or stereo guitar track. The [manual's quick start](docs/manual/README.md#quick-start)
covers input level and a first tone.

### macOS

The Mac builds are not notarized by Apple, so macOS blocks them after a browser download.
Once the files are in place, clear the download flag in Terminal, for whichever you installed:

```bash
xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/VST3/"Silent Riot.vst3"
xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/Components/"Silent Riot.component"
xattr -dr com.apple.quarantine "/Applications/Silent Riot.app"
```

Then restart your host so it rescans. The standalone asks for the microphone the first time:
allow it, as that is how macOS names every audio input, your interface included.

## Build from source

On Ubuntu:

```bash
./scripts/install-deps.sh     # build dependencies, once
./scripts/build.sh release    # Release build
bash scripts/verify.sh        # optional: static checks + the full test suite
```

JUCE and Catch2 are fetched automatically. Windows (MSVC), macOS, CMake options and output
paths are covered in [docs/dev/building.md](docs/dev/building.md).

## Documentation

| Where | What |
|---|---|
| [User manual](docs/manual/README.md) | Controls, effects, cabinets and IRs, presets and settings, tuner, automation parameters |
| [Developer docs](docs/dev/) | [Building](docs/dev/building.md), [testing](docs/dev/testing.md), [architecture](docs/dev/architecture.md), [tone sign-off](docs/dev/tone-signoff.md) |
| [Docs index](docs/README.md) | Every document, and whether it is current or a dated record |
| [CHANGELOG.md](CHANGELOG.md) | What changed, in player terms |
| [ROADMAP.md](ROADMAP.md) | The plan to 1.0 |

## Contributing

Bug reports, tone feedback and focused fixes are welcome. Read
[CONTRIBUTING.md](CONTRIBUTING.md) first: every change passes `bash scripts/verify.sh`
and comes with a test. If something sounds wrong, the **Tone feedback** issue form asks
for your settings and a short DI clip, which is what makes a report actionable.

This project follows a [Code of Conduct](CODE_OF_CONDUCT.md). Please report
vulnerabilities privately as described in [SECURITY.md](SECURITY.md).

## Support

Optional donations are planned; the project will always be free, with no gated features.

## Licence and credits

Copyright © 2026 Boris Miscenco (Monolit Beatz).
Licensed under the GNU General Public License v3 or later; see [LICENSE](LICENSE).

The DSP code is original work, written from scratch; the circuit it models is not. It is
based on the publicly documented architecture of the Orange Tiny Terror, which is not
affiliated with or endorsed by this project. The tube models use the published Koren
equations with datasheet parameters, and no code is taken from other amp simulators.
[CREDITS.md](attribution/CREDITS.md) has the full statement and the third-party licences: JUCE
(GPLv3), and the Oxanium font (SIL Open Font License 1.1).
Silent Riot is built with AI-assisted implementation under the author's design, direction and
review; [AI_USAGE.md](attribution/AI_USAGE.md) sets out the scope.
