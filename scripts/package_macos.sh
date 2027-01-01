#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Boris Miscenco
# Checks and packages a macOS Release build into SilentRiot-<version>-macOS.zip
# and its .sha256, in the current directory. release.yml runs it, and CI's
# build-macos job runs it on every push so a PR can't break the package unseen.
#
#   cmake -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_OSX_ARCHITECTURES=arm64;x86_64"
#   cmake --build build-release
#   bash scripts/package_macos.sh build-release/SilentRiot_artefacts/Release 0.5.0
#
# Every binary must run on Apple Silicon and Intel, from macOS MIN_MACOS on. The
# bundles get an ad-hoc signature: Apple Silicon runs nothing unsigned, but it is
# not a Developer ID, so macOS still quarantines the download (README, Install).

set -euo pipefail
art=${1:?usage: package_macos.sh <SilentRiot_artefacts/Release dir> <version>}
ver=${2:?usage: package_macos.sh <SilentRiot_artefacts/Release dir> <version>}
MIN_MACOS=11.0
root=$(cd "$(dirname "$0")/.." && pwd)

fail() { echo "FAIL: $*" >&2; exit 1; }

stage="SilentRiot-${ver}-macOS"
[ ! -e "$stage" ] || fail "$stage already exists; move it away first"
mkdir "$stage"

for bundle in "VST3/Silent Riot.vst3" "AU/Silent Riot.component" "Standalone/Silent Riot.app"; do
    [ -d "$art/$bundle" ] || fail "no $bundle under $art"
    out="$stage/$(basename "$bundle")"
    ditto "$art/$bundle" "$out"

    bin="$out/Contents/MacOS/Silent Riot"
    archs=" $(lipo -archs "$bin") "
    for arch in arm64 x86_64; do
        [[ "$archs" == *" $arch "* ]] || fail "$bundle has no $arch code, only:$archs"
        # LC_BUILD_VERSION says minos; the older LC_VERSION_MIN_MACOSX says version.
        min=$(vtool -arch "$arch" -show-build "$bin" | awk '$1 == "minos" || $1 == "version" { print $2; exit }')
        [ "$min" = "$MIN_MACOS" ] || fail "$bundle ($arch) needs macOS ${min:-?}, not $MIN_MACOS"
    done

    codesign --force --sign - "$out"
    codesign --verify --strict "$out" || fail "$bundle has a broken signature"
    echo "$bundle: arm64 + x86_64, macOS $MIN_MACOS or later, ad-hoc signed"
done

# The fonts are embedded in the binaries; OFL 1.1 needs their licences to travel with them.
cp "$root/README.md" "$root/LICENSE" "$root/attribution/CREDITS.md" "$root"/resources/fonts/OFL-*.txt "$stage/"

# ditto, not zip: it keeps the bundles' signatures and permissions intact.
ditto -c -k --keepParent "$stage" "$stage.zip"
shasum -a 256 "$stage.zip" > "$stage.zip.sha256"
echo "packaged $stage.zip"
