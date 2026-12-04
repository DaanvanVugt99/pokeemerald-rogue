"""Generate Unique icon masks from the actual species artwork. Requires Pillow and a host C compiler."""
import argparse
import ctypes
import math
import re
import subprocess
import tempfile
from collections import Counter, defaultdict
from functools import lru_cache
from pathlib import Path

from PIL import Image, ImageOps

from generate_species_change_report import (
    evaluate_expression, find_matching_brace, preprocess_species_table, species_key_by_id,
)

ROOT = Path(__file__).resolve().parents[1]
OUTPUT = ROOT / "src/data/rogue_icon_tint_masks.h"
PALETTE = ctypes.c_uint16 * 16


def battle_classifier(directory):
    # Compile the same hue classifier and custom masks that the ROM uses.
    (directory / "global.h").write_text("""
#include <stdint.h>
typedef uint8_t u8, bool8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;
#define TRUE 1
#define FALSE 0
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
""")
    wrapper = directory / "classifier.c"
    wrapper.write_text("""
#include <stddef.h>
#include "global.h"
#include "constants/species.h"
#include "constants/rgb.h"
#include "data/rogue_battle_tint_layers.h"
#include "rogue_colour_utils.h"
void classify(u16 species, const u16 *palette, u16 *output)
{
    const u16 *custom = GetBattleTintLayers(species);
    if (custom == NULL)
        Rogue_GenerateLayerPaletteByHue(palette, palette, output);
    else
        for (int i = 0; i < 16; ++i)
            output[i] = custom[i];
}
""")
    library = directory / "classifier.so"
    subprocess.run(["cc", "-shared", "-fPIC", "-I", directory, "-Iinclude", "-Isrc",
                    wrapper, "src/rogue_colour_utils.c", "-o", library], cwd=ROOT, check=True)
    return ctypes.CDLL(str(library)).classify


@lru_cache(None)
def read_palette(path):
    if path.exists():
        colors = [tuple(map(int, line.split())) for line in path.read_text().splitlines()[3:19]]
    else:
        with Image.open(path.with_suffix(".png")) as im:
            values = im.getpalette()
        colors = list(zip(values[0::3], values[1::3], values[2::3]))[:16]
    return tuple((r >> 3) | ((g >> 3) << 5) | ((b >> 3) << 10) for r, g, b in colors)


