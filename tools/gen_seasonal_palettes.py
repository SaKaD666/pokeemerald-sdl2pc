#!/usr/bin/env python3
"""Generate seasonal palettes for the outdoor secondary tilesets.

The `seasons` branch of BelialClover/pokeemerald hand-made summer/autumn/winter
palettes for the primary `general` tileset only. This script derives the same
look for the secondary tilesets: the green colors already remapped by the
branch are reused as-is, and any other vegetation-like green is shifted the
same way as the closest remapped color.

Outputs (all committed, re-run this script to regenerate them):
  data/tilesets/secondary/<name>/palettes/{summer,autumn,winter}/NN.pal
  src/data/tilesets/seasonal_graphics.h
  .palettesSummer/.palettesAutumn/.palettesWinter fields in src/data/tilesets/headers.h
  the include of seasonal_graphics.h in src/tilesets.c

Usage: python3 tools/gen_seasonal_palettes.py
"""
import colorsys
import os
import re
import shutil
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TILESETS = os.path.join(ROOT, "data", "tilesets")
PRIMARY_PALS = os.path.join(TILESETS, "primary", "general", "palettes")

SEASONS = ["summer", "autumn", "winter"]
FIELDS = {"summer": "palettesSummer", "autumn": "palettesAutumn", "winter": "palettesWinter"}

# Outdoor secondary tilesets that get seasonal palettes (indoor ones are left alone).
OUTDOOR = [
    "petalburg", "rustboro", "dewford", "slateport", "mauville", "lavaridge",
    "fallarbor", "fortree", "lilycove", "mossdeep", "ever_grande", "pacifidlog",
    "sootopolis", "island_harbor", "battle_frontier_outside_east",
    "battle_frontier_outside_west",
]

FIRST_SECONDARY_PAL = 6   # NUM_PALS_IN_PRIMARY
LAST_SECONDARY_PAL = 12   # NUM_PALS_TOTAL - 1


def read_pal(path):
    with open(path, "rb") as f:
        raw = f.read()
    eol = "\r\n" if b"\r\n" in raw else "\n"
    lines = raw.decode("ascii").split(eol)
    colors = [tuple(int(v) for v in l.split()) for l in lines[3:] if l.strip()]
    return lines[:3], colors, eol


def write_pal(path, header, colors, eol):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    text = eol.join(header + ["%d %d %d" % c for c in colors]) + eol
    with open(path, "wb") as f:
        f.write(text.encode("ascii"))


def hsv(c):
    h, s, v = colorsys.rgb_to_hsv(*(x / 255.0 for x in c))
    return h * 360.0, s, v


def is_green(c, min_sat, min_val):
    h, s, v = hsv(c)
    return 65.0 <= h <= 170.0 and s >= min_sat and v >= min_val


def hue_delta(a, b):
    d = abs(a - b) % 360.0
    return min(d, 360.0 - d)


def load_known_remaps():
    """spring color -> {season: color}, from the branch's primary palettes."""
    known = {}
    for n in ("01", "02", "03", "05"):
        _, base, _ = read_pal(os.path.join(PRIMARY_PALS, n + ".pal"))
        for season in SEASONS:
            _, out, _ = read_pal(os.path.join(PRIMARY_PALS, season, n + ".pal"))
            for i in range(1, 16):
                if base[i] != out[i] and is_green(base[i], 0.2, 0.2):
                    known.setdefault(base[i], {}).setdefault(season, out[i])
    return known


