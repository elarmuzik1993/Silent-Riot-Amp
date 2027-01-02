# State

_Updated 2027-01-02 (bundled Emerald IRs)_

## Now
- Silent Riot (JUCE 7), GPL-3.0-or-later, free, public on GitHub. Released: `v0.4.0`, Linux .tar.gz and
  Windows .zip (+ .sha256), body = CHANGELOG `[0.4.0]`. `tone-v1` = e56ab9f.
- In `main`, not released (CHANGELOG `[Unreleased]`): macOS VST3, AU and Standalone; IR LOADER panel sync
  (#43); footer OS readout; six bundled IRs (`docs/plans/2027-01-02-emerald-ir-pack.md`). `CMakeLists.txt` still says 0.4.0.
- macOS package: `scripts/package_macos.sh`, run by `release.yml` and CI `build-macos` (+ auval). Ad-hoc signed.
- Tone frozen at `tone-v1` (`docs/dev/tone-lock.md`); the lock also passes on Apple Silicon.
- CI gates and what each covers: `docs/dev/testing.md`, `.github/workflows/build.yml`. `ubuntu-latest` is
  Ubuntu 26.04, whose GCC 15 uses FMA; Linux packages stay on `ubuntu-24.04` (`release.yml` says why).
- Presets removed (#72 tracks save/load).
- Commit as `Boris Miscenco <219343213+elarmuzik1993@users.noreply.github.com>` (exported `GIT_*` vars).
  Cloud sessions can't push tags, create labels or dispatch workflows; only the owner pushes tags.

## Next
1. Play through the macOS build: the Standalone with a guitar, the VST3 and AU in a host (REAPER, Logic or
   GarageBand), an Intel Mac if possible. Then close #69.
2. Release it: run `release.yml` by hand as a dry run (`package-macos` has never run), then follow
   CONTRIBUTING.md, Releasing. Suggested version 0.5.0; owner decides.
3. Fix `tools/sr_editor_snapshot.cpp`: it writes panel, theme and scale settings to `apvts.state`, but since
   #81 the editor reads them through `setUIProperty`, so `fx`, `adv`, `theme=`, `scale=` do nothing.
4. Owner settings: create the `tone` label; private vulnerability reporting; "Keep my email addresses
   private"; delete stale branches (keep `main`, `feat/neural-hybrid-blend-sketch`).
5. Fix #45 (window not clamped to the screen). Owner call first: scroll, or refuse a panel that won't fit.
6. Later: donation platform (`docs/plans/2026-10-28-open-source-docs-prep.md` step 9); installers (#46/#47);
   own/CC0 photos for the two Pexels textures; E3 aliasing fix → owner A/B → `tone-v2`.

## Decisions
- Never regenerate tone references without the owner's A/B; one −60 dB floor, no per-platform references.
- Free forever: never gate features, nag, or add a trial.
- macOS ships without notarization until there is a Developer ID (ROADMAP.md, out of scope for 1.0).
- Float tests assert a bound with a stated margin over FMA rounding, never an exact zero across call sites.
- Sanitizer suppressions: third-party only. IR panel sync polls a list version on the editor timer.

## Known issues
- macOS: the Standalone opens and quits cleanly on Apple Silicon; sound, hosts and Intel are `unverified`.
- `signoff.py`: A1/B1 fail but accepted (frozen); E3 −37.9 dBc open. GUI: small low-contrast text.
- The kit check says CLAUDE.md + AGENTS.md + this file are over its 9000 B budget (about 22 kB).
- Old commits (incl. 00b2cca) carry a non-noreply email; email privacy only affects new ones.
