// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Boris Miscenco
// ═══════════════════════════════════════════════════════════════
// The Monolit Beatz look (docs/plans/2027-01-02-monolit-brand-ui.md): the
// palette's contrast floors and neutral greys in both themes, the logo's shape
// and its place in the header and Settings, and toggles that follow the theme.
// ═══════════════════════════════════════════════════════════════
#include <catch2/catch_test_macros.hpp>
#include "gui/BrandLogo.h"
#include "gui/ColourPalette.h"
#include "gui/FontData.h"
#include "gui/HeaderBar.h"
#include "gui/SettingsPanel.h"
#include "gui/ToggleSwitch.h"

#include <juce_events/juce_events.h>

#include <algorithm>
#include <cmath>

namespace {

struct ThemeGuard
{
    explicit ThemeGuard(int theme) { sr::Colours::setTheme(theme); }
    ~ThemeGuard() { sr::Colours::setTheme(sr::Colours::Dark); }
};

constexpr int kThemes[] = { sr::Colours::Dark, sr::Colours::Light };

// WCAG 2 contrast ratio of two opaque colours.
double contrast(juce::Colour a, juce::Colour b)
{
    const auto luminance = [](juce::Colour c) {
        const auto lin = [](double v) { return v <= 0.04045 ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4); };
        return 0.2126 * lin(c.getFloatRed()) + 0.7152 * lin(c.getFloatGreen()) + 0.0722 * lin(c.getFloatBlue());
    };
    const double la = luminance(a), lb = luminance(b);
    return (std::max(la, lb) + 0.05) / (std::min(la, lb) + 0.05);
}

// How many pixels of `img` inside `area` are clearly red.
int redPixels(const juce::Image& img, juce::Rectangle<int> area)
{
    int n = 0;
    for (int y = area.getY(); y < area.getBottom(); ++y)
        for (int x = area.getX(); x < area.getRight(); ++x)
        {
            const auto c = img.getPixelAt(x, y);
            if (c.getRed() > 150 && c.getGreen() < 90 && c.getBlue() < 120)
                ++n;
        }
    return n;
}

} // namespace

TEST_CASE("Brand palette: the accent is the logo red on dark, the website red on light", "[gui][brand]")
{
    {
        ThemeGuard guard(sr::Colours::Dark);
        CHECK(sr::Colours::accent == juce::Colour(0xFFFF0044));
    }
    ThemeGuard guard(sr::Colours::Light);
    CHECK(sr::Colours::accent == juce::Colour(0xFFCC0000));
}

TEST_CASE("Brand palette: text and accent clear 4.5:1 on a panel in both themes", "[gui][brand]")
{
    for (int theme : kThemes)
    {
        ThemeGuard guard(theme);
        for (auto c : { sr::Colours::dim, sr::Colours::label, sr::Colours::text,
                        sr::Colours::bright, sr::Colours::white, sr::Colours::accent })
        {
            INFO("theme " << theme << ", colour " << c.toString());
            CHECK(contrast(c, sr::Colours::panel) >= 4.5);
        }
        // Bold labels on an accent fill (the selected segment)
        CHECK(contrast(sr::Colours::onAccent, sr::Colours::accent) >= 3.9);
    }
}

TEST_CASE("Brand palette: the neutrals carry no tint", "[gui][brand]")
{
    for (int theme : kThemes)
    {
        ThemeGuard guard(theme);
        for (auto c : { sr::Colours::bg, sr::Colours::bg2, sr::Colours::surface, sr::Colours::panel,
                        sr::Colours::panelLight, sr::Colours::border, sr::Colours::borderHi, sr::Colours::track,
                        sr::Colours::knobBody, sr::Colours::knobBodyEdge, sr::Colours::knobFace,
                        sr::Colours::knobFaceEdge, sr::Colours::knobTick, sr::Colours::muted, sr::Colours::dim,
                        sr::Colours::label, sr::Colours::text, sr::Colours::bright, sr::Colours::white })
        {
            INFO("theme " << theme << ", colour " << c.toString());
            CHECK(c.getRed() == c.getGreen());
            CHECK(c.getGreen() == c.getBlue());
        }
    }
}