def convert(color, season, known):
    if color in known and season in known[color]:
        return known[color][season]
    # Dull or dark greens (ground, shadows) are left untouched.
    if not is_green(color, 0.35, 0.25):
        return color

    h, s, v = hsv(color)

    def dist(k):
        kh, ks, kv = hsv(k)
        return hue_delta(h, kh) / 360.0 + 0.5 * abs(s - ks) + 0.5 * abs(v - kv)

    ref = min((k for k in known if season in known[k]), key=dist)
    rh, rs, rv = hsv(ref)
    oh, os_, ov = hsv(known[ref][season])
    # Go to the reference's target hue, keeping a little of the original hue spread.
    nh = (oh + 0.3 * ((h - rh + 180.0) % 360.0 - 180.0)) % 360.0
    if season == "autumn":
        # Stay in the red-orange-yellow range, never drift towards magenta.
        nh = min(55.0, max(4.0, (nh + 180.0) % 360.0 - 180.0))
    ns = min(1.0, max(0.0, s * (os_ / rs if rs else 1.0)))
    nv = min(1.0, max(0.0, v * (ov / rv if rv else 1.0)))
    r, g, b = colorsys.hsv_to_rgb(nh / 360.0, ns, nv)
    # Keep the 5-bit GBA precision used by the rest of the palettes.
    return tuple(min(255, int(round(x * 31)) * 255 // 31) for x in (r, g, b))


def find_tileset_names():
    """secondary dir -> C name (e.g. ever_grande -> EverGrande), from graphics.h."""
    path = os.path.join(ROOT, "src", "data", "tilesets", "graphics.h")
    with open(path, encoding="utf-8") as f:
        text = f.read()
    names = {}
    pattern = re.compile(
        r"const u16 gTilesetPalettes_(\w+)\[\]\[16\]\s*=\s*\{\s*INCGFX_U16\(\"data/tilesets/secondary/(\w+)/palettes/00\.pal\"")
    for m in pattern.finditer(text):
        names[m.group(2)] = m.group(1)
    return names


def main():
    known = load_known_remaps()
    names = find_tileset_names()
    seasonal = {}  # dir -> {season: [list of 16 relative pal paths]}

    for d in OUTDOOR:
        if d not in names:
            sys.exit("no gTilesetPalettes_ entry found for secondary/%s" % d)
        pal_dir = os.path.join(TILESETS, "secondary", d, "palettes")
        for season in SEASONS:
            shutil.rmtree(os.path.join(pal_dir, season), ignore_errors=True)
        for season in SEASONS:
            entries = []
            changed = False
            for i in range(16):
                spring = "data/tilesets/secondary/%s/palettes/%02d.pal" % (d, i)
                if FIRST_SECONDARY_PAL <= i <= LAST_SECONDARY_PAL:
                    header, colors, eol = read_pal(os.path.join(pal_dir, "%02d.pal" % i))
                    out = [colors[0]] + [convert(c, season, known) for c in colors[1:]]
                    if out != colors:
                        write_pal(os.path.join(pal_dir, season, "%02d.pal" % i), header, out, eol)
                        spring = "data/tilesets/secondary/%s/palettes/%s/%02d.pal" % (d, season, i)
                        changed = True
                entries.append(spring)
            if changed:
                seasonal.setdefault(d, {})[season] = entries

    # seasonal_graphics.h
    out = ["// Generated by tools/gen_seasonal_palettes.py - do not edit by hand.", ""]
    for d in OUTDOOR:
        for season in SEASONS:
            if season not in seasonal.get(d, {}):
                continue
            out.append("const u16 gTilesetPalettes_%s_%s[][16] =" % (names[d], season.capitalize()))
            out.append("{")
            for p in seasonal[d][season]:
                out.append('    INCGFX_U16("%s", ".gbapal"),' % p)
            out.append("};")
            out.append("")
    with open(os.path.join(ROOT, "src", "data", "tilesets", "seasonal_graphics.h"), "w", newline="") as f:
        f.write("\n".join(out))

    # headers.h fields
    hpath = os.path.join(ROOT, "src", "data", "tilesets", "headers.h")
    with open(hpath, encoding="utf-8", newline="") as f:
        text = f.read()
    eol = "\r\n" if "\r\n" in text else "\n"
    for d in OUTDOOR:
        for season in reversed(SEASONS):
            if season not in seasonal.get(d, {}):
                continue
            arr = "gTilesetPalettes_%s_%s" % (names[d], season.capitalize())
            field = "    .%s = %s," % (FIELDS[season], arr)
            if field in text:
                continue
            block = re.compile(r"(\.palettes = gTilesetPalettes_%s,.*?\.callback = [^\r\n]*,)" % names[d], re.S)
            m = block.search(text)
            if not m:
                sys.exit("tileset block for %s not found in headers.h" % names[d])
            text = text[:m.end()] + eol + field + text[m.end():]
    with open(hpath, "w", encoding="utf-8", newline="") as f:
        f.write(text)

    # tilesets.c include
    cpath = os.path.join(ROOT, "src", "tilesets.c")
    with open(cpath, encoding="utf-8", newline="") as f:
        text = f.read()
    inc = '#include "data/tilesets/seasonal_graphics.h"'
    if inc not in text:
        eol = "\r\n" if "\r\n" in text else "\n"
        anchor = '#include "data/tilesets/graphics.h"' + eol
        text = text.replace(anchor, anchor + inc + eol)
        with open(cpath, "w", encoding="utf-8", newline="") as f:
            f.write(text)

    total = sum(len(v) for v in seasonal.values())
    print("generated %d seasonal palette arrays for %d tilesets" % (total, len(seasonal)))


if __name__ == "__main__":
    main()