@lru_cache(None)
def lab(color):
    channels = [((color >> shift) & 31) * 255 // 31 / 255 for shift in (0, 5, 10)]
    r, g, b = [v / 12.92 if v <= .04045 else ((v + .055) / 1.055) ** 2.4 for v in channels]
    def curve(v):
        return v ** (1 / 3) if v > .008856 else 7.787 * v + 16 / 116
    x = curve((.412456*r + .357576*g + .180438*b) / .95047)
    y = curve(.212673*r + .715152*g + .072175*b)
    z = curve((.019334*r + .119192*g + .950304*b) / 1.08883)
    return 116*y - 16, 500*(x-y), 200*(y-z)


def positions(frame):
    groups = defaultdict(list)
    left, top, right, bottom = frame.getbbox()
    for y in range(top, bottom):
        for x in range(left, right):
            slot = frame.getpixel((x, y))
            if slot:
                groups[slot].append(((x-left+.5)/(right-left), (y-top+.5)/(bottom-top)))
    return groups


@lru_cache(None)
def gaussian(offset):
    return math.exp(-offset**2 / (2 * .16**2))


@lru_cache(None)
def project(front_path, icon_path, battle_palette, icon_palette, layers):
    with Image.open(front_path) as front:
        battle = positions(ImageOps.mirror(front.crop((0, 0, 64, 64))))
    with Image.open(icon_path) as icon:
        frames = [positions(icon.crop((0, y, 32, y+32))) for y in range(0, icon.height, 32)]
    pixels = dict(frames[0])
    for frame in frames[1:]:
        for slot, coords in frame.items():
            pixels.setdefault(slot, coords)  # Include animation-only shades.

    # Factor the two-dimensional Gaussian by row so icons sharing an x coordinate
    # reuse the horizontal sums for each battle shade.
    rows = defaultdict(lambda: defaultdict(list))
    for slot, coords in battle.items():
        for x, y in coords:
            rows[slot][y].append(x)

    @lru_cache(None)
    def row_weights(slot, x):
        return [(y, sum(gaussian(x-u) for u in xs)) for y, xs in rows[slot].items()]

    mask = 0
    for slot, coords in pixels.items():
        distances = {j: math.dist(lab(icon_palette[slot]), lab(battle_palette[j])) for j in battle}
        closest = min(distances.values())
        weights = {j: math.exp(-(dist**2-closest**2)/(2*13**2))
                   for j, dist in distances.items() if dist <= closest+35}
        votes = Counter()
        for x, y in coords:
            scores = Counter()
            for j, weight in weights.items():
                scores[layers[j]] += weight * sum(w * gaussian(y-v) for v, w in row_weights(j, x))
            total = sum(scores.values())
            for layer, score in scores.items():
                votes[layer] += score / total
        layer = votes.most_common(1)[0][0]
        if layer:
            mask |= 1 << (slot + (16 if layer == 992 else 0))
    return mask


# Hand-mapped when the small icon shares too few colors for spatial projection.
# Values are the primary and secondary icon palette slots, respectively.
ICON_REGION_OVERRIDES = {
    "SPECIES_CACNEA": ((5, 6), (4, 9, 10)),
    "SPECIES_CACTURNE": ((5,), (4,)),
    "SPECIES_FRILLISH": ((8, 9, 12), (3,)),
    "SPECIES_FRILLISH_FEMALE": ((7, 8), (3,)),
    "SPECIES_JELLICENT": ((8, 9, 12), (3,)),
    "SPECIES_JELLICENT_FEMALE": ((7, 8), (2, 3)),
    "SPECIES_NYMBLE": ((1, 14), (2, 3)),
    "SPECIES_LOKIX": ((1, 2, 14), (6, 7, 13)),
    "SPECIES_SANDSHREW": ((8, 9), (1, 2, 3)),
    "SPECIES_SANDSLASH": ((8, 9), (6,)),
    "SPECIES_SANDSHREW_ALOLAN": ((8, 12), (2, 3)),
    "SPECIES_SANDSLASH_ALOLAN": ((12, 13), (8, 9)),
    "SPECIES_HAWLUCHA": ((6, 7), (13,)),
    "SPECIES_HAWLUCHA_MEGA": ((6, 7), (12, 13)),
    "SPECIES_TIRTOUGA": ((4, 5), (1, 14)),
    "SPECIES_CARRACOSTA": ((4, 5), (1, 14)),
    "SPECIES_PAWMI": ((6, 7), (4, 11)),
    "SPECIES_PAWMO": ((6, 7), (4, 11)),
    "SPECIES_PAWMOT": ((6, 7), (4, 11)),
    "SPECIES_HELIOPTILE": ((8, 9), (14,)),
    "SPECIES_HELIOLISK": ((8, 9), (14,)),
    "SPECIES_TYPE_NULL": ((4,), (8, 9, 13)),
    "SPECIES_KABUTO": ((6, 7, 8, 9, 14), (10,)),
    "SPECIES_KABUTOPS": ((6, 7), (1, 2, 3, 14)),
    "SPECIES_SMOLIV": ((4, 5), (9, 12)),
    "SPECIES_DOLLIV": ((4, 6), (9, 10)),
    "SPECIES_ARBOLIVA": ((5, 6, 12), (7, 8)),
    "SPECIES_PALKIA": ((1, 4, 5, 6, 7, 8, 12), (13,)),
    "SPECIES_PALKIA_ORIGIN": ((1, 12), (13,)),
    "SPECIES_GIRATINA_ALTERED": ((1, 2, 3, 14), (4, 5)),
    "SPECIES_GIRATINA_ORIGIN": ((1, 2, 3, 14), (4, 5)),
    "SPECIES_DIALGA": ((4, 14), (1, 2, 3, 5)),
    "SPECIES_DIALGA_ORIGIN": ((8, 9, 14), (1, 12, 13)),
    "SPECIES_SNIVY": ((4, 5, 6), (9, 10)),
    "SPECIES_SERVINE": ((4, 5, 6), (9, 10)),
    "SPECIES_CRABRAWLER": ((11,), (4, 5)),
    "SPECIES_CRABOMINABLE": ((2, 3), (4, 5)),
    "SPECIES_CRABOMINABLE_MEGA": ((2, 3), (4, 5, 11, 10, 12)),
    "SPECIES_PETILIL": ((4, 5, 6, 11), (7, 8, 9)),
    "SPECIES_LILLIGANT": ((4, 5, 6, 11), (7, 9, 10, 13)),
    "SPECIES_LILLIGANT_HISUIAN": ((4, 5, 6, 9, 10, 11), (7, 8)),
    "SPECIES_BURMY_PLANT_CLOAK": ((4, 5), (1, 14)),
    "SPECIES_BURMY_SANDY_CLOAK": ((9, 12), (1, 14)),
    "SPECIES_BURMY_TRASH_CLOAK": ((10, 11), (1, 14)),
    "SPECIES_WORMADAM_PLANT_CLOAK": ((4, 5), (1, 14, 7)),
    "SPECIES_WORMADAM_SANDY_CLOAK": ((9, 11, 12, 13), (1, 14, 7)),
    "SPECIES_WORMADAM_TRASH_CLOAK": ((10, 11), (1, 14, 7)),
    "SPECIES_MOTHIM": ((4, 5), (6, 7)),
    "SPECIES_BAGON": ((8, 9, 12), (1, 2, 3)),
    "SPECIES_SHELGON": ((1, 2, 3), (14, 4)),
    "SPECIES_SALAMENCE": ((8, 9, 12), (6, 10)),
    "SPECIES_SALAMENCE_MEGA": ((8, 9, 12), (6, 10, 11)),
    "SPECIES_CLAMPERL": ((8, 9, 12), (10, 11)),
    "SPECIES_HUNTAIL": ((12, 13), (6, 7)),
    "SPECIES_GOREBYSS": ((10, 11), (8, 9)),
    "SPECIES_MEDITITE": ((8, 9, 12), (1, 2, 3)),
    "SPECIES_MEDICHAM": ((6, 10), (2, 3)),
    "SPECIES_MEDICHAM_MEGA": ((6, 10, 11), (1, 2, 3)),
    "SPECIES_FRIGIBAX": ((1, 2, 14), (12, 13)),
    "SPECIES_ARCTIBAX": ((8, 9, 12), (2, 3, 13)),
    "SPECIES_BAXCALIBUR": ((8, 9, 12), (2, 3, 13)),
    "SPECIES_BAXCALIBUR_MEGA": ((8, 9), (2, 3, 12, 13)),
    "SPECIES_MIME_JR": ((10, 11), (8, 9)),
    "SPECIES_MR_MIME": ((6,), (8, 9)),
    "SPECIES_MR_MIME_GALARIAN": ((8, 9), (4, 5)),
    "SPECIES_MR_RIME": ((1, 14), (8, 9, 12)),
    "SPECIES_MORPEKO_FULL_BELLY": ((7,), (1, 6, 14, 4)),
    "SPECIES_MORPEKO_HANGRY": ((4, 11), (1, 14)),
    "SPECIES_PONYTA_GALARIAN": ((1, 2, 3), (4, 5, 11, 12)),
    "SPECIES_RAPIDASH_GALARIAN": ((1, 2, 3), (4, 5, 11, 12)),
    "SPECIES_TORCHIC": ((6, 7), (4, 5)),
    "SPECIES_COMBUSKEN": ((6, 7), (4, 5)),
    "SPECIES_BLAZIKEN": ((6, 7, 11), (2, 3)),
    "SPECIES_REGIGIGAS": ((1, 2, 3), (4, 5)),
    "SPECIES_REGIROCK": ((1, 6, 7), (10,)),
    "SPECIES_WEEDLE": ((6, 8), (12, 13)),
    "SPECIES_KAKUNA": ((6, 8, 9), (14,)),
    "SPECIES_BEEDRILL": ((8, 9), (3, 4, 5)),
    "SPECIES_BEEDRILL_MEGA": ((6, 7, 8, 9), (3, 4, 5)),
    "SPECIES_ZORUA": ((1, 14), (6, 10)),
    "SPECIES_ZOROARK": ((1, 2, 14), (6, 10)),
    "SPECIES_ZORUA_HISUIAN": ((1, 4, 5), (6, 10, 11)),
    "SPECIES_ZOROARK_HISUIAN": ((4, 7, 8, 9), (6, 10, 11)),
    "SPECIES_GRUBBIN": ((1, 2, 3), (6, 7)),
    "SPECIES_CHARJABUG": ((4, 5), (9, 10)),
    "SPECIES_VIKAVOLT": ((8, 9, 12), (4, 6, 7)),
    "SPECIES_REGICE": ((3, 8, 9, 12), (5,)),
    "SPECIES_REGISTEEL": ((1, 2, 3, 10), (14,)),
    "SPECIES_REGIELEKI": ((3, 4, 5), (8, 9)),
    "SPECIES_REGIDRAGO": ((1, 14), (6, 10)),
    "SPECIES_BLAZIKEN_MEGA": ((6, 7, 11), (2, 3)),
    "SPECIES_TOGEPI": ((4, 5, 7, 11), (6, 8, 12)),
    "SPECIES_TOGETIC": ((1, 2, 3, 14), (6, 8)),
    "SPECIES_TOGEKISS": ((1, 2, 3, 14), (4, 5, 10)),
    "SPECIES_SERPERIOR": ((4, 5, 6), (9, 10)),
    "SPECIES_SNOM": ((3, 9, 12, 14), ()),
    "SPECIES_FROSMOTH": ((2, 3, 8, 12, 14, 15), (4, 5)),
    "SPECIES_COMBEE": ((4, 5), (1, 2, 3, 14)),
    "SPECIES_VESPIQUEN": ((4, 5), (1, 14)),
    "SPECIES_MAGIKARP": ((6, 7, 10, 11), (4, 5)),
    "SPECIES_GYARADOS": ((8, 9, 12, 13), (4, 5)),
    "SPECIES_GYARADOS_MEGA": ((8, 9, 12), (4, 5)),
    "SPECIES_ROOKIDEE": ((8, 9), (5,)),
    "SPECIES_CORVISQUIRE": ((8, 9, 12), (1, 14)),
    "SPECIES_CORVIKNIGHT": ((8, 9, 12, 14), (1, 6)),
    "SPECIES_CORVIKNIGHT_GIGANTAMAX": ((8, 9, 12), (6,)),
    "SPECIES_GROOKEY": ((4, 5), (13,)),
    "SPECIES_THWACKEY": ((9, 10), (4, 5, 7, 13)),
    "SPECIES_RILLABOOM": ((4, 5), (2, 9)),
    "SPECIES_RILLABOOM_GIGANTAMAX": ((4, 5), (9, 11, 12)),
    "SPECIES_SOLOSIS": ((4, 5), (6,)),
    "SPECIES_DUOSION": ((4, 5), (6,)),
    "SPECIES_REUNICLUS": ((4, 5), (6, 7, 13)),
    "SPECIES_HIPPOPOTAS": ((9,), (11, 12)),
    "SPECIES_HIPPOPOTAS_FEMALE": ((11, 12), (9,)),
    "SPECIES_HIPPOWDON": ((9, 12), (1, 14)),
    "SPECIES_HIPPOWDON_FEMALE": ((1,), (14,)),
    "SPECIES_ELEKID": ((9, 10, 11, 12), (14,)),
    "SPECIES_ELECTABUZZ": ((9, 10), (1, 14)),
    "SPECIES_ELECTIVIRE": ((9, 10, 11), (1, 14)),
    "SPECIES_FIDOUGH": ((11, 12), (9, 10)),
    "SPECIES_DACHSBUN": ((6, 7, 11), (4, 5)),
    "SPECIES_KRICKETOT": ((10,), (6, 7, 8, 9)),
    "SPECIES_KRICKETUNE": ((10,), (1, 6, 7, 14)),
    "SPECIES_FLABEBE_RED_FLOWER": ((13,), (4, 6)),
    "SPECIES_FLABEBE_YELLOW_FLOWER": ((12, 10), (4, 6)),
    "SPECIES_FLABEBE_ORANGE_FLOWER": ((7,), (13,)),
    "SPECIES_FLABEBE_BLUE_FLOWER": ((8,), (13,)),
    "SPECIES_FLABEBE_WHITE_FLOWER": ((2, 3), (4, 6)),
    "SPECIES_FLOETTE_RED_FLOWER": ((13,), (4, 6)),
    "SPECIES_FLOETTE_YELLOW_FLOWER": ((12, 10), (4, 6)),
    "SPECIES_FLOETTE_ORANGE_FLOWER": ((7,), (13,)),
    "SPECIES_FLOETTE_BLUE_FLOWER": ((8,), (13,)),
    "SPECIES_FLOETTE_WHITE_FLOWER": ((2, 3), (4, 6)),
    "SPECIES_FLORGES_RED_FLOWER": ((6, 10, 11), (13,)),
    "SPECIES_FLORGES_YELLOW_FLOWER": ((10, 11, 12), (5,)),
    "SPECIES_FLORGES_ORANGE_FLOWER": ((7,), (13,)),
    "SPECIES_FLORGES_BLUE_FLOWER": ((8, 9, 12), (13,)),
    "SPECIES_FLORGES_WHITE_FLOWER": ((2, 3), (13,)),
    "SPECIES_FLOETTE_ETERNAL_FLOWER": ((1, 6, 7, 10, 14), (8, 9)),
    "SPECIES_FLOETTE_MEGA": ((1, 6, 7, 10, 14), (8, 9)),
    "SPECIES_TURTWIG": ((4, 5, 6), (9,)),
    "SPECIES_GROTLE": ((4, 5, 6), (9, 10)),
    "SPECIES_TORTERRA": ((4, 5, 6), (9,)),
    "SPECIES_SABLEYE": ((11, 12), (3, 5, 10)),
    "SPECIES_SABLEYE_MEGA": ((11,), (10, 13)),
    "SPECIES_ZYGARDE_10_AURA_BREAK": ((1, 14), (4, 5)),
    "SPECIES_ZYGARDE_10_POWER_CONSTRUCT": ((1, 14), (4, 5)),
    "SPECIES_ZYGARDE_50_AURA_BREAK": ((1, 14), (4, 5, 6)),
    "SPECIES_ZYGARDE_50_POWER_CONSTRUCT": ((1, 14), (4, 5, 6)),
    "SPECIES_ZYGARDE_COMPLETE": ((1, 14), (4, 6)),
    "SPECIES_ZYGARDE_MEGA": ((1, 14), (4, 5, 6)),
    "SPECIES_MINIOR_METEOR_RED": ((1, 6, 14), (2, 3)),
    "SPECIES_MINIOR_METEOR_ORANGE": ((1, 6, 14), (2, 3)),
    "SPECIES_MINIOR_METEOR_YELLOW": ((1, 6, 14), (2, 3)),
    "SPECIES_MINIOR_METEOR_GREEN": ((1, 6, 14), (2, 3)),
    "SPECIES_MINIOR_METEOR_BLUE": ((1, 6, 14), (2, 3)),
    "SPECIES_MINIOR_METEOR_INDIGO": ((1, 6, 14), (2, 3)),
    "SPECIES_MINIOR_METEOR_VIOLET": ((1, 6, 14), (2, 3)),
    "SPECIES_MINIOR_CORE_RED": ((6, 10), (2, 3)),
    "SPECIES_MINIOR_CORE_ORANGE": ((6, 7), (2, 3)),
    "SPECIES_MINIOR_CORE_YELLOW": ((4, 5), (2, 3)),
    "SPECIES_MINIOR_CORE_GREEN": ((4, 5, 6), (2, 3)),
    "SPECIES_MINIOR_CORE_BLUE": ((8, 9, 12), (2, 3)),
    "SPECIES_MINIOR_CORE_INDIGO": ((8, 9), (2, 3)),
    "SPECIES_MINIOR_CORE_VIOLET": ((11, 12), (2, 3)),
    "SPECIES_GLAMEOW": ((1, 2, 14), (3,)),
    "SPECIES_PURUGLY": ((1, 2, 8, 9, 14), (3,)),
    "SPECIES_INKAY": ((8, 9), (10, 11)),
    "SPECIES_MALAMAR": ((4, 5), (13,)),
    "SPECIES_MALAMAR_MEGA": ((8, 9, 12), (6, 10, 11)),
    "SPECIES_ZIGZAGOON": ((6,), (3, 7)),
    "SPECIES_LINOONE": ((6,), (2, 3, 7)),
    "SPECIES_ZIGZAGOON_GALARIAN": ((2, 3), (10, 11)),
    "SPECIES_LINOONE_GALARIAN": ((2, 3), (6, 10)),
    "SPECIES_OBSTAGOON": ((2, 3), (10,)),
    "SPECIES_WEEZING_GALARIAN": ((1, 2, 14), (4, 12)),  # Gray body and green smoke.
    "SPECIES_NAGANADEL": ((9,), (8, 10)),  # Dark purple and lavender/pink markings.
    "SPECIES_GREAVARD": ((8, 12, 14), (2, 3)),  # Shaggy coat and candle wax.
    "SPECIES_HOUNDSTONE": ((11, 12, 2), (1, 14)),  # Mane and coat, stone and bone shadows.
    "SPECIES_WATTREL": ((1, 8, 12, 14), (5,)),
    "SPECIES_KILOWATTREL": ((1, 14), (5, 7)),
    "SPECIES_ARON": ((2, 3), (1, 14)),
    "SPECIES_LAIRON": ((2, 3), (1, 14)),
    "SPECIES_AGGRON": ((2, 3), (1, 14)),
    "SPECIES_AGGRON_MEGA": ((2, 3), (1, 14)),
    "SPECIES_SQUAWKABILLY_GREEN_PLUMAGE": ((4, 6), (1,)),
    "SPECIES_SQUAWKABILLY_BLUE_PLUMAGE": ((8, 12), (1,)),
    "SPECIES_SQUAWKABILLY_YELLOW_PLUMAGE": ((9, 11), (1,)),
    "SPECIES_SQUAWKABILLY_WHITE_PLUMAGE": ((2, 13), (1,)),
    "SPECIES_WALKING_WAKE": ((4, 5), (11, 12)),  # Body and mane.
    "SPECIES_IRON_THORNS": ((4, 5), (6, 11)),  # Armor and luminous panels.
    "SPECIES_PALPITOAD": ((4,), (3, 5)),  # Blue body and raised bumps.
    "SPECIES_FLOATZEL": ((6, 7), (4, 5)),
    "SPECIES_METAGROSS": ((1, 12, 13), (2, 3)),
    "SPECIES_CRUSTLE": ((6, 7), (8, 9)),
    "SPECIES_AEGISLASH_SHIELD": ((8, 9), (6,)),
    "SPECIES_AEGISLASH_BLADE": ((8, 9), (6,)),
    "SPECIES_BUNNELBY": ((1, 2, 14), (6,)),
    "SPECIES_DIGGERSBY": ((1, 2, 14), (6,)),
    "SPECIES_FLITTLE": ((9, 10), (7, 8)),
    "SPECIES_ESPATHRA": ((6, 7, 11), (8,)),
    "SPECIES_ALAKAZAM_MEGA": ((8, 9), (6, 7)),
    "SPECIES_RATTATA_ALOLAN": ((1, 14), (6, 7)),
    "SPECIES_RATICATE_ALOLAN": ((1, 14), (3, 6, 7)),
    "SPECIES_KARTANA": ((2, 3, 14), (4, 5, 6, 7)),
    "SPECIES_BULBASAUR": ((11, 12), (4, 5)),
    "SPECIES_IVYSAUR": ((6, 11, 12), (7, 8)),
    "SPECIES_VENUSAUR": ((11, 12), (7, 8, 13)),
    "SPECIES_VENUSAUR_MEGA": ((11, 12), (7, 13)),
    "SPECIES_VENUSAUR_GIGANTAMAX": ((8, 9, 12), (6, 10, 11)),
    "SPECIES_PILOSWINE": ((6, 7), ()),
    "SPECIES_SWINUB": ((6, 7), ()),
    "SPECIES_SUICUNE": ((4, 5), (11, 12, 13)),
    "SPECIES_PONYTA": ((9, 11, 12), (8, 13)),
    "SPECIES_RAPIDASH": ((9, 11, 12), (8, 13)),
    "SPECIES_CHARMANDER": ((6, 7), (4, 5)),
    "SPECIES_CHARIZARD": ((6, 7), (4, 5, 8, 9, 11)),
    "SPECIES_CHARIZARD_MEGA_Y": ((6, 7), (4, 5, 8, 9, 11)),
    "SPECIES_CHARMELEON": ((6, 7), (4, 5)),
    "SPECIES_ORICORIO_POM_POM": ((9, 11), (5, 10)),
    "SPECIES_SNEASEL_HISUIAN": ((1, 2), (8, 9, 12)),
    "SPECIES_SNEASLER": ((4, 5), (1, 10, 13)),
    "SPECIES_SNEASEL": ((1, 12, 13), (6, 10, 11)),
    "SPECIES_WEAVILE": ((1, 8), (6, 10)),
    "SPECIES_PIDOVE": ((1, 2), (14,)),
    "SPECIES_TRANQUILL": ((1, 2), (14,)),
    "SPECIES_UNFEZANT_FEMALE": ((1, 2, 14), (9,)),
    "SPECIES_UNFEZANT": ((1, 2, 14), (4,)),
    "SPECIES_SHELLDER": ((1, 11, 12), (7, 10)),
    "SPECIES_CLOYSTER": ((1, 4, 11, 12), (2, 14)),
    "SPECIES_SINISTEA_PHONY": ((2, 3, 5, 12), (4, 11)),
    "SPECIES_EEVEE": ((6, 7), (3,)),
    "SPECIES_EEVEE_GIGANTAMAX": ((6, 7), (3,)),
    "SPECIES_VAPOREON": ((9, 12, 13), (2, 3, 4, 5)),
    "SPECIES_JOLTEON": ((8, 9), (1, 2, 3)),
    "SPECIES_FLAREON": ((8, 13), (9, 11)),
    "SPECIES_UMBREON": ((1, 14), (4, 5)),
    "SPECIES_LEAFEON": ((9, 11, 12), (4, 5, 6)),
    "SPECIES_SYLVEON": ((2, 3), (10, 11)),
    "SPECIES_REMORAID": ((12, 13), (2,)),
    "SPECIES_OCTILLERY": ((6, 10, 11), (4, 5)),
    "SPECIES_PICHU": ((9, 10, 11, 12), (7, 13, 14)),
    "SPECIES_PICHU_SPIKY_EARED": ((9, 10, 11, 12), (7, 13, 14)),
    "SPECIES_PIKACHU": ((8, 9), (6, 10, 14)),
    "SPECIES_PIKACHU_COSPLAY": ((8, 9), (6, 10, 14)),
    "SPECIES_PIKACHU_ROCK_STAR": ((9, 10), (13,)),
    "SPECIES_PIKACHU_BELLE": ((4, 5), (8, 9, 12)),
    "SPECIES_PIKACHU_POP_STAR": ((4, 5), (10, 11)),
    "SPECIES_PIKACHU_PH_D": ((9, 10), (2, 3)),
    "SPECIES_PIKACHU_LIBRE": ((4, 5), (6, 7)),
    "SPECIES_PIKACHU_ORIGINAL_CAP": ((4, 5), (6, 7)),
    "SPECIES_PIKACHU_HOENN_CAP": ((4, 5), (6, 7)),
    "SPECIES_PIKACHU_SINNOH_CAP": ((4, 5), (6, 7)),
    "SPECIES_PIKACHU_UNOVA_CAP": ((4, 5), (6, 7)),
    "SPECIES_PIKACHU_KALOS_CAP": ((4, 5), (6, 7)),
    "SPECIES_PIKACHU_ALOLA_CAP": ((4, 5), (6, 7)),
    "SPECIES_PIKACHU_PARTNER_CAP": ((4, 5), (6, 7)),
    "SPECIES_PIKACHU_WORLD_CAP": ((4, 5), (6, 7)),
    "SPECIES_PIKACHU_GIGANTAMAX": ((8, 9), (3, 6, 10)),
    "SPECIES_RAICHU": ((6, 7), (4, 5)),
    "SPECIES_RAICHU_ALOLAN": ((6, 8), (9,)),
    "SPECIES_RAICHU_MEGA_X": ((4, 5), (6, 7, 10)),
    "SPECIES_RAICHU_MEGA_Y": ((6, 7), (4, 5)),
    "SPECIES_GREAT_TUSK": ((8, 12), (6, 10)),
    "SPECIES_SCREAM_TAIL": ((10, 11), (6,)),
    "SPECIES_BRUTE_BONNET": ((13,), (4, 6)),
    "SPECIES_IRON_TREADS": ((1, 2, 3), (13,)),
    "SPECIES_IRON_BUNDLE": ((6, 10), (12, 13)),
    "SPECIES_SMOOCHUM": ((7, 8, 13), (9, 10, 11)),
    "SPECIES_JYNX": ((1, 10), (8, 9)),
    "SPECIES_CHIKORITA": ((6, 9, 12), (4, 5)),
    "SPECIES_BAYLEEF": ((9, 11, 12), (4, 5)),
    "SPECIES_MEGANIUM": ((4, 5, 6), (7, 8, 13)),
    "SPECIES_MEGANIUM_MEGA": ((4, 5, 6), (1, 7, 8, 13)),
    "SPECIES_SHINX": ((1, 8, 9, 12, 14), (4, 5)),
    "SPECIES_LUXIO": ((1, 8, 9, 12, 14), (4, 5)),
    "SPECIES_LUXRAY": ((1, 8, 9, 12, 14), (4, 5)),
    "SPECIES_MAREEP": ((8, 9), (4, 5)),
    "SPECIES_FLAAFFY": ((6, 10, 11), (1, 2, 3)),
    "SPECIES_AMPHAROS": ((4, 5), (6, 7)),
    "SPECIES_AMPHAROS_MEGA": ((4, 5), (1, 2, 3)),
    "SPECIES_POLTEAGEIST_PHONY": ((2, 3, 4, 5), (10, 11, 12)),
    "SPECIES_SINISTEA_ANTIQUE": ((2, 3, 5, 12), (4, 11)),
    "SPECIES_POLTEAGEIST_ANTIQUE": ((2, 3, 4, 5), (10, 11, 12)),
    "SPECIES_POLTCHAGEIST_COUNTERFEIT": ((3,), (4, 5)),
    "SPECIES_POLTCHAGEIST_ARTISAN": ((3,), (4, 5)),
    "SPECIES_SINISTCHA_UNREMARKABLE": ((3,), (4, 5, 6)),
    "SPECIES_SINISTCHA_MASTERPIECE": ((3,), (4, 5, 6)),
    "SPECIES_TYROGUE": ((11, 12), (6, 8)),
    "SPECIES_HITMONLEE": ((6, 7), (8, 9)),
    "SPECIES_HITMONCHAN": ((11,), (10, 13)),
    "SPECIES_HITMONTOP": ((6, 7), (5, 11)),
    "SPECIES_SNOVER": ((4, 5), (9,)),
    "SPECIES_ABOMASNOW": ((4, 5), (8,)),
    "SPECIES_ABOMASNOW_MEGA": ((4, 5), (8, 11, 12)),
    "SPECIES_TRAPINCH": ((7, 10, 11), ()),
    "SPECIES_VIBRAVA": ((9, 11, 12), (4, 5, 6)),
    "SPECIES_FLYGON": ((4, 5, 6), (7, 8, 13)),
    "SPECIES_MISMAGIUS": ((1, 11), (12,)),
    "SPECIES_CASTFORM_NORMAL": ((1, 2), (3,)),        # Cloud body / white face.
    "SPECIES_GEODUDE_ALOLAN": ((1, 2), (14,)),      # Stone / iron filings (shared dark gray).
    "SPECIES_RESHIRAM": ((3, 8, 12), (2,)),         # White plumage / tail and ring accents.
    "SPECIES_DITTO": ((3, 11, 12), ()),             # Continuous gelatinous body.
    "SPECIES_BLITZLE": ((1, 14), (8, 9)),              # Dark coat / original electric accents.
    "SPECIES_ZEBSTRIKA": ((1, 14), (8, 9)),
    "SPECIES_CUBONE": ((6, 7), (1, 2, 3)),             # Brown hide / bone.
    "SPECIES_MAROWAK": ((6, 7), (1, 2, 3)),            # Brown hide / bone.
    "SPECIES_MAROWAK_ALOLAN": ((1,), (2, 3)),          # Dark hide / bone. Keep flames green.
    "SPECIES_ESPEON": ((11, 12), (1, 4, 10)),          # Coat / ear interiors and gem.
    "SPECIES_CASTFORM_SANDY": ((14,), (1, 2)),         # Sand funnel / face.
    "SPECIES_CLEFABLE": ((10, 11), (6, 14)),           # Body / wings and ear tips.
    "SPECIES_LYCANROC_DUSK": ((6, 7), (1, 2, 3)),      # Orange fur / pale mane and tail.
    "SPECIES_TAUROS_PALDEAN_COMBAT_BREED": ((1, 14), (2,)), # Body / horn highlights.
    "SPECIES_BEARTIC": ((1, 2, 3), (8, 9, 12)),       # Fur / icicle beard.
    "SPECIES_GLACEON": ((12,), (8, 9)),                # Coat / dark markings.
    "SPECIES_QUAGSIRE": ((3, 12, 13), (1, 9)),         # Skin / dorsal ridge.
    "SPECIES_CASTFORM_RAINY": ((8, 9, 12, 13), (1, 2)), # Raindrop / cloud.
}


def generate(classify):
    graphics = (ROOT / "src/data/graphics/pokemon.h").read_text()
    paths = dict(re.findall(r'(gMon\w+)\[\]\s*=\s*INCBIN_U(?:8|32)\(\s*"([^"]+)"', graphics))
    names = species_key_by_id(ROOT)
    table = preprocess_species_table(ROOT).split("gSpeciesInfo[] =", 1)[1]
    table = table[:find_matching_brace(table, table.index("{"))]
    entries = re.split(r'\[\s*([\d\s+()\-]+)\s*\]\s*=\s*\{', table)
    normal, female = {}, {}
    whole_body = defaultdict(list)
    for expression, entry in zip(entries[1::2], entries[2::2]):
        species = evaluate_expression(expression)
        fields = dict(re.findall(r'\.(\w+)\s*=\s*(\w+)', entry))
        if fields.get("iconSprite") in (None, "gMonIcon_Egg", "gMonIcon_QuestionMark"):
            continue
        name = names.get(species, str(species))
        visible_layers = defaultdict(set)
        for suffix in ("", "Female"):
            if suffix and not any(k+suffix in fields for k in ("frontPic", "backPic", "palette", "iconSprite")):
                continue
            def path(field, ending, source):
                symbol = fields.get(field+suffix, fields[field])
                return ROOT / (paths[symbol].removesuffix(ending).removesuffix(".4bpp") + source)
            front = path("frontPic", ".4bpp.lz", ".png")
            icon = path("iconSprite", ".iconlz", ".png")
            palette = read_palette(path("palette", ".gbapal.lz", ".pal"))
            index = fields["iconPalIndex"+suffix] if "iconSprite"+suffix in fields else fields["iconPalIndex"]
            icon_palette = read_palette(ROOT / f"graphics/pokemon/icon_palettes/pal{index}.pal")
            layers = PALETTE()
            classify(species, PALETTE(*palette), layers)
            # A spare palette entry alone does not make a visible second region.
            for sprite in (front, path("backPic", ".4bpp.lz", ".png")):
                with Image.open(sprite) as art:
                    for _, slot in art.getcolors():
                        if slot and layers[slot]:
                            visible_layers[layers[slot]].add(slot)
            override = ICON_REGION_OVERRIDES.get(name + "_FEMALE") if suffix else None
            override = override or ICON_REGION_OVERRIDES.get(name)
            if fields["iconSprite"] == "gMonIcon_Silvally":
                override = ((2, 3), (8, 9, 13))
            elif fields["iconSprite"] == "gMonIcon_Arceus":
                override = ((1, 2, 3), (4, 5, 9, 10, 13))
            if override:
                primary, secondary = override
                mask = sum(1 << slot for slot in primary) | sum(1 << (16 + slot) for slot in secondary)
            else:
                mask = project(front, icon, palette, icon_palette, tuple(layers))
            if not suffix:
                normal[name] = mask
            elif mask != normal[name]:
                female[name] = mask
        if len(visible_layers) == 1:
            slots = next(iter(visible_layers.values()))
            whole_body[sum(1 << slot for slot in slots)].append(name)
    lines = ["// Generated by scripts/generate_party_icon_tints.py",
             "static const u32 sPartyIconTintMasks[NUM_SPECIES] = {"]
    lines += [f"    [{n}] = 0x{v:08x}," for n, v in normal.items()]
    lines += ["};", "", "static u32 GetPartyIconTintMask(u16 species, u8 gender)", "{",
              "    if (gender == MON_FEMALE)", "    {", "        switch (species)", "        {"]
    lines += [f"        case {n}: return 0x{v:08x};" for n, v in female.items()]
    lines += ["        }", "    }", "    return sPartyIconTintMasks[species];", "}"]
    lines += ["", "// Normal battle art defines the tintable coat on both regular and shiny sprites.",
              "static u16 GetWholeBodyTintMask(u16 species)", "{", "    switch (species)", "    {"]
    for mask, species_names in sorted(whole_body.items()):
        lines += [f"    case {name}:" for name in species_names]
        lines.append(f"        return 0x{mask:04x};")
    lines += ["    default: return 0;", "    }", "}"]
    print(f"{sum(map(len, whole_body.values()))} whole-body species/forms")
    print(f"{len(normal)} species/forms, {len(female)} distinct female masks")
    return "\n".join(lines)+"\n"


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        result = generate(battle_classifier(Path(temp)))
    if args.check:
        if result != OUTPUT.read_text():
            raise SystemExit("Generated party icon masks are stale")
    else:
        OUTPUT.write_text(result)
