// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Boris Miscenco
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

namespace sr::Colours {

// The Monolit Beatz palette: brand red on neutral black, charcoal and silver,
// shared with the Distortion plugin and monolitbeatz.com.
//
// Runtime-swappable. Components read these at paint time, so changing
// them via setTheme() + a top-level repaint re-themes the whole UI. GUI code is
// message-thread only, so plain mutable globals are safe here.
inline juce::Colour bg         { 0xFF0A0A0A };
inline juce::Colour bg2        { 0xFF0C0C0C };
inline juce::Colour surface    { 0xFF101010 };
inline juce::Colour panel      { 0xFF121212 };
inline juce::Colour panelLight { 0xFF161616 };

inline juce::Colour border     { 0xFF1E1E1E };
inline juce::Colour borderHi   { 0xFF2A2A2A };
inline juce::Colour track      { 0xFF2B2B2B };

// Rotary knob ramp — body sits slightly darker than the inner face so the two
// circles read apart at small sizes. Ticks are the only scale marking (there is
// no inactive range track), so they carry more weight than a normal dim label.
inline juce::Colour knobBody     { 0xFF171717 };
inline juce::Colour knobBodyEdge { 0xFF2B2B2B };
inline juce::Colour knobFace     { 0xFF1C1C1C };
inline juce::Colour knobFaceEdge { 0xFF242424 };
inline juce::Colour knobTick     { 0xFF747474 };

// Text ramp, ordered muted < dim < label < text < bright < white. Every tier that
// carries text clears 4.5:1 against `panel`; `muted` (3.7:1) is decoration only —
// tick marks and meter grid, never a glyph.
inline juce::Colour muted      { 0xFF6E6E6E };
inline juce::Colour dim        { 0xFF828282 };
inline juce::Colour label      { 0xFFA6A6A6 };
inline juce::Colour text       { 0xFFC8C8C8 };
inline juce::Colour bright     { 0xFFE2E2E2 };
inline juce::Colour white      { 0xFFF6F6F6 };

// Brand red: the logo's #FF0044 on dark, the website's #CC0000 on light, where
// the neon red is too pale for small text. Both clear 4.5:1 against `panel`.
inline juce::Colour accent     { 0xFFFF0044 };
inline juce::Colour accentDim  { 0xFFCC0036 };
inline juce::Colour accentLo   { 0xFFCC0036 };

// Text on an accent fill. White in both themes, unlike `white`, which is the
// strongest text tier and turns near-black in the light theme.
inline const juce::Colour onAccent { 0xFFFFFFFF };

// The hard-driven end of the cab's piping glow, which starts at `accent`. Its
// own colour because brand red to `red` would not read as a change.
inline juce::Colour glowHot    { 0xFFFF6600 };

inline juce::Colour green      { 0xFF2DD4A0 };
inline juce::Colour greenDim   { 0xFF1A8060 };
inline juce::Colour yellow     { 0xFFE8C840 };
inline juce::Colour red        { 0xFFE84040 };
inline juce::Colour teal       { 0xFF00CCB0 };
inline juce::Colour tealDim    { 0xFF009980 };

enum Theme { Dark = 0, Light = 1 };

// Apply a theme by reassigning the palette globals. Caller must repaint the UI
// afterwards.
inline void setTheme(int themeIndex)
{
    if (themeIndex == Light)
    {
        bg         = juce::Colour(0xFFF4F4F4);
        bg2        = juce::Colour(0xFFFBFBFB);
        surface    = juce::Colour(0xFFFFFFFF);
        panel      = juce::Colour(0xFFFFFFFF);
        panelLight = juce::Colour(0xFFEAEAEA);

        border     = juce::Colour(0xFFD4D4D4);
        borderHi   = juce::Colour(0xFFBCBCBC);
        track      = juce::Colour(0xFFD6D6D6);

        knobBody     = juce::Colour(0xFFEAEAEA);
        knobBodyEdge = juce::Colour(0xFFCACACA);
        knobFace     = juce::Colour(0xFFF7F7F7);
        knobFaceEdge = juce::Colour(0xFFDEDEDE);
        knobTick     = juce::Colour(0xFF8C8C8C);

        muted      = juce::Colour(0xFF969696);
        dim        = juce::Colour(0xFF6E6E6E);
        label      = juce::Colour(0xFF505050);
        text       = juce::Colour(0xFF343434);
        bright     = juce::Colour(0xFF222222);
        white      = juce::Colour(0xFF0F0F0F);

        accent     = juce::Colour(0xFFCC0000);
        accentDim  = juce::Colour(0xFFA30000);
        accentLo   = juce::Colour(0xFF990000);
        glowHot    = juce::Colour(0xFFF07800);

        green      = juce::Colour(0xFF1FA37C);
        greenDim   = juce::Colour(0xFF1A8060);
        yellow     = juce::Colour(0xFFC79A1E);
        red        = juce::Colour(0xFFD43535);
        teal       = juce::Colour(0xFF009E88);
        tealDim    = juce::Colour(0xFF007A68);
    }
    else // Dark (default)
    {
        bg         = juce::Colour(0xFF0A0A0A);
        bg2        = juce::Colour(0xFF0C0C0C);
        surface    = juce::Colour(0xFF101010);
        panel      = juce::Colour(0xFF121212);
        panelLight = juce::Colour(0xFF161616);

        border     = juce::Colour(0xFF1E1E1E);
        borderHi   = juce::Colour(0xFF2A2A2A);
        track      = juce::Colour(0xFF2B2B2B);

        knobBody     = juce::Colour(0xFF171717);
        knobBodyEdge = juce::Colour(0xFF2B2B2B);
        knobFace     = juce::Colour(0xFF1C1C1C);
        knobFaceEdge = juce::Colour(0xFF242424);
        knobTick     = juce::Colour(0xFF747474);

        muted      = juce::Colour(0xFF6E6E6E);
        dim        = juce::Colour(0xFF828282);
        label      = juce::Colour(0xFFA6A6A6);
        text       = juce::Colour(0xFFC8C8C8);
        bright     = juce::Colour(0xFFE2E2E2);
        white      = juce::Colour(0xFFF6F6F6);

        accent     = juce::Colour(0xFFFF0044);
        accentDim  = juce::Colour(0xFFCC0036);
        accentLo   = juce::Colour(0xFFCC0036);
        glowHot    = juce::Colour(0xFFFF6600);

        green      = juce::Colour(0xFF2DD4A0);
        greenDim   = juce::Colour(0xFF1A8060);
        yellow     = juce::Colour(0xFFE8C840);
        red        = juce::Colour(0xFFE84040);
        teal       = juce::Colour(0xFF00CCB0);
        tealDim    = juce::Colour(0xFF009980);
    }
}

} // namespace sr::Colours
