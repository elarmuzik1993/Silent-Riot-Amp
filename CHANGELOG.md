# Changelog

All notable changes to Silent Riot are recorded here. The format follows
[Keep a Changelog 1.1](https://keepachangelog.com/en/1.1.0/), and the project uses
[Semantic Versioning](https://semver.org/spec/v2.0.0.html). Until 1.0, a minor version
bump may change the sound, so read **Changed** before upgrading a session you care about.

Each release's section here is also the body of its GitHub Release. Numbers in brackets are
pull requests.

## [Unreleased]

### Added

- **macOS**: Silent Riot now runs on macOS 11 and later, on Apple Silicon and Intel, as VST3,
  Standalone and **AU** (for Logic Pro and GarageBand). It sounds the same as on Windows and
  Linux. The builds are not notarized by Apple, so macOS blocks them until you clear the
  download flag: see Install in the README. [#69]
- **Six bundled cabinet IRs**: Jester's Emerald Pack (CC0), a real Marshall 1960AX 4x12 with
  Greenbacks. Pick them in the IR LOADER, between the built-in cab and your own IRs. The amp still
  opens on the built-in cab, and saved projects and automation play the same IRs as before.

### Changed

- A project takes up to 26 IRs of your own instead of 32, because the bundled ones use IR
  Selection 27 to 32. A project already saved with more keeps them all.

### Fixed

- The IR LOADER panel now follows host automation of the IR selection and a loaded session or
  state: its list, highlight and the IR bar's name update within a frame instead of showing the
  old IR until the editor reopens. [#43]
- The footer shows the oversampling factor the amp runs at (4x by default) from the moment the
  plugin opens, instead of "1x OS" until audio first plays.

## [0.4.0] - 2026-11-02

The first tagged release. It collects everything below; **projects that use a cabinet IR
play louder** (see Changed).

### Removed

- The five factory presets and the header preset browser. The amp opens on its default settings
  only; saving and loading presets is tracked as an open issue. The `presetIndex` parameter is gone;
  old sessions load fine and ignore it. The sound is unchanged.

### Changed

- CREDITS and AI_USAGE moved into `attribution/` (`attribution/CREDITS.md`, `attribution/AI_USAGE.md`). Release bundles still ship CREDITS.md at their top level.
- The IR LOADER now sits directly under the amp, above EFFECTS, so the head and its cab read
  as one rig; Tab reaches the IR LOADER bar before the EFFECTS controls.
- A more compact window: 716 px instead of 922 with IR LOADER and EFFECTS open. The UTILITY card
  is gone: INPUT and THRESH sit beside the IN meter, OUTPUT and WIDTH beside the OUT meter. EFFECTS
  is one row (BOOST | DELAY | REVERB), DELAY's SYNC and PP are jewels beside its ON, the section
  bars are slimmer, and LOAD IR moves to the IR LOADER's top left. Layout only: no parameter,
  saved-session or sound change [#66].
- DELAY: the row of sync-division buttons is gone. A **SYNC** bat toggle, stacked over PP
  on the card's left like the amp's 7W/CAB/PWR switches, turns the TIME knob into the
  division selector (1/16 to 1/2, one click per division); with SYNC off it sets
  milliseconds as before. Saved sessions and automation are unaffected.
- **Projects that use a cabinet IR play louder: +5.4 to +13.1 dB, depending on the IR and
  sample rate.** Every IR is now level-matched to the built-in cabinet; before, IRs played
  about 11 dB quieter, and 3 dB louder at 96 kHz than at 48 kHz. Turn OUTPUT down, or the
  host fader, when reopening a session saved with an IR. [#35]
- Silent Riot is free and open source under the **GNU GPL v3 or later**, funded by optional
  support. No features are gated. [#34]
- The amp's feel was re-calibrated against measurements, not by ear [#20, #33]:
  - GAIN has a usable sweep: noon is no longer near-silent and the drive is no longer
    squeezed into the last quarter of the dial.
  - VOLUME now drives the power tubes the way a real master does: more sag and touch
    sensitivity (dynamics respond about 4× more to picking strength), and the top half of
    the knob spreads about 12 dB of level instead of about 1 dB.
  - The power tubes draw realistic current, so the power section compresses and sags
    instead of sitting flat.
- SHAPE is now a 3-band control (low shelf, mid bell, high shelf) that sweeps from warm and
  mid-forward to scooped. It replaces the Vox-style cut control.
- New knob look: an arc with five ticks. Better contrast and a consistent type scale
  across the UI. The effects section is more compact. [#19, #21, #23, #24, #27]
- The tempo-synced delay can now reach 2000 ms (a half note at 60 BPM) instead of being
  cut at 1000 ms. [#33]
- Documentation reorganised into `docs/manual/`, `docs/dev/`, `docs/design/`,
  `docs/records/` and `docs/plans/`, with an index at `docs/README.md`.

### Added

- The amp's faceplate now reacts to playing: its orange piping glows with the output level and
  shifts toward red as the amp compresses, and the pilot lamp's glow breathes with it. Visual
  only: nothing about the sound, presets or saved sessions changes, and the window does not grow.
- `attribution/AI_USAGE.md`, an AI addendum: the scope of AI usage, the AI-assisted workflow, the
  author's contributions, ownership of the work and the non-infringement warranty limitation.
  `attribution/CREDITS.md` now says the implementation is AI-assisted.
- **EFFECTS panel** [#13, #18]:
  - UTILITY card: noise gate, a stereo widener (stereo tracks), and INPUT/OUTPUT level trims [#20].
  - BOOST: LEVEL, TIGHT and BRIGHT.
  - DELAY: an analog/tape-voiced delay with ping-pong and tempo sync.
  - REVERB: a spring reverb.
- **Live tuner** at the top of the plugin. It works with the amp powered off, and it can
  mute the output while you tune. [#17]
- User cabinet IR loading, by drag-and-drop or file browser, with up to 32 IRs per
  session. [#16]
- The IR LOADER opens on a drawn 2x12 cabinet with arrows that step through the
  built-in cab and every loaded IR; a CAB | LIBRARY switch brings back the list. The
  arrows are the first way back to the built-in cab from the plugin itself.
- The plugin reports its latency exactly, so hosts line it up with other tracks. [#33]
- Keyboard control of every knob (arrows, Page Up/Down). Presets recall. A Settings panel
  with UI scale, meter ballistics and theme. [#3]

### Fixed

- The INPUT and OUTPUT meters read almost nothing: they filled the bar in proportion to linear
  level, so a normal guitar signal (−18 dBFS) lit 3 of 24 segments. The bar now spans −60…0 dBFS. [#62]
- A single NaN or infinite input sample (from a misbehaving plugin upstream, say) no longer
  silences the amp for the rest of the session; bad samples are replaced with silence on
  the way in, in bypass too. [#57]
- A host that sends a larger audio block than it announced no longer crashes the plugin. [#57]
- Changing the oversampling factor or automating the cab IR no longer calls the host or
  the message queue from the audio thread, which could cause dropouts. [#57]
- The tuner no longer reads audio while it is being written. [#57]
- Standalone: the second input of an interface (Input 2 on a Komplete Audio 6, for example)
  can now play through the amp. The audio dialog offers inputs only in pairs and the amp
  hears the first of the pair, so Input 2 was silent. Settings (gear) now has an **INPUT**
  choice, shown only in the standalone, that plays through any single input and is
  remembered with your audio device.
- No more burst of noise or level when a session starts or the plugin is re-enabled. [#33]
- No more 17.7 Hz motorboating with nothing plugged in at gain 9 and above. [#20]
- The phase inverter no longer oscillates at a constant input (its solver did not converge). [#20]
- The volume knob no longer distorts and loses signal above noon.
- The delay no longer runs away into self-oscillation at high FEEDBACK. [#33]
- Delay and reverb no longer replay stale echoes when switched back on. [#33]
- Turning the reverb SIZE no longer clicks or warbles. [#33]
- Switching between the built-in cabinet, an IR and cab off now fades instead of
  clicking. A restored session plays its IR from the first block, not a dry burst. [#35]
- IRs longer than 8192 samples are cut with a short fade instead of a click. [#35]
- 2× and 8× oversampling sessions no longer drop out on their first blocks after
  loading. [#33]
- The grid current readout is correct (it read 7.8× low). The output meter reads 0 while
  the tuner mutes. [#33]
- IRs that are silent, corrupt (NaN/Inf), or at an unsupported sample rate are refused on
  load. Restoring a session no longer shifts IRs onto the wrong slot. [#16, #33]
- Changing the oversampling factor no longer resets SHAPE to noon. [#20]
- On Linux, the standalone window can be dragged again (it was pinned to the top of the
  screen). [#15]
- The aliasing of the output limiter in IR mode is fixed. The phase inverter starts
  cleanly after a sample-rate or oversampling change. [#9]
- The preset arrows and the tuner's flat/sharp marks draw properly instead of as empty
  boxes, and the GAIN, SHAPE and VOLUME tooltips no longer show garbled characters. The
  tuner's note name no longer overlaps its flat mark.
- The PI and PRE supply bars in ADVANCED no longer read full at idle, so they show sag.
- The EFFECTS panel matches the amp's faceplate: its knobs are the same satin pointer
  knobs at a smaller size, the knob names are larger, the cards sit on the same panel, and
  the ON and PP switches are small glass jewels that light up instead of faint thin bars.

### Known issues

- The IR LOADER panel does not refresh when the IR selection changes from host automation
  or from loading a project: the sound follows, but the panel's list and highlight keep
  showing the old IR. [#43]
- The window grows as you open panels and is not limited to the screen: with every panel
  open at a large UI scale it can be taller than a small display. Close a panel or pick a
  smaller UI scale in Settings. [#45]

[Unreleased]: https://github.com/elarmuzik1993/Silent-Riot-Amp/compare/v0.4.0...HEAD
[0.4.0]: https://github.com/elarmuzik1993/Silent-Riot-Amp/releases/tag/v0.4.0
[#43]: https://github.com/elarmuzik1993/Silent-Riot-Amp/issues/43
[#45]: https://github.com/elarmuzik1993/Silent-Riot-Amp/issues/45
[#69]: https://github.com/elarmuzik1993/Silent-Riot-Amp/issues/69