TEST_CASE("Brand logo: the path fills its artwork box, with its holes open", "[gui][brand]")
{
    const auto& p = sr::BrandLogo::path();
    REQUIRE_FALSE(p.isEmpty());
    const auto b = p.getBounds();
    CHECK(std::abs(b.getX()) < 1.0f);
    CHECK(std::abs(b.getY()) < 1.0f);
    CHECK(std::abs(b.getRight() - sr::BrandLogo::kArtW) < 1.0f);
    CHECK(std::abs(b.getBottom() - sr::BrandLogo::kArtH) < 1.0f);

    CHECK(p.contains(150.0f, 300.0f));         // M, left stem
    CHECK_FALSE(p.contains(330.0f, 600.0f));   // M, the gap under its V
    CHECK(p.contains(1700.0f, 400.0f));        // first O
    CHECK_FALSE(p.contains(1480.0f, 90.0f));   // its corner mark
    CHECK_FALSE(p.contains(3340.0f, 90.0f));   // the second O's
    CHECK_FALSE(p.contains(6090.0f, 510.0f));  // b, bowl
    CHECK_FALSE(p.contains(6655.0f, 510.0f));  // a, bowl
}

TEST_CASE("Header: the logo sits clear of the product name and the gear, in both themes", "[gui][brand]")
{
    juce::ScopedJuceInitialiser_GUI juceInit;
    sr::Fonts::init();
    sr::HeaderBar header;
    header.setSize(700, 38);

    const auto logo = header.logoArea();
    CHECK(header.getLocalBounds().toFloat().contains(logo));
    CHECK_FALSE(logo.intersects(header.nameArea()));
    CHECK_FALSE(logo.intersects(header.getGearButton().getBounds().toFloat()));
    CHECK(sr::Fonts::ui(sr::Fonts::Sizes::title, true).getStringWidthFloat("SILENT RIOT")
          <= header.nameArea().getWidth());

    for (int theme : kThemes)
    {
        ThemeGuard guard(theme);
        const auto img = header.createComponentSnapshot(header.getLocalBounds(), true, 1.0f);
        CHECK(redPixels(img, logo.getSmallestIntegerContainer()) > 300);
        // Nothing else in the header is red while the gear is off
        CHECK(redPixels(img, header.nameArea().getSmallestIntegerContainer()) == 0);
    }
}

TEST_CASE("Settings: the ABOUT logo fits beside its heading, clear of the licence", "[gui][brand][settings]")
{
    juce::ScopedJuceInitialiser_GUI juceInit;
    sr::SettingsPanel panel;
    panel.setSize(sr::SettingsPanel::panelW, panel.panelHeight());
    const auto L = panel.layout();

    CHECK(panel.getLocalBounds().reduced(sr::SettingsPanel::kPad).contains(L.aboutLogo));
    CHECK_FALSE(L.aboutLogo.intersects(L.licence));
    CHECK_FALSE(L.aboutLogo.intersects(L.aboutHead));
    CHECK_FALSE(L.aboutLogo.intersects(L.aboutDivider));
    const auto img = panel.createComponentSnapshot(panel.getLocalBounds(), true, 1.0f);
    CHECK(redPixels(img, L.aboutLogo) > 200);
}

TEST_CASE("Toggles light in the current theme's accent", "[gui][brand]")
{
    juce::ScopedJuceInitialiser_GUI juceInit;
    sr::ToggleSwitch toggle { "ON" };   // built under the dark theme, like the editor's
    CHECK(toggle.litColour() == juce::Colour(0xFFFF0044));
    {
        ThemeGuard guard(sr::Colours::Light);
        CHECK(toggle.litColour() == juce::Colour(0xFFCC0000));
    }
    sr::ToggleSwitch fixed { "ON", juce::Colours::green };
    CHECK(fixed.litColour() == juce::Colours::green);
}
