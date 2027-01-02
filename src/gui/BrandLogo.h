// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Boris Miscenco
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

// The solid "MONOLIT beatz" logo, as on monolitbeatz.com. A path rather than an
// image, so it stays sharp at every UI scale and adds no resource.
namespace sr::BrandLogo {

// The logo's own red, the same in both themes (it does not follow Colours::accent).
inline const juce::Colour colour { 0xFFFF0044 };

// Artwork size in the path's units; the logo is always drawn at this aspect.
inline constexpr float kArtW = 7200.0f, kArtH = 635.0f;
inline constexpr float widthFor(float height) { return height * kArtW / kArtH; }

// Traced from the website's images/logo.png: one line per letter, the holes
// (the O corner marks, and the bowls of b, e and a) as their own outlines.
inline const juce::Path& path()
{
    static const juce::Path logo = [] {
        auto p = juce::Drawable::parseSVGPath(
            // M
            "M0 0L313 0L313 627L0 627Z M314 0L941 0L627 627Z M941 0L1254 0L1254 627L941 627Z "
            // O
            "M1396 0L2022 0L2022 627L1396 627Z M1459 64L1586 64L1586 127L1522 127L1522 191L1459 191Z "
            // N
            "M2163 0L2476 0L2476 627L2163 627Z M2477 0L2790 313L2790 0L3104 0L3104 627L2790 627Z "
            // O
            "M3244 0L3871 0L3871 627L3244 627Z M3308 64L3434 64L3434 127L3371 127L3371 191L3308 191Z "
            // L
            "M4013 0L4326 0L4326 627L4013 627Z M4640 314L4640 627L4327 627Z "
            // I
            "M4771 0L5085 0L5085 627L4771 627Z "
            // T
            "M5225 0L5538 0L5225 313Z M5539 0L5852 0L5852 627L5539 627Z M5993 0L6306 0L6306 313Z "
            // b
            "M5964 294L5964 628L6024 628L6026 601L6038 614L6054 624L6068 630L6086 634L6106 635L6124 633"
            "L6142 628L6160 619L6180 603L6197 584L6209 564L6217 538L6220 512L6218 484L6212 460L6201 438"
            "L6184 418L6166 401L6144 389L6120 383L6092 382L6064 388L6044 399L6026 416L6025 294Z "
            "M6044 460L6054 451L6066 445L6076 442L6092 441L6106 442L6120 446L6132 453L6141 462L6149 472"
            "L6154 484L6157 496L6158 512L6156 526L6152 538L6147 548L6137 558L6126 567L6116 572L6104 575"
            "L6088 576L6064 571L6054 565L6042 555L6034 544L6029 534L6025 508L6026 494L6030 480L6035 470Z "
            // e
            "M6286 419L6269 440L6259 460L6252 486L6251 510L6253 536L6260 560L6272 582L6288 601L6310 617"
            "L6332 627L6356 633L6386 635L6414 632L6436 625L6456 614L6472 600L6486 584L6438 555L6422 569"
            "L6406 576L6384 579L6362 577L6346 572L6332 563L6323 552L6316 534L6496 534L6498 522L6498 500"
            "L6493 468L6480 438L6460 414L6442 400L6420 389L6396 383L6372 382L6346 385L6324 392L6304 403Z "
            "M6330 455L6344 445L6360 439L6378 438L6396 440L6412 447L6422 457L6432 470L6436 486L6316 486"
            "L6319 472Z "
            // a
            "M6566 414L6549 434L6536 458L6529 482L6527 504L6528 528L6535 556L6547 580L6565 602L6578 613"
            "L6594 623L6610 630L6628 634L6650 635L6682 629L6702 618L6720 601L6722 628L6783 628L6783 390"
            "L6722 389L6720 416L6704 400L6684 389L6662 383L6634 382L6616 385L6596 392L6580 402Z "
            "M6608 460L6616 452L6630 445L6640 442L6656 441L6670 442L6682 446L6694 452L6704 461L6712 472"
            "L6718 484L6721 498L6721 512L6720 526L6716 538L6710 548L6702 558L6692 566L6680 572L6668 575"
            "L6652 576L6628 571L6616 564L6607 556L6599 546L6593 534L6590 524L6589 506L6590 492L6594 480Z "
            // t
            "M6860 340L6860 389L6819 389L6819 448L6860 448L6860 554L6862 572L6867 590L6872 600L6881 612"
            "L6890 619L6902 624L6932 630L6976 628L6976 572L6938 571L6928 566L6923 558L6922 448L6976 448"
            "L6976 389L6922 389L6922 322Z "
            // z
            "M7016 389L7194 389L7195 430L7094 570L7200 570L7200 628L7011 628L7011 586L7111 447L7016 447Z");
        p.setUsingNonZeroWinding(false);   // even-odd, so the holes stay open
        return p;
    }();
    return logo;
}

// Draws the logo as large as `area` allows, centred in it.
inline void draw(juce::Graphics& g, juce::Rectangle<float> area)
{
    g.setColour(colour);
    g.fillPath(path(), juce::RectanglePlacement(juce::RectanglePlacement::centred)
                           .getTransformToFit({ 0.0f, 0.0f, kArtW, kArtH }, area));
}

} // namespace sr::BrandLogo
