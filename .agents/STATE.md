# State

_Updated 2027-01-01 (macOS: VST3, AU and Standalone, #69)_

## Now
- Silent Riot v0.4.0 (JUCE 7 VST3/Standalone, Windows + Linux), GPL-3.0-or-later, free, public on GitHub;
  release `v0.4.0`: Linux .tar.gz, Windows .zip (+ .sha256), body = CHANGELOG `[0.4.0]`; `tone-v1` = e56ab9f.
- Tone frozen at `tone-v1` (`tests/tone_lock_tests.cpp`); silent floor −60 dB on all platforms (MSVC refs).
- CI `ubuntu-latest` is Ubuntu 26.04 (since 2026-11-06): GCC 15 defaults to `-march=x86-64-v3`, so
  Linux CI code uses FMA. Tests hold with and without FMA. `build.yml` actions are on Node 24 majors.
- `verify.sh` runs in full on Windows (Git Bash, Visual Studio generator, like `test-windows`) and uses
  the first Python 3 that runs. `SilentRiotRTStress` builds on MSVC (no lock interposition there).
- Thread rules are gates: `rt_stress --quick` in `verify.sh` and both CI test jobs (alloc/free/mutex on
  the audio thread), CI `tsan` over the cross-thread scenarios (incl. `hostsave`), verify check 8.
  The full `rt_stress` matrix runs weekly (`build.yml` schedule, with all of CI) and gates `release.yml`.
- Linux packages (`release.yml`, CI `build-linux`) build on `ubuntu-24.04` like v0.4.0, and
  `scripts/check_linux_portability.sh` fails them on AVX/FMA code or glibc > 2.39.
- macOS 11+ (arm64 + x86_64), ad-hoc signed: `scripts/package_macos.sh` checks and zips it for
  `release.yml` and CI `build-macos` (which also runs auval); CI `test-macos`. Tone lock passes on arm64.
  Tests pump the message loop through `tests/message_loop.h` (no `NSApp` in a command-line test).
- CHANGELOG `[Unreleased]`: macOS; IR LOADER panel follows automation/state loads (#43); footer OS readout.
- Presets removed (#72 tracks save/load). ASan/UBSan run all 3 test targets bar the tone lock.
- Commit as `Boris Miscenco <219343213+elarmuzik1993@users.noreply.github.com>` (exported `GIT_*` vars).
  Cloud sessions can't push tags, create labels or dispatch workflows; only the owner pushes tags.

## Next
1. Release the macOS build: try the plugin in a Mac host and on an Intel Mac, run `release.yml` by hand as
   a dry run, then bump, date the CHANGELOG and tag (CONTRIBUTING.md, Releasing).
2. Owner settings: create the `tone` label; private vulnerability reporting; "Keep my email addresses
   private"; delete stale branches (keep `main`, `feat/neural-hybrid-blend-sketch`).
3. Fix #45 (window not clamped to the screen). Owner call first: scroll, or refuse a panel that won't fit.
4. Later: donation platform (`docs/plans/2026-10-28-open-source-docs-prep.md` step 9); installers (#46/#47);
   Apple Developer ID and notarization; replace the two Pexels textures with own/CC0 photos; E3 aliasing fix → owner A/B → `tone-v2`.

## Decisions
- Tone frozen (amp + cab + effects, steady state); glitch fixes allowed while the lock passes. Never
  regenerate references without the owner's A/B. Tone-lock floor −60 dB instead of per-platform references.
- Free forever: never gate features, nag, or add a trial. No AI attribution anywhere (AGENTS.md).
- Float tests assert a bound with a stated margin over FMA rounding, never an exact zero across call sites.
- Hosts save/restore from any thread: editor settings live in `setUIProperty` (saved as root properties),
  never the live `apvts.state`; the IR list is read via locked copies. Sanitizer suppressions: third-party only.
- IR panel sync polls a list version on the editor timer; a local file load appends (keeps scroll).
- Code/CLAUDE.md/docs/dev/handoffs beat DSP spec v2.13. Delay never self-oscillates; IRs level-matched.

## Known issues
- `signoff.py`: A1/B1 fail but accepted (frozen); E3 −37.9 dBc open.
- Projects using an IR play louder (+5.4…+13.1 dB) since the IR level match (CHANGELOG).
- GUI: small low-contrast text; no screen clamp (#45). Unsigned builds (macOS quarantines them: README, Install).
- Old commits (incl. 00b2cca) carry a non-noreply email; email privacy only affects new ones.
- The squash commit for the tone-lock fix is titled "−65 dB" but the code is −60 dB.
