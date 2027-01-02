# Monolit Beatz brand look for Silent Riot

Design and plan. Approved by the owner on 2027-01-02.

## Why

Silent Riot should look like part of the Monolit Beatz range, next to Distortion and the website,
without becoming a copy of Distortion's screen.

## Approaches

1. **Brand colours and logo, the amp keeps its look** (picked). Recolour through the palette, add
   the logo, leave the painted hardware alone.
2. **Closer to Distortion**: its scratched red plate and Orbitron font. A stronger match, but the amp
   loses its character and every label needs refitting, because Orbitron is wider.

## Design

| Part | Before | After |
|---|---|---|
| Accent, dark theme | orange `#FF6600` | logo red `#FF0044` (Distortion's accent) |
| Accent, light theme | orange `#FF6600` | website red `#CC0000`, readable on white |
| Neutrals, both themes | blue-tinted greys | neutral black, charcoal and silver |
| Header, left | orange "SR", small "SILENT RIOT" | "SILENT RIOT" as the product name |
| Header, right | "MONOLIT" in text | the website's solid "MONOLIT beatz" logo |
| Settings, ABOUT | "Monolit Beatz" in text | the logo |
| Cab piping, hard-driven | orange to red | brand red to hot orange (`glowHot`) |

Stays: steel faceplate, brick wall, black knobs, layout, Oxanium, and the green/yellow/red meters,
whose colours carry meaning. No DSP file changes.

The logo is always `#FF0044`, in both themes, as on the website. It is drawn from a path traced from
the website's `images/logo.png`, so it stays sharp at every UI scale.

## Plan

- [x] `tools/sr_editor_snapshot.cpp`: write the panel, theme and scale options through
      `setUIProperty`, so the tool can render both themes again.
- [x] `ColourPalette.h`: the values above, plus `onAccent` (text on an accent fill) and `glowHot`.
- [x] `ToggleSwitch`: read the accent when painting, so its lamps follow the theme.
- [x] `BrandLogo.h`: the logo path; drawn by `HeaderBar` and `SettingsPanel`.
- [x] Tests: `tests/gui_brand_tests.cpp` (contrast floors, neutral greys, logo shape and fit, toggles
      follow the theme); `tests/glow_colour_tests.cpp` for the new hot end.
- [x] UI spec, GUI docs, credits, changelog, screenshots.
