#include "global.h"
#include "constants/abilities.h"
#include "constants/map_groups.h"
#include "constants/moves.h"
#include "constants/rogue.h"
#include "constants/rgb.h"
#include "constants/species.h"
#include "constants/pokemon.h"
#include "event_data.h"
#include "overworld.h"
#include "party_menu.h"
#include "pokemon_icon.h"
#include "pokemon.h"
#include "random.h"
#include "rogue.h"
#include "rogue_colour_utils.h"
#include "rogue_controller.h"
#include "rogue_followmon.h"
#include "rogue_gifts.h"
#include "rogue_pokedex.h"
#include "rogue_safari.h"
#include "rogue_save.h"
#include "script.h"
#include "test/test.h"

#define TEST_FORMAT_MON_TYPE                    1
#define TEST_FORMAT_ORIGINAL_UNIQUE_ABILITY    2
#define TEST_FORMAT_MON_TYPE_UNIQUE_ABILITY    3

TEST("Unique Pokemon palette classification safely handles neutral palettes")
{
    u8 i;
    u16 palette[16] = {0};
    u16 layers[16];

    Rogue_GenerateLayerPaletteByHue(palette, palette, layers);

    for (i = 0; i < ARRAY_COUNT(layers); ++i)
        EXPECT_EQ(layers[i], RGB_BLACK);
}

TEST("Unique Pokemon palette classification treats a single hue as the primary layer")
{
    u16 palette[16] = {0};
    u16 layers[16];

    palette[1] = HSVToRGB((struct HSV){ .h = 20, .s = 255, .v = 255 });
    palette[2] = palette[1];

    Rogue_GenerateLayerPaletteByHue(palette, palette, layers);

    EXPECT_EQ(layers[0], RGB_BLACK);
    EXPECT_EQ(layers[1], RGB_RED);
    EXPECT_EQ(layers[2], RGB_RED);
}

TEST("Unique Pokemon palette classification measures hue across the color wheel boundary")
{
    u16 palette[16] = {0};
    u16 layers[16];

    palette[1] = HSVToRGB((struct HSV){ .h = 250, .s = 255, .v = 255 });
    palette[2] = HSVToRGB((struct HSV){ .h = 5, .s = 255, .v = 255 });
    palette[3] = HSVToRGB((struct HSV){ .h = 128, .s = 255, .v = 255 });

    Rogue_GenerateLayerPaletteByHue(palette, palette, layers);

    EXPECT_EQ(layers[1], RGB_RED);
    EXPECT_EQ(layers[2], RGB_RED);
    EXPECT_EQ(layers[3], RGB_GREEN);
}

static RogueGiftId TestGift(u32 traits, u16 firstMove, u16 secondMove)
{
    return (u32)(OTID_FLAG_CUSTOM_MON | OTID_FLAG_DYNAMIC_CUSTOM_MON | traits)
        | ((u64)firstMove << 32) | ((u64)secondMove << 48);
}

static RogueGiftId DynamicOriginalCustomMonId(u16 move1, u16 move2, u32 ability)
{
    u32 rarity = !ability ? UNIQUE_RARITY_COMMON : move2 ? UNIQUE_RARITY_EPIC : UNIQUE_RARITY_RARE;
    return TestGift((ability << 15) | (rarity << 24), move1, move2);
}

static RogueGiftId DynamicTypeCustomMonId(u32 type, u32 typeSlot, u32 typeMoveChoice, u16 move1, u16 move2, u32 ability)
{
    u32 rarity = ability ? UNIQUE_RARITY_EPIC : move1 ? UNIQUE_RARITY_RARE : UNIQUE_RARITY_COMMON;
    return TestGift(type | (typeSlot << 5) | (typeMoveChoice << 6) | (ability << 17)
        | (rarity << 26) | (TEST_FORMAT_MON_TYPE << 28), move1, move2);
}

TEST("Kakuna separates its shell and eyes in battle and on party icons")
{
    u16 battle[2][16], icon[2][16];
    for (u8 layer = 0; layer < 2; ++layer)
    {
        u32 id = DynamicTypeCustomMonId(TYPE_WATER, layer, 0, MOVE_NONE, MOVE_NONE, ABILITY_NONE);
        const u32 *source = GetMonSpritePalFromSpecies(SPECIES_KAKUNA, MON_MALE, FALSE, id);
        EXPECT(Rogue_ModifyPaletteDecompress(source, battle[layer]));
        EXPECT(GetColoredMonIconPalette(SPECIES_KAKUNA, 0, MON_MALE, FALSE, id, icon[layer]) == icon[layer]);
    }
    EXPECT_EQ(battle[1][3], RGB(30, 25, 6));
    EXPECT(battle[0][10] != battle[1][10]);
    EXPECT_EQ(icon[1][9], gMonIconPaletteTable[2].data[9]);
    EXPECT(icon[0][14] != icon[1][14]);
    EXPECT(battle[0][3] != battle[1][3]);
    EXPECT(icon[0][9] != icon[1][9]);
    EXPECT_EQ(icon[0][3], icon[1][3]); // Eye highlight.
}

TEST("Ninetales uses two distinct whole-coat shades for a Unique type")
{
    u16 battle[2][16], icon[2][16];
    for (u8 type = 0; type < NUMBER_OF_MON_TYPES; ++type)
    {
        if (!IS_STANDARD_TYPE(type))
            continue;
        for (u8 slot = 0; slot < 2; ++slot)
        {
            u32 id = DynamicTypeCustomMonId(type, slot, 0, MOVE_NONE, MOVE_NONE, ABILITY_NONE);
            const u32 *source = GetMonSpritePalFromSpecies(SPECIES_NINETALES, MON_MALE, FALSE, id);
            EXPECT(Rogue_ModifyPaletteDecompress(source, battle[slot]));
            EXPECT(GetColoredMonIconPalette(SPECIES_NINETALES, 0, MON_MALE, FALSE, id, icon[slot]) == icon[slot]);
        }
        EXPECT(battle[0][12] != battle[1][12]);
        EXPECT(icon[0][11] != icon[1][11]);
        EXPECT_EQ(battle[0][2], battle[1][2]);
        EXPECT_EQ(icon[0][15], icon[1][15]);
    }
}

TEST("Single-region Unique rolls both tint Onix on regular and shiny sprites")
{
    for (u8 shiny = 0; shiny <= 1; ++shiny)
    {
        u16 battle[2][16], icon[2][16];
        for (u8 slot = 0; slot < 2; ++slot)
        {
            u32 id = DynamicTypeCustomMonId(TYPE_WATER, slot, 0, MOVE_NONE, MOVE_NONE, ABILITY_NONE);
            const u32 *source = GetMonSpritePalFromSpecies(SPECIES_ONIX, MON_MALE, shiny, id);
            EXPECT(Rogue_ModifyPaletteDecompress(source, battle[slot]));
            EXPECT(GetColoredMonIconPalette(SPECIES_ONIX, 0, MON_MALE, shiny, id, icon[slot]) == icon[slot]);
        }
        EXPECT(battle[0][12] != battle[1][12]);
        EXPECT(icon[0][2] != icon[1][2]);
        EXPECT_EQ(battle[0][0], battle[1][0]);
    }
}

TEST("Debug typed party rerolls all six slots with distinct species and a new typing")
{
    for (u8 roll = 0; roll < 2; ++roll)
    {
        RogueGift_DebugRerollTypedParty(50);
        EXPECT_EQ(gPlayerPartyCount, PARTY_SIZE);
        for (u8 i = 0; i < PARTY_SIZE; ++i)
        {
            u16 species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES);
            RogueGiftId id = RogueGift_GetCustomMonId(&gPlayerParty[i]);
            u8 type = RogueGift_GetCustomMonType(id, 0);
            if (type == TYPE_NONE)
                type = RogueGift_GetCustomMonType(id, 1);
            EXPECT(species != SPECIES_NONE);
            EXPECT(type != TYPE_NONE);
            EXPECT(type != GetTypeBySpecies(species, 0, 0));
            EXPECT(type != GetTypeBySpecies(species, 1, 0));
            EXPECT_EQ(GetMonData(&gPlayerParty[i], MON_DATA_LEVEL), 50);
            for (u8 j = 0; j < i; ++j)
                EXPECT(species != GetMonData(&gPlayerParty[j], MON_DATA_SPECIES));
        }
    }
}

TEST("Prismatic occupies one of eight unrestricted rarity rolls")
{
    static const u8 expected[] = {
        UNIQUE_RARITY_LEGENDARY, UNIQUE_RARITY_PRISMATIC, UNIQUE_RARITY_EPIC, UNIQUE_RARITY_EPIC,
        UNIQUE_RARITY_RARE, UNIQUE_RARITY_RARE, UNIQUE_RARITY_COMMON, UNIQUE_RARITY_COMMON,
    };
    u8 seen = 0;
    for (u16 seed = 0; seed < 100; ++seed)
    {
        SeedRng(seed);
        u8 slot = Random() % 8;
        SeedRng(seed);
        EXPECT_EQ(RogueGift_RollDynamicUniqueRarity(TRUE), expected[slot]);
        seen |= 1 << slot;
    }
    EXPECT_EQ(seen, 255);
}

TEST("Prismatic uses both type colors independently on sprites and party icons")
{
    u32 id = RogueGift_CreateDynamicMonIdRaw(UNIQUE_RARITY_PRISMATIC, SPECIES_ALAKAZAM);
    u16 battle[5][16], icon[5][16];
    for (u8 i = 0; i < 5; ++i)
    {
        u32 traits = (id & ~1023u) | (i == 1 ? TYPE_FIRE : TYPE_WATER) | ((i == 2 ? TYPE_FIRE : TYPE_GRASS) << 5);
        if (i == 3) traits ^= 1u << 14; // Alternate primary shade.
        if (i == 4) traits ^= 1u << 25; // Alternate secondary shade.
        EXPECT(Rogue_ModifyPaletteDecompress(GetMonSpritePalFromSpecies(SPECIES_ALAKAZAM, MON_MALE, FALSE, traits), battle[i]));
        EXPECT(GetColoredMonIconPalette(SPECIES_ALAKAZAM, 0, MON_MALE, FALSE, traits, icon[i]) == icon[i]);
    }
    EXPECT(battle[0][12] != battle[1][12]);
    EXPECT_EQ(battle[0][7], battle[1][7]);
    EXPECT(battle[0][7] != battle[2][7]);
    EXPECT_EQ(battle[0][12], battle[2][12]);
    EXPECT(icon[0][9] != icon[1][9]);
    EXPECT(icon[0][6] != icon[2][6]);
    for (u8 i = 3; i < 5; ++i)
    {
        EXPECT_EQ(battle[0][12] != battle[i][12], i == 3);
        EXPECT_EQ(battle[0][7] != battle[i][7], i == 4);
        EXPECT_EQ(icon[0][9] != icon[i][9], i == 3);
        EXPECT_EQ(icon[0][6] != icon[i][6], i == 4);
    }
}

TEST("Prismatic party rolls two new types and four moves and both abilities for every member")
{
    RogueGift_DebugRerollPrismaticParty(50);
    EXPECT_EQ(gPlayerPartyCount, PARTY_SIZE);
    for (u8 i = 0; i < PARTY_SIZE; ++i)
    {
        u16 species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES);
        RogueGiftId id = RogueGift_GetCustomMonId(&gPlayerParty[i]);
        EXPECT_EQ(RogueGift_GetCustomMonRarity(id), UNIQUE_RARITY_PRISMATIC);
        EXPECT_EQ(RogueGift_GetCustomMonMoveCount(id), 4);
        EXPECT(RogueGift_GetCustomMonAbility(id, 0) != ABILITY_NONE);
        EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(RogueGift_GetCustomMonUniqueAbility(id)));
        u16 exotic = RogueGift_GetCustomMonMove(id, 2);
        u16 other = RogueGift_GetCustomMonMove(id, 3);
        EXPECT(exotic != other);
        EXPECT(exotic != MOVE_NONE && other != MOVE_NONE);
        EXPECT(gBattleMoves[exotic].split != SPLIT_STATUS || gBattleMoves[other].split != SPLIT_STATUS);
        EXPECT(RogueGift_GetCustomMonType(id, 0) != RogueGift_GetCustomMonType(id, 1));
        for (u8 slot = 0; slot < 2; ++slot)
        {
            u8 type = RogueGift_GetCustomMonType(id, slot);
            u16 move = RogueGift_GetCustomMonMove(id, slot);
            u16 signature = slot ? other : exotic;
            EXPECT(move != exotic && move != other);
            EXPECT_EQ(GetMonData(&gPlayerParty[i], MON_DATA_MOVE3 + slot), signature);
            u8 assigned = RogueGift_GetPrismaticMoveType(&gPlayerParty[i], id, signature);
            EXPECT_EQ(assigned, type);
            SetMonMoveSlot(&gPlayerParty[i], MOVE_TACKLE, 2 + slot);
            EXPECT_EQ(RogueGift_GetPrismaticMoveType(&gPlayerParty[i], id, signature), assigned);
            SetMonMoveSlot(&gPlayerParty[i], signature, 2 + slot);
            EXPECT_EQ(RogueGift_GetPrismaticMoveType(&gPlayerParty[i], id, signature), assigned);
            EXPECT_EQ(gBattleMoves[move].type, type);
            EXPECT(type != TYPE_NONE);
            EXPECT(type != GetTypeBySpecies(species, 0, 0));
            EXPECT(type != GetTypeBySpecies(species, 1, 0));
            EXPECT_EQ(type, GetTypeBySpecies(species, slot, (u32)id));
        }
    }
}

TEST("Prismatic animation tint is limited to the two retyped exotics")
{
    RogueGiftId id = RogueGift_DebugCreatePrismaticWithAbility(SPECIES_DITTO, ABILITY_PASTURIZED);
    struct Pokemon mon;
    RogueGift_CreateMon(id, &mon, SPECIES_DITTO, 50, USE_RANDOM_IVS);
    for (u8 i = 0; i < 4; ++i)
    {
        u16 move = RogueGift_GetCustomMonMove(id, i);
        u8 type = RogueGift_GetCustomMonType(id, i & 1);
        u16 color = RogueGift_GetMoveAnimationTint(&mon, id, move, type);
        EXPECT_EQ(color != RGB_ALPHA, i >= 2);
        EXPECT_EQ(RogueGift_GetMoveAnimationTint(&mon, 0, move, type), RGB_ALPHA);
        if (i >= 2)
        {
            u32 mask = i == 2 ? 1u << 14 : 1u << 25;
            EXPECT(RogueGift_GetMoveAnimationTint(&mon, id ^ mask, move, TYPE_GHOST) !=
                   RogueGift_GetMoveAnimationTint(&mon, id, move, TYPE_GHOST));
        }
    }
}

TEST("Prismatic Pasturized supplies Milk Drink and keeps its rolled typing")
{
    RogueGiftId id = RogueGift_DebugCreatePrismaticWithAbility(SPECIES_DITTO, ABILITY_PASTURIZED);
    struct Pokemon mon;
    RogueGift_CreateMon(id, &mon, SPECIES_DITTO, 50, USE_RANDOM_IVS);
    u8 slot = RogueGift_GetCustomMonMove(id, 2) == MOVE_MILK_DRINK ? 0 : 1;
    EXPECT_EQ(GetMonData(&mon, MON_DATA_MOVE3 + slot), MOVE_MILK_DRINK);
    EXPECT_EQ(RogueGift_GetPrismaticMoveType(&mon, id, MOVE_MILK_DRINK), RogueGift_GetCustomMonType(id, slot));
}

TEST("Prismatic ability-first rolls supply a trigger within the two new types")
{
    static const u16 abilities[] = {ABILITY_TOXIC_TANDEM, ABILITY_ELEMENTALIST, ABILITY_DRIFT_SONG, ABILITY_CREATION};
    EXPECT_EQ(RogueGift_DebugCreatePrismaticWithAbility(SPECIES_KOFFING, ABILITY_TOXIC_TANDEM), 0);
    for (u8 a = 0; a < ARRAY_COUNT(abilities); ++a)
    {
        bool8 sawFlexible = FALSE;
        for (u16 seed = 0; seed < 12; ++seed)
        {
            SeedRng(seed);
            RogueGiftId id = RogueGift_DebugCreatePrismaticWithAbility(SPECIES_DITTO, abilities[a]);
            struct Pokemon mon;
            RogueGift_CreateMon(id, &mon, SPECIES_DITTO, 50, USE_RANDOM_IVS);
            u8 first = RogueGift_GetCustomMonType(id, 0), second = RogueGift_GetCustomMonType(id, 1);
            EXPECT(first != second && first != TYPE_NORMAL && second != TYPE_NORMAL);
            bool8 triggered = FALSE;
            for (u8 i = 0; i < 4; ++i)
            {
                u16 move = GetMonData(&mon, MON_DATA_MOVE1 + i);
                EXPECT_EQ(move, RogueGift_GetCustomMonMove(RogueGift_GetCustomMonId(&mon), i));
                u8 type = i < 2 ? gBattleMoves[move].type : RogueGift_GetPrismaticMoveType(&mon, id, move);
                EXPECT_EQ(type, (i & 1) ? second : first);
                bool8 damage = gBattleMoves[move].split != SPLIT_STATUS;
                switch (abilities[a])
                {
                case ABILITY_TOXIC_TANDEM: triggered |= damage && type == TYPE_POISON; break;
                case ABILITY_ELEMENTALIST: triggered |= damage && (type == TYPE_FIRE || type == TYPE_ICE || type == TYPE_ELECTRIC); break;
                case ABILITY_DRIFT_SONG: triggered |= type == TYPE_WATER || gBattleMoves[move].soundMove; break;
                case ABILITY_CREATION: triggered |= !damage && type == first; break;
                }
            }
            EXPECT(triggered);
            if (first != TYPE_WATER && second != TYPE_WATER)
                sawFlexible = TRUE;
        }
        if (abilities[a] == ABILITY_DRIFT_SONG)
            EXPECT(sawFlexible);
    }
}

TEST("Unique tint rolls either shade on either mask for battle sprites and icons")
{
    for (u8 slot = 0; slot < 2; ++slot)
    {
        u32 id = DynamicTypeCustomMonId(TYPE_WATER, slot, 0, MOVE_NONE, MOVE_NONE, ABILITY_NONE);
        u16 battle[2][16], icon[2][16];
        for (u8 shade = 0; shade < 2; ++shade)
        {
            u32 traits = id | (shade << 8);
            EXPECT(Rogue_ModifyPaletteDecompress(GetMonSpritePalFromSpecies(SPECIES_ALAKAZAM, MON_MALE, FALSE, traits), battle[shade]));
            EXPECT(GetColoredMonIconPalette(SPECIES_ALAKAZAM, 0, MON_MALE, FALSE, traits, icon[shade]) == icon[shade]);
        }
        EXPECT_EQ(battle[0][7] != battle[1][7], slot == 1);
        EXPECT_EQ(battle[0][12] != battle[1][12], slot == 0);
        EXPECT_EQ(icon[0][6] != icon[1][6], slot == 1);
        EXPECT_EQ(icon[0][9] != icon[1][9], slot == 0);
    }
}

TEST("Unique tint on the Coalossal line can reuse ember colors in either roll")
{
    static const struct { u16 species; u8 ember, stone, iconEmber; } cases[] = {
        { SPECIES_ROLYCOLY, 12, 3, 7 },
        { SPECIES_CARKOL, 7, 9, 6 },
        { SPECIES_COALOSSAL, 11, 7, 6 },
        { SPECIES_COALOSSAL_GIGANTAMAX, 15, 9, 6 },
    };
    for (u8 i = 0; i < ARRAY_COUNT(cases); ++i)
    {
        for (u8 slot = 0; slot < 2; ++slot)
        {
            u16 battle[2][16], icon[2][16];
            u16 species = cases[i].species;
            u32 id = DynamicTypeCustomMonId(TYPE_WATER, slot, 0, MOVE_NONE, MOVE_NONE, ABILITY_NONE);
            for (u8 shade = 0; shade < 2; ++shade)
            {
                u32 traits = id | (shade << 8);
                EXPECT(Rogue_ModifyPaletteDecompress(GetMonSpritePalFromSpecies(species, MON_MALE, FALSE, traits), battle[shade]));
                EXPECT(GetColoredMonIconPalette(species, 0, MON_MALE, FALSE, traits, icon[shade]) == icon[shade]);
            }
            EXPECT(battle[0][cases[i].ember] != battle[1][cases[i].ember]);
            EXPECT(icon[0][cases[i].iconEmber] != icon[1][cases[i].iconEmber]);
            EXPECT_EQ(battle[0][cases[i].stone] != battle[1][cases[i].stone], slot == 0);
        }
    }
}

TEST("Unique tint keeps all four Squawkabilly plumages distinct on a Psychic primary roll")
{
    static const u16 forms[] = {
        SPECIES_SQUAWKABILLY_GREEN_PLUMAGE, SPECIES_SQUAWKABILLY_BLUE_PLUMAGE,
        SPECIES_SQUAWKABILLY_YELLOW_PLUMAGE, SPECIES_SQUAWKABILLY_WHITE_PLUMAGE,
    };
    static const u8 iconPlumage[] = {6, 12, 11, 2};
    u16 feathers[ARRAY_COUNT(forms)], iconFeathers[ARRAY_COUNT(forms)];
    u32 id = DynamicTypeCustomMonId(TYPE_PSYCHIC, 0, 0, MOVE_NONE, MOVE_NONE, ABILITY_NONE);
    for (u8 i = 0; i < ARRAY_COUNT(forms); ++i)
    {
        u16 palette[16];
        EXPECT(Rogue_ModifyPaletteDecompress(GetMonSpritePalFromSpecies(forms[i], MON_MALE, FALSE, id), palette));
        feathers[i] = palette[4];
        EXPECT(GetColoredMonIconPalette(forms[i], 0, MON_MALE, FALSE, id, palette) == palette);
        iconFeathers[i] = palette[iconPlumage[i]];
        for (u8 j = 0; j < i; ++j)
        {
            EXPECT(feathers[i] != feathers[j]);
            EXPECT(iconFeathers[i] != iconFeathers[j]);
        }
    }
}

TEST("Unique tint keeps seven Minior cores distinct in battle and on party icons")
{
    static const u8 iconBody[] = {10, 7, 5, 6, 12, 8, 12};
    u16 bodies[ARRAY_COUNT(iconBody)], icons[ARRAY_COUNT(iconBody)];
    u32 id = DynamicTypeCustomMonId(TYPE_WATER, 0, 0, MOVE_NONE, MOVE_NONE, ABILITY_NONE);
    for (u8 i = 0; i < ARRAY_COUNT(iconBody); ++i)
    {
        u16 species = SPECIES_MINIOR_CORE_RED + i;
        u16 palette[16];
        EXPECT(Rogue_ModifyPaletteDecompress(GetMonSpritePalFromSpecies(species, MON_MALE, FALSE, id), palette));
        bodies[i] = palette[4];
        EXPECT_EQ(palette[2], RGB_WHITE);
        EXPECT(GetColoredMonIconPalette(species, 0, MON_MALE, FALSE, id, palette) == palette);
        icons[i] = palette[iconBody[i]];
        for (u8 j = 0; j < i; ++j)
        {
            EXPECT(bodies[i] != bodies[j]);
            EXPECT(icons[i] != icons[j]);
        }
    }
}

TEST("Unique tint materials separate Alakazam's yellow fur and brown armor")
{
    u16 tinted[16];
    const u16 *base = GetColoredMonIconPalette(SPECIES_ALAKAZAM, 0, MON_MALE, FALSE, 0, tinted);
    for (u8 slot = 0; slot < 2; ++slot)
    {
        u32 id = DynamicTypeCustomMonId(TYPE_WATER, slot, 0, MOVE_NONE, MOVE_NONE, ABILITY_NONE);
        u16 battle[16];
        const u32 *source = GetMonSpritePalFromSpecies(SPECIES_ALAKAZAM, MON_MALE, FALSE, id);
        EXPECT(Rogue_ModifyPaletteDecompress(source, battle));
        EXPECT_EQ(battle[7] != RGB(15, 11, 1), slot == 1); // Brown armor shadow.
        EXPECT_EQ(battle[12] != RGB(31, 29, 3), slot == 0); // Yellow fur.
        EXPECT(GetColoredMonIconPalette(SPECIES_ALAKAZAM, 0, MON_MALE, FALSE, id, tinted) == tinted);
        EXPECT_EQ(tinted[9] != base[9], slot == 0);
        EXPECT_EQ(tinted[6] != base[6], slot == 1);
        EXPECT_EQ(tinted[7] != base[7], slot == 1);
        EXPECT_EQ(tinted[2], base[2]);
    }
}

TEST("Unique tint materials preserve Clefairy's dark ears and light coat")
{
    u16 battle[2][16], icon[2][16];
    for (u8 slot = 0; slot < 2; ++slot)
    {
        u32 id = DynamicTypeCustomMonId(TYPE_WATER, slot, 0, MOVE_NONE, MOVE_NONE, ABILITY_NONE);
        const u32 *source = GetMonSpritePalFromSpecies(SPECIES_CLEFAIRY, MON_MALE, FALSE, id);
        EXPECT(Rogue_ModifyPaletteDecompress(source, battle[slot]));
        EXPECT(GetColoredMonIconPalette(SPECIES_CLEFAIRY, 0, MON_MALE, FALSE, id, icon[slot]) == icon[slot]);
    }
    EXPECT_EQ(battle[1][11], RGB(31, 26, 23)); // Secondary preserves the pink coat.
    EXPECT_EQ(battle[0][6], RGB(19, 16, 14)); // Primary preserves the brown ear.
    EXPECT(GET_B(battle[1][6]) < GET_B(battle[0][11]));
    EXPECT(GET_B(icon[1][6]) < GET_B(icon[0][11]));
    EXPECT(GET_B(battle[1][8]) < GET_B(battle[1][6]));
    EXPECT(GET_B(battle[0][14]) < GET_B(battle[0][11]));
}

TEST("Unique tint materials keep Cubone's skull and club together on a Steel secondary roll")
{
    u16 tinted[16];
    u32 id = DynamicTypeCustomMonId(TYPE_STEEL, 1, 0, MOVE_NONE, MOVE_NONE, ABILITY_NONE);
    const u32 *source = GetMonSpritePalFromSpecies(SPECIES_CUBONE, MON_MALE, FALSE, id);
    EXPECT(Rogue_ModifyPaletteDecompress(source, tinted));
    EXPECT_EQ(GET_R(tinted[5]), GET_G(tinted[5])); // Bright bone on both skull and club.
    EXPECT_EQ(GET_G(tinted[5]), GET_B(tinted[5]));
    EXPECT(GET_R(tinted[5]) < 31);
    EXPECT_EQ(tinted[7], RGB(GET_R(tinted[7]), GET_R(tinted[7]), GET_R(tinted[7])));
    EXPECT(GET_R(tinted[7]) < GET_R(tinted[5]));
    EXPECT_EQ(tinted[3], RGB(18, 13, 11)); // Brown hide shadow.
}

TEST("Ditto uses two distinct whole-body Unique shades on its sprite and icon")
{
    u16 battle[2][16], icon[2][16];
    for (u8 slot = 0; slot < 2; ++slot)
    {
        u32 id = DynamicTypeCustomMonId(TYPE_WATER, slot, 0, MOVE_NONE, MOVE_NONE, ABILITY_NONE);
        const u32 *source = GetMonSpritePalFromSpecies(SPECIES_DITTO, MON_MALE, FALSE, id);
        EXPECT(Rogue_ModifyPaletteDecompress(source, battle[slot]));
        EXPECT(GetColoredMonIconPalette(SPECIES_DITTO, 0, MON_MALE, FALSE, id, icon[slot]) == icon[slot]);
    }
    EXPECT(battle[0][1] != battle[1][1]);
    EXPECT(icon[0][12] != icon[1][12]);
    EXPECT_EQ(battle[0][6], battle[1][6]);
}

TEST("Unique tint materials keep Swinub stripes on the coat and Charmander highlights on the face")
{
    u16 fur[2][16], icon[2][16], skin[2][16];
    for (u8 slot = 0; slot < 2; ++slot)
    {
        u32 id = DynamicTypeCustomMonId(TYPE_WATER, slot, 0, MOVE_NONE, MOVE_NONE, ABILITY_NONE);
        EXPECT(Rogue_ModifyPaletteDecompress(GetMonSpritePalFromSpecies(SPECIES_SWINUB, MON_MALE, FALSE, id), fur[slot]));
        EXPECT(GetColoredMonIconPalette(SPECIES_SWINUB, 0, MON_MALE, FALSE, id, icon[slot]) == icon[slot]);
        EXPECT(Rogue_ModifyPaletteDecompress(GetMonSpritePalFromSpecies(SPECIES_CHARMANDER, MON_MALE, FALSE, id), skin[slot]));
    }
    EXPECT(fur[0][3] != fur[1][3]);
    EXPECT(fur[0][5] != fur[1][5]);
    EXPECT(icon[0][6] != icon[1][6]);
    EXPECT(icon[0][7] != icon[1][7]);
    EXPECT_EQ(skin[1][6], RGB(31, 24, 12));
    EXPECT(skin[0][6] != skin[1][6]);
}

TEST("Unique tint materials keep revised party icons split on visible features")
{
    static const struct { u16 species; u8 primary, secondary; } cases[] = {
        { SPECIES_BLITZLE, 1, 8 },
        { SPECIES_ZEBSTRIKA, 1, 8 },
        { SPECIES_UNOWN, 1, 3 },
        { SPECIES_CASTFORM_NORMAL, 2, 3 },
        { SPECIES_GEODUDE_ALOLAN, 2, 14 },
        { SPECIES_RESHIRAM, 3, 2 },
        { SPECIES_BUNNELBY, 1, 6 },
        { SPECIES_DIGGERSBY, 1, 6 },
        { SPECIES_FLITTLE, 9, 7 },
        { SPECIES_ESPATHRA, 6, 8 },
        { SPECIES_ALAKAZAM_MEGA, 8, 6 },
        { SPECIES_RATTATA_ALOLAN, 1, 6 },
        { SPECIES_RATICATE_ALOLAN, 1, 6 },
        { SPECIES_KARTANA, 2, 4 },
        { SPECIES_BULBASAUR, 11, 4 },
        { SPECIES_IVYSAUR, 6, 7 },
        { SPECIES_VENUSAUR, 11, 7 },
        { SPECIES_VENUSAUR_MEGA, 11, 7 },
        { SPECIES_VENUSAUR_GIGANTAMAX, 8, 6 },
        { SPECIES_SUICUNE, 4, 11 },
        { SPECIES_PONYTA, 3, 8 },
        { SPECIES_RAPIDASH, 3, 8 },
        { SPECIES_CHARMANDER, 6, 4 },
        { SPECIES_CHARIZARD, 6, 11 },
        { SPECIES_CHARIZARD_MEGA_Y, 6, 11 },
        { SPECIES_CHARMELEON, 6, 4 },
        { SPECIES_ORICORIO_POM_POM, 9, 5 },
        { SPECIES_SNEASEL_HISUIAN, 1, 8 },
        { SPECIES_SNEASLER, 4, 1 },
        { SPECIES_SNEASEL, 1, 6 },
        { SPECIES_WEAVILE, 1, 6 },
        { SPECIES_PIDOVE, 2, 14 },
        { SPECIES_TRANQUILL, 2, 14 },
        { SPECIES_UNFEZANT, 2, 9 },
        { SPECIES_SHELLDER, 11, 7 },
        { SPECIES_CLOYSTER, 11, 14 },
        { SPECIES_SINISTEA_PHONY, 5, 11 },
        { SPECIES_EEVEE, 7, 3 },
        { SPECIES_EEVEE_GIGANTAMAX, 7, 3 },
        { SPECIES_VAPOREON, 13, 5 },
        { SPECIES_JOLTEON, 9, 3 },
        { SPECIES_FLAREON, 13, 11 },
        { SPECIES_UMBREON, 14, 5 },
        { SPECIES_LEAFEON, 12, 6 },
        { SPECIES_SYLVEON, 3, 11 },
        { SPECIES_REMORAID, 12, 2 },
        { SPECIES_OCTILLERY, 6, 4 },
        { SPECIES_PICHU, 12, 7 },
        { SPECIES_PICHU_SPIKY_EARED, 12, 7 },
        { SPECIES_PIKACHU, 9, 6 },
        { SPECIES_PIKACHU_COSPLAY, 9, 6 },
        { SPECIES_PIKACHU_ROCK_STAR, 10, 13 },
        { SPECIES_PIKACHU_BELLE, 5, 8 },
        { SPECIES_PIKACHU_POP_STAR, 5, 10 },
        { SPECIES_PIKACHU_PH_D, 10, 2 },
        { SPECIES_PIKACHU_LIBRE, 5, 6 },
        { SPECIES_PIKACHU_ORIGINAL_CAP, 5, 6 },
        { SPECIES_PIKACHU_HOENN_CAP, 5, 6 },
        { SPECIES_PIKACHU_SINNOH_CAP, 5, 6 },
        { SPECIES_PIKACHU_UNOVA_CAP, 5, 6 },
        { SPECIES_PIKACHU_KALOS_CAP, 5, 6 },
        { SPECIES_PIKACHU_ALOLA_CAP, 5, 6 },
        { SPECIES_PIKACHU_PARTNER_CAP, 5, 6 },
        { SPECIES_PIKACHU_WORLD_CAP, 5, 6 },
        { SPECIES_PIKACHU_GIGANTAMAX, 9, 3 },
        { SPECIES_RAICHU, 7, 4 },
        { SPECIES_RAICHU_ALOLAN, 8, 9 },
        { SPECIES_RAICHU_MEGA_X, 5, 6 },
        { SPECIES_RAICHU_MEGA_Y, 7, 4 },
        { SPECIES_GREAT_TUSK, 8, 6 },
        { SPECIES_SCREAM_TAIL, 10, 6 },
        { SPECIES_BRUTE_BONNET, 13, 4 },
        { SPECIES_IRON_TREADS, 1, 13 },
        { SPECIES_IRON_BUNDLE, 6, 12 },
        { SPECIES_SMOOCHUM, 7, 9 },
        { SPECIES_JYNX, 1, 8 },
        { SPECIES_CHIKORITA, 6, 4 },
        { SPECIES_BAYLEEF, 9, 4 },
        { SPECIES_MEGANIUM, 4, 7 },
        { SPECIES_MEGANIUM_MEGA, 4, 1 },
        { SPECIES_SHINX, 12, 5 },
        { SPECIES_LUXIO, 12, 5 },
        { SPECIES_LUXRAY, 12, 5 },
        { SPECIES_MAREEP, 8, 4 },
        { SPECIES_FLAAFFY, 6, 1 },
        { SPECIES_AMPHAROS, 4, 6 },
        { SPECIES_AMPHAROS_MEGA, 4, 1 },
        { SPECIES_POLTEAGEIST_PHONY, 3, 11 },
        { SPECIES_SINISTEA_ANTIQUE, 5, 11 },
        { SPECIES_POLTEAGEIST_ANTIQUE, 3, 11 },
        { SPECIES_POLTCHAGEIST_COUNTERFEIT, 3, 5 },
        { SPECIES_POLTCHAGEIST_ARTISAN, 3, 5 },
        { SPECIES_SINISTCHA_UNREMARKABLE, 3, 5 },
        { SPECIES_SINISTCHA_MASTERPIECE, 3, 5 },
        { SPECIES_TYROGUE, 11, 6 },
        { SPECIES_HITMONLEE, 6, 8 },
        { SPECIES_HITMONCHAN, 11, 10 },
        { SPECIES_HITMONTOP, 6, 5 },
        { SPECIES_SNOVER, 5, 9 },
        { SPECIES_ABOMASNOW, 5, 8 },
        { SPECIES_ABOMASNOW_MEGA, 5, 8 },
        { SPECIES_VIBRAVA, 11, 5 },
        { SPECIES_FLYGON, 5, 13 },
        { SPECIES_MISMAGIUS, 11, 12 },
        { SPECIES_AEGISLASH_SHIELD, 9, 6 },
        { SPECIES_AEGISLASH_BLADE, 9, 6 },
        { SPECIES_CRUSTLE, 7, 8 },
        { SPECIES_METAGROSS, 13, 2 },
        { SPECIES_FLOATZEL, 7, 4 },
        { SPECIES_CUBONE, 7, 3 },
        { SPECIES_MAROWAK, 7, 3 },
        { SPECIES_MAROWAK_ALOLAN, 1, 3 },
        { SPECIES_ESPEON, 12, 4 },
        { SPECIES_CASTFORM_SANDY, 14, 2 },
        { SPECIES_CLEFABLE, 11, 6 },
        { SPECIES_LYCANROC_DUSK, 7, 2 },
        { SPECIES_TAUROS_PALDEAN_COMBAT_BREED, 1, 2 },
        { SPECIES_BEARTIC, 3, 12 },
        { SPECIES_GLACEON, 12, 9 },
        { SPECIES_QUAGSIRE, 12, 9 },
        { SPECIES_ZAPDOS, 5, 7 },
        { SPECIES_CASTFORM_RAINY, 8, 2 },
    };
    for (u8 i = 0; i < ARRAY_COUNT(cases); ++i)
    {
        u16 tinted[16];
        const u16 *base = GetColoredMonIconPalette(cases[i].species, 0, MON_FEMALE, FALSE, 0, tinted);
        for (u8 slot = 0; slot < 2; ++slot)
        {
            u32 id = DynamicTypeCustomMonId(TYPE_FIRE, slot, 0, MOVE_NONE, MOVE_NONE, ABILITY_NONE);
            EXPECT(GetColoredMonIconPalette(cases[i].species, 0, MON_FEMALE, FALSE, id, tinted) == tinted);
            EXPECT_EQ(tinted[cases[i].primary] != base[cases[i].primary], slot == 0);
            EXPECT_EQ(tinted[cases[i].secondary] != base[cases[i].secondary], slot == 1);
            EXPECT_EQ(tinted[0], base[0]);
        }
    }
}

TEST("Unique party icons match the battle split on the Ralts line")
{
    static const u16 species[] = {SPECIES_RALTS, SPECIES_KIRLIA, SPECIES_GARDEVOIR};
    for (u8 i = 0; i < ARRAY_COUNT(species); ++i)
    {
        u16 tinted[16];
        const u16 *base = GetColoredMonIconPalette(species[i], 0, MON_FEMALE, FALSE, 0, tinted);
        EXPECT(base != tinted);
        for (u8 secondary = 0; secondary < 2; ++secondary)
        {
            u32 id = DynamicTypeCustomMonId(TYPE_DARK, secondary, 0, MOVE_NONE, MOVE_NONE, ABILITY_NONE);
            EXPECT(GetColoredMonIconPalette(species[i], 0, MON_FEMALE, FALSE, id, tinted) == tinted);
            // Green hair is primary on Kirlia and secondary on its relatives.
            EXPECT_EQ(tinted[5] != base[5], (species[i] == SPECIES_KIRLIA) != secondary);
            // Kirlia's skirt stays white. The dress on either side belongs to primary.
            EXPECT_EQ(tinted[3] != base[3], species[i] != SPECIES_KIRLIA && !secondary);
            EXPECT_EQ(tinted[0], base[0]);
        }
    }
}

TEST("Absol Psychic tint separates the white fur and dark markings")
{
    for (u8 layer = 0; layer < 2; ++layer)
    {
        u16 palette[16];
        u32 otId = DynamicTypeCustomMonId(TYPE_PSYCHIC, layer, 0, MOVE_NONE, MOVE_NONE, ABILITY_NONE);
        const u32 *spritePal = GetMonSpritePalFromSpecies(SPECIES_ABSOL, MON_MALE, FALSE, otId);
        EXPECT(Rogue_ModifyPaletteDecompress(spritePal, palette));
        EXPECT_EQ(palette[7], layer == 0 ? 32029 : RGB_WHITE); // coat highlight
        EXPECT_EQ(palette[9], layer == 0 ? 25848 : 27350); // coat shadow
        EXPECT_EQ(palette[3], layer == 1 ? 32029 : 21998); // horn highlight
        EXPECT_EQ(palette[5], RGB_BLACK); // outline
        EXPECT_EQ(palette[12], 4281); // eye
    }
}

TEST("Starly family Fairy battle palettes match the approved secondary masks")
{
    static const struct {
        u16 species;
        u16 palette[16];
    } cases[] = {
        {SPECIES_STARLY, {21331, 25274, 2114, 14801, 4195, 22231, 32767, 28538, 3375, 7710, 5494, 20085, 11630, 29407, 8543, 0}},
        {SPECIES_STARAVIA, {21331, 14706, 23125, 2114, 29407, 31710, 23254, 407, 5727, 4367, 23098, 17938, 8575, 0, 0, 0}},
        {SPECIES_STARAPTOR, {21331, 21174, 29407, 2114, 25274, 8467, 8542, 18906, 17939, 12654, 23254, 32767, 4367, 5727, 407, 0}},
    };
    u32 otId = DynamicTypeCustomMonId(TYPE_FAIRY, 1, 0, MOVE_NONE, MOVE_NONE, ABILITY_NONE);
    for (u8 i = 0; i < ARRAY_COUNT(cases); ++i)
    {
        u16 palette[16];
        const u32 *spritePal = GetMonSpritePalFromSpecies(cases[i].species, MON_FEMALE, FALSE, otId);
        EXPECT(Rogue_ModifyPaletteDecompress(spritePal, palette));
        for (u8 slot = 0; slot < ARRAY_COUNT(palette); ++slot)
            EXPECT_EQ(palette[slot], cases[i].palette[slot]);
    }
}

TEST("Unique follower tint does not carry into the Cafe")
{
    struct MapHeader oldHeader = gMapHeader;
    struct WarpData oldLocation = gSaveBlock1Ptr->location;
    struct WarpData oldLastWarp = gLastUsedWarp;
    u16 oldGraphics = FollowMon_GetGraphics(0);
    bool8 oldRun = FlagGet(FLAG_ROGUE_RUN_ACTIVE);
    const u16 *normalPalette;
    RogueGiftId uniqueId = DynamicTypeCustomMonId(TYPE_FIRE, 0, 0, 0, 0, 0);

    FollowMon_SetGraphics(0, SPECIES_SMEARGLE, FALSE, 0);
    normalPalette = FollowMon_GetGraphicsForPalSlot(1);
    FollowMon_SetGraphics(0, SPECIES_BULBASAUR, FALSE, uniqueId);

    FlagClear(FLAG_ROGUE_RUN_ACTIVE);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(ROGUE_AREA_TOWN_SQUARE);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(ROGUE_AREA_TOWN_SQUARE);
    SetWarpDestination(MAP_GROUP(ROGUE_INTERIOR_CAFE), MAP_NUM(ROGUE_INTERIOR_CAFE), WARP_ID_NONE, 4, 4);
    ApplyCurrentWarp();
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(ROGUE_INTERIOR_CAFE), MAP_NUM(ROGUE_INTERIOR_CAFE));
    RunOnLoadMapScript();

    EXPECT_EQ(FollowMon_GetGraphics(0), SPECIES_SMEARGLE);
    EXPECT_EQ(memcmp(FollowMon_GetGraphicsForPalSlot(1), normalPalette, 16 * sizeof(u16)), 0);

    FollowMon_SetGraphics(0, SPECIES_SMEARGLE, FALSE, uniqueId);
    EXPECT(memcmp(FollowMon_GetGraphicsForPalSlot(1), normalPalette, 16 * sizeof(u16)) != 0);
    SetWarpDestination(MAP_GROUP(ROGUE_INTERIOR_CAFE), MAP_NUM(ROGUE_INTERIOR_CAFE), WARP_ID_NONE, 5, 4);
    ApplyCurrentWarp();
    EXPECT(memcmp(FollowMon_GetGraphicsForPalSlot(1), normalPalette, 16 * sizeof(u16)) != 0);

    FollowMon_SetGraphicsRaw(0, oldGraphics, 0);
    gMapHeader = oldHeader;
    gSaveBlock1Ptr->location = oldLocation;
    gLastUsedWarp = oldLastWarp;
    if (oldRun)
        FlagSet(FLAG_ROGUE_RUN_ACTIVE);
}

static RogueGiftId DynamicOriginalUniqueAbilityCustomMonId(u16 move1, u16 move2, u32 abilitySeed, u32 uniqueAbility)
{
    return TestGift((uniqueAbility << 15) | (abilitySeed << 25)
        | (TEST_FORMAT_ORIGINAL_UNIQUE_ABILITY << 28), move1, move2);
}

static RogueGiftId DynamicTypeUniqueAbilityCustomMonId(u32 type, u32 typeSlot, u32 typeMoveChoice, u16 move1, u32 abilitySeed, u32 uniqueAbility)
{
    return TestGift(type | (typeSlot << 5) | (typeMoveChoice << 6) | (uniqueAbility << 16)
        | (abilitySeed << 26) | (TEST_FORMAT_MON_TYPE_UNIQUE_ABILITY << 28), move1, MOVE_NONE);
}


TEST("Dynamic custom unique ability lookup falls back for ordinary species")
{
    EXPECT_EQ(GetUniqueAbilityBySpeciesAndOtId(SPECIES_SHUCKLE, 0), ABILITY_SILVER_LINING);
}

TEST("Dynamic custom unique ability lookup overrides species mapping")
{
    RogueGiftId customMonId = DynamicOriginalUniqueAbilityCustomMonId(1, 2, 1, ABILITY_IMPACT);
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_SHUCKLE, 50, USE_RANDOM_IVS, FALSE, 0, OT_ID_CUSTOM_MON, customMonId);

    EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(customMonId), ABILITY_IMPACT);
    EXPECT_EQ(GetUniqueAbilityBySpeciesAndOtId(SPECIES_SHUCKLE, customMonId), ABILITY_IMPACT);
    EXPECT_EQ(GetMonUniqueAbility(&mon), ABILITY_IMPACT);
}

TEST("Dynamic custom unique ability lookup falls back when the encoded id has none")
{
    RogueGiftId customMonId = DynamicOriginalCustomMonId(1, 2, 1);

    EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(customMonId), ABILITY_NONE);
    EXPECT_EQ(GetUniqueAbilityBySpeciesAndOtId(SPECIES_SHUCKLE, customMonId), ABILITY_SILVER_LINING);
}

TEST("Dynamic custom unique ability lookup preserves both serialized formats and eligibility")
{
    u16 ability;
    u8 seed;

    // Exercise every encoded Ability, including excluded and out-of-range IDs,
    // with all adjacent seed bits set in turn. The two layouts use different
    // offsets for the unique Ability.
    for(ability = 0; ability < 1024; ++ability)
    {
        u16 expected = RogueGift_IsDynamicUniqueAbilityEligible(ability) ? ability : ABILITY_NONE;

        for(seed = 0; seed < 4; ++seed)
        {
            RogueGiftId originalId = DynamicOriginalUniqueAbilityCustomMonId(1, 2, seed, ability);
            RogueGiftId typedId = DynamicTypeUniqueAbilityCustomMonId(TYPE_DARK, 1, 3, 254, seed, ability);

            EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(originalId), expected);
            EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(typedId), expected);
        }
    }

    EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(CUSTOM_MON_NONE), ABILITY_NONE);
    EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(DynamicTypeCustomMonId(TYPE_DARK, 0, 0, 1, 2, 0)), ABILITY_NONE);
}

TEST("Dynamic custom type lookup preserves typed formats without decoding unrelated fields")
{
    RogueGiftId typedId = DynamicTypeCustomMonId(TYPE_FIRE, 1, 0, 1, 2, 0);
    RogueGiftId typedUniqueId = DynamicTypeUniqueAbilityCustomMonId(TYPE_DARK, 0, 3, 254, 1, ABILITY_UNMOVABLE);
    RogueGiftId originalId = DynamicOriginalUniqueAbilityCustomMonId(1, 2, 1, ABILITY_UNMOVABLE);

    EXPECT_EQ(RogueGift_GetCustomMonType(typedId, 0), TYPE_NONE);
    EXPECT_EQ(RogueGift_GetCustomMonType(typedId, 1), TYPE_FIRE);
    EXPECT_EQ(RogueGift_GetCustomMonType(typedId, 2), TYPE_NONE);
    EXPECT_EQ(RogueGift_GetCustomMonType(typedUniqueId, 0), TYPE_DARK);
    EXPECT_EQ(RogueGift_GetCustomMonType(typedUniqueId, 1), TYPE_NONE);
    EXPECT_EQ(RogueGift_GetCustomMonType(originalId, 0), TYPE_NONE);
    EXPECT_EQ(RogueGift_GetCustomMonType(originalId, 1), TYPE_NONE);
}

TEST("Safari reconstruction preserves a unique Pokemon's native ability slot")
{
    static const u16 sExpectedAbilities[] =
    {
        ABILITY_LEVITATE,
        ABILITY_NEUTRALIZING_GAS,
    };
    RogueGiftId customMonId = DynamicTypeCustomMonId(TYPE_FIRE, 0, 0, 0, 0, 0);
    u8 abilityNum;

    for(abilityNum = 0; abilityNum < ARRAY_COUNT(sExpectedAbilities); ++abilityNum)
    {
        struct Pokemon original;
        struct Pokemon restored;
        struct RogueSafariMon safariMon = {0};
        u16 eggSpecies = SPECIES_KOFFING;

        CreateMon(&original, SPECIES_WEEZING, 50, USE_RANDOM_IVS, FALSE, 0, OT_ID_CUSTOM_MON, customMonId);
        SetMonData(&original, MON_DATA_ABILITY_NUM, &abilityNum);
        RogueSafari_CopyToSafariMon(&original.box, &safariMon);

        ZeroMonData(&restored);
        CreateMon(&restored, SPECIES_KOFFING, 5, USE_RANDOM_IVS, FALSE, 0, OT_ID_PLAYER_ID, 0);
        RogueSafari_CopyFromSafariMon(&safariMon, &restored.box);
        SetMonData(&restored, MON_DATA_SPECIES, &eggSpecies);
        Rogue_ApplyCustomMonIdToMon(customMonId, &restored);

        EXPECT_EQ(GetMonData(&restored, MON_DATA_ABILITY_NUM), abilityNum);
        EXPECT_EQ(GetMonAbility(&restored), sExpectedAbilities[abilityNum]);
    }
}

TEST("Reapplying custom data keeps an explicit standard ability authoritative")
{
    RogueGiftId customMonId = DynamicOriginalCustomMonId(1, 2, 1);
    struct Pokemon mon;
    u8 abilityNum = 1;

    CreateMon(&mon, SPECIES_WEEZING, 50, USE_RANDOM_IVS, FALSE, 0, OT_ID_PLAYER_ID, 0);
    SetMonData(&mon, MON_DATA_ABILITY_NUM, &abilityNum);
    Rogue_ApplyCustomMonIdToMon(customMonId, &mon);

    EXPECT_EQ(GetMonData(&mon, MON_DATA_ABILITY_NUM), 0);
    EXPECT_EQ(GetMonAbility(&mon), RogueGift_GetCustomMonAbility(customMonId, 0));
}

TEST("Reapplying custom data preserves nature, IVs, and calculated stats")
{
    RogueGiftId customMonId = DynamicOriginalCustomMonId(1, 2, 1);
    struct Pokemon mon;
    u16 maxHp;
    u16 attack;
    u16 defense;
    u16 speed;
    u16 spAttack;
    u16 spDefense;

    CreateMon(&mon, SPECIES_WEEZING, 50, 31, FALSE, 0, OT_ID_PLAYER_ID, 0);
    SetNature(&mon, NATURE_ADAMANT);
    maxHp = GetMonData(&mon, MON_DATA_MAX_HP);
    attack = GetMonData(&mon, MON_DATA_ATK);
    defense = GetMonData(&mon, MON_DATA_DEF);
    speed = GetMonData(&mon, MON_DATA_SPEED);
    spAttack = GetMonData(&mon, MON_DATA_SPATK);
    spDefense = GetMonData(&mon, MON_DATA_SPDEF);

    Rogue_ApplyCustomMonIdToMon(customMonId, &mon);

    EXPECT_EQ(GetNature(&mon), NATURE_ADAMANT);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_IV), 31);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_ATK_IV), 31);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_DEF_IV), 31);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPEED_IV), 31);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPATK_IV), 31);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPDEF_IV), 31);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_MAX_HP), maxHp);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_ATK), attack);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_DEF), defense);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPEED), speed);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPATK), spAttack);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPDEF), spDefense);
}

#ifdef ROGUE_EXPANSION
TEST("Dynamic standard ability pool includes every audited regular ability once by mechanic")
{
    static const u16 sExpectedExclusions[] =
    {
        ABILITY_FORECAST,
        ABILITY_MULTITYPE,
        ABILITY_FLOWER_GIFT,
        ABILITY_ZEN_MODE,
        ABILITY_STANCE_CHANGE,
        ABILITY_SHIELDS_DOWN,
        ABILITY_SCHOOLING,
        ABILITY_DISGUISE,
        ABILITY_BATTLE_BOND,
        ABILITY_POWER_CONSTRUCT,
        ABILITY_RKS_SYSTEM,
        ABILITY_GULP_MISSILE,
        ABILITY_ICE_FACE,
        ABILITY_HUNGER_SWITCH,
        ABILITY_ZERO_TO_HERO,
        ABILITY_COMMANDER,
        ABILITY_TERA_SHIFT,
        ABILITY_TERA_SHELL,
        ABILITY_TERAFORM_ZERO,
        ABILITY_INSTANT_FORECAST,
        ABILITY_EMBODY_ASPECT_TEAL,
        ABILITY_EMBODY_ASPECT_HEARTHFLAME,
        ABILITY_EMBODY_ASPECT_WELLSPRING,
        ABILITY_EMBODY_ASPECT_CORNERSTONE,
        ABILITY_TRUANT,
        ABILITY_SLOW_START,
        ABILITY_DEFEATIST,
        ABILITY_STALL,
        ABILITY_NEUTRALIZING_GAS,
        ABILITY_WONDER_GUARD,
    };
    u16 eligibleCount = 0;
    u16 ability;
    u16 i;

    for(ability = 1; ability <= ABILITY_INSTANT_FORECAST; ++ability)
    {
        bool8 expected = TRUE;

        for(i = 0; i < ARRAY_COUNT(sExpectedExclusions); ++i)
        {
            if(sExpectedExclusions[i] == ability)
                expected = FALSE;
        }

        EXPECT_EQ(RogueGift_DebugIsStandardAbilityEligible(ability), expected);
        if(expected)
            ++eligibleCount;
    }

    EXPECT_EQ(eligibleCount, 281);
    EXPECT_EQ(RogueGift_DebugGetStandardAbilityGroupCount(), 267);
    EXPECT(RogueGift_DebugIsStandardAbilityEligible(ABILITY_SHADOW_TAG));
    EXPECT(RogueGift_DebugIsStandardAbilityEligible(ABILITY_ARENA_TRAP));
    EXPECT(RogueGift_DebugIsStandardAbilityEligible(ABILITY_IMPOSTER));
    EXPECT(RogueGift_DebugIsStandardAbilityEligible(ABILITY_MOODY));
    EXPECT(RogueGift_DebugIsStandardAbilityEligible(ABILITY_PARENTAL_BOND));
    EXPECT(RogueGift_DebugIsStandardAbilityEligible(ABILITY_EMERGENCY_EXIT));
    EXPECT(RogueGift_DebugIsStandardAbilityEligible(ABILITY_WIMP_OUT));
    EXPECT(RogueGift_DebugIsStandardAbilityEligible(ABILITY_AS_ONE_ICE_RIDER));
    EXPECT(RogueGift_DebugIsStandardAbilityEligible(ABILITY_AS_ONE_SHADOW_RIDER));
}

TEST("Duplicate standard ability names share one weighted flavor group")
{
    static const u16 sGroups[][3] =
    {
        { ABILITY_HUGE_POWER,       ABILITY_PURE_POWER },
        { ABILITY_CLOUD_NINE,       ABILITY_AIR_LOCK },
        { ABILITY_MOLD_BREAKER,     ABILITY_TERAVOLT,          ABILITY_TURBOBLAZE },
        { ABILITY_DAZZLING,         ABILITY_QUEENLY_MAJESTY,   ABILITY_ARMOR_TAIL },
        { ABILITY_STALWART,         ABILITY_PROPELLER_TAIL },
        { ABILITY_GOOEY,            ABILITY_TANGLING_HAIR },
        { ABILITY_ROUGH_SKIN,       ABILITY_IRON_BARBS },
        { ABILITY_RECEIVER,         ABILITY_POWER_OF_ALCHEMY },
        { ABILITY_PROTEAN,          ABILITY_LIBERO },
        { ABILITY_CLEAR_BODY,       ABILITY_WHITE_SMOKE },
        { ABILITY_MOXIE,            ABILITY_CHILLING_NEIGH },
        { ABILITY_EMERGENCY_EXIT,   ABILITY_WIMP_OUT },
    };
    u8 group;

    for(group = 0; group < ARRAY_COUNT(sGroups); ++group)
    {
        u8 flavorCount = sGroups[group][2] == ABILITY_NONE ? 2 : 3;
        u8 flavor;

        EXPECT_EQ(RogueGift_DebugGetStandardAbilityFlavorCount(sGroups[group][0]), flavorCount);
        for(flavor = 0; flavor < flavorCount; ++flavor)
        {
            EXPECT_EQ(RogueGift_DebugGetStandardAbilityGroupRepresentative(sGroups[group][flavor]), sGroups[group][0]);
            EXPECT_EQ(RogueGift_DebugGetStandardAbilityFlavor(sGroups[group][0], flavor), sGroups[group][flavor]);
        }
    }
}

TEST("Native standard ability checks reject an entire flavor group")
{
    EXPECT(RogueGift_DebugIsStandardAbilityNativeToEvolutionFamily(SPECIES_MEDITITE, ABILITY_HUGE_POWER));
    EXPECT(RogueGift_DebugIsStandardAbilityNativeToEvolutionFamily(SPECIES_MEDITITE, ABILITY_PURE_POWER));
    EXPECT(RogueGift_DebugIsStandardAbilityNativeToEvolutionFamily(SPECIES_WIMPOD, ABILITY_EMERGENCY_EXIT));
    EXPECT(RogueGift_DebugIsStandardAbilityNativeToEvolutionFamily(SPECIES_WIMPOD, ABILITY_WIMP_OUT));
}

TEST("Nine bit standard ability IDs round trip in both non Legendary formats")
{
    RogueGiftId originalId = DynamicOriginalCustomMonId(1, 2, ABILITY_POISON_PUPPETEER);
    RogueGiftId typedId = DynamicTypeCustomMonId(TYPE_FIRE, 0, 0, 1, 0, ABILITY_POISON_PUPPETEER);
    RogueGiftId flavorId = DynamicOriginalCustomMonId(1, 2, ABILITY_WIMP_OUT);
    RogueGiftId excludedId = DynamicOriginalCustomMonId(1, 2, ABILITY_INSTANT_FORECAST);

    EXPECT_EQ(RogueGift_GetCustomMonAbility(originalId, 0), ABILITY_POISON_PUPPETEER);
    EXPECT_EQ(RogueGift_GetCustomMonAbility(typedId, 0), ABILITY_POISON_PUPPETEER);
    EXPECT_EQ(RogueGift_GetCustomMonAbility(flavorId, 0), ABILITY_WIMP_OUT);
    EXPECT_EQ(RogueGift_GetCustomMonAbility(excludedId, 0), ABILITY_NONE);
    EXPECT_EQ(RogueGift_GetCustomMonMoveCount(originalId), 2);
    EXPECT_EQ(RogueGift_GetCustomMonMoveCount(typedId), 2);
}
#endif

TEST("Dynamic original format decodes epic payload without unique ability")
{
    RogueGiftId customMonId = DynamicOriginalCustomMonId(1, 2, 1);

    EXPECT_EQ(RogueGift_GetCustomMonMoveCount(customMonId), 2);
    EXPECT_NE(RogueGift_GetCustomMonAbility(customMonId, 0), ABILITY_NONE);
    EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(customMonId), ABILITY_NONE);
    EXPECT_EQ(RogueGift_GetCustomMonRarity(customMonId), UNIQUE_RARITY_EPIC);
}

TEST("Dynamic type format decodes epic payload without unique ability")
{
    RogueGiftId customMonId = DynamicTypeCustomMonId(TYPE_FIRE, 0, 0, 1, 0, 1);

    EXPECT_EQ(RogueGift_GetCustomMonType(customMonId, 0), TYPE_FIRE);
    EXPECT_EQ(RogueGift_GetCustomMonMoveCount(customMonId), 2);
    EXPECT_NE(RogueGift_GetCustomMonAbility(customMonId, 0), ABILITY_NONE);
    EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(customMonId), ABILITY_NONE);
    EXPECT_EQ(RogueGift_GetCustomMonRarity(customMonId), UNIQUE_RARITY_EPIC);
}

TEST("Dynamic original unique ability format decodes legendary payload")
{
    RogueGiftId customMonId = DynamicOriginalUniqueAbilityCustomMonId(1, 2, 1, ABILITY_IMPACT);

    EXPECT_EQ(RogueGift_GetCustomMonMoveCount(customMonId), 2);
    EXPECT_NE(RogueGift_GetCustomMonAbility(customMonId, 0), ABILITY_NONE);
    EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(customMonId), ABILITY_IMPACT);
    EXPECT_EQ(RogueGift_GetCustomMonRarity(customMonId), UNIQUE_RARITY_LEGENDARY);
}

TEST("Dynamic unique ability pool includes Starmobile")
{
    RogueGiftId customMonId = DynamicOriginalUniqueAbilityCustomMonId(1, 2, 1, ABILITY_STARMOBILE);

    EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(customMonId), ABILITY_STARMOBILE);
}

TEST("Dynamic unique ability pool serializes generated-only anomalous abilities")
{
    RogueGiftId chaosId = DynamicOriginalUniqueAbilityCustomMonId(1, 2, 1, ABILITY_CHAOS_THEORY);
    RogueGiftId shipId = DynamicOriginalUniqueAbilityCustomMonId(1, 2, 1, ABILITY_SHIP_OF_THESEUS);
    RogueGiftId engineId = DynamicOriginalUniqueAbilityCustomMonId(1, 2, 1, ABILITY_WORLD_ENGINE);
    RogueGiftId fluxId = DynamicOriginalUniqueAbilityCustomMonId(1, 2, 1, ABILITY_CHROMATIC_FLUX);
    RogueGiftId mirrorId = DynamicOriginalUniqueAbilityCustomMonId(1, 2, 1, ABILITY_MIRROR_WORLD);
    RogueGiftId libraryId = DynamicOriginalUniqueAbilityCustomMonId(1, 2, 1, ABILITY_LIVING_LIBRARY);

    EXPECT(RogueGift_IsAnomalousUniqueAbility(ABILITY_CHAOS_THEORY));
    EXPECT(RogueGift_IsAnomalousUniqueAbility(ABILITY_SHIP_OF_THESEUS));
    EXPECT(RogueGift_IsAnomalousUniqueAbility(ABILITY_WORLD_ENGINE));
    EXPECT(RogueGift_IsAnomalousUniqueAbility(ABILITY_CHROMATIC_FLUX));
    EXPECT(RogueGift_IsAnomalousUniqueAbility(ABILITY_MIRROR_WORLD));
    EXPECT(RogueGift_IsAnomalousUniqueAbility(ABILITY_LIVING_LIBRARY));
    EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(chaosId), ABILITY_CHAOS_THEORY);
    EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(shipId), ABILITY_SHIP_OF_THESEUS);
    EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(engineId), ABILITY_WORLD_ENGINE);
    EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(fluxId), ABILITY_CHROMATIC_FLUX);
    EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(mirrorId), ABILITY_MIRROR_WORLD);
    EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(libraryId), ABILITY_LIVING_LIBRARY);
}

TEST("Debug anomalous generator creates a Legendary with an anomalous ability")
{
    RogueGiftId customMonId = RogueGift_DebugCreateAnomalousMonId(SPECIES_BULBASAUR);

    EXPECT_EQ(RogueGift_GetCustomMonRarity(customMonId), UNIQUE_RARITY_LEGENDARY);
    EXPECT(RogueGift_IsAnomalousUniqueAbility(RogueGift_GetCustomMonUniqueAbility(customMonId)));
    EXPECT_EQ(RogueGift_GetCustomMonMoveCount(customMonId), 2);
    EXPECT_NE(RogueGift_GetCustomMonAbility(customMonId, 0), ABILITY_NONE);
}

TEST("Dynamic Unique custom gift transfer preserves its encrypted payload")
{
    struct Pokemon mon;
    RogueGiftId customMonId = RogueGift_DebugCreateAnomalousMonId(SPECIES_BULBASAUR);

    memset(gPlayerParty, 0, sizeof(gPlayerParty));
    gPlayerPartyCount = 0;
    RogueGift_CreateMon(customMonId, &mon, SPECIES_BULBASAUR, 50, USE_RANDOM_IVS);

    EXPECT_EQ(GiveTradedMonToPlayer(&mon), MON_GIVEN_TO_PARTY);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SANITY_IS_BAD_EGG), FALSE);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), SPECIES_BULBASAUR);
    EXPECT_EQ(RogueGift_GetCustomMonId(&gPlayerParty[0]), customMonId);
}

TEST("Dynamic unique ability eligibility audit contains 583 abilities")
{
    static const u16 sExpectedExclusions[] =
    {
        ABILITY_UNUSED_320,
        ABILITY_PASSIVE_INCOME,
        ABILITY_DEBUG,
        ABILITY_BOUNTY,
        ABILITY_BITTER_RUSE,
        ABILITY_ULTRA_FALLOUT,
        ABILITY_ULTRA_SWOLE,
        ABILITY_ULTRA_STRUT,
        ABILITY_ULTRA_CONDUCTOR,
        ABILITY_ULTRA_ASCENT,
        ABILITY_ULTRA_EDGE,
        ABILITY_ULTRA_DEVOUR,
        ABILITY_ULTRA_VENIN,
        ABILITY_ULTRA_INJECTION,
        ABILITY_ULTRA_BASTION,
        ABILITY_ULTRA_DETONATION,
        ABILITY_UNSPEAKABLE,
        ABILITY_BLACK_ICE,
        ABILITY_ECHO_INSTINCT,
        ABILITY_SPORE_INSTINCT,
        ABILITY_HEX_INSTINCT,
        ABILITY_MOLT_INSTINCT,
        ABILITY_FLUX_INSTINCT,
        ABILITY_DRIVE_PROTOCOL,
        ABILITY_AIM_PROTOCOL,
        ABILITY_IMPACT_PROTOCOL,
        ABILITY_LOCK_PROTOCOL,
        ABILITY_HEAT_PROTOCOL,
        ABILITY_SURGE_PROTOCOL,
        ABILITY_HUNT_INSTINCT,
        ABILITY_EDGE_PROTOCOL,
        ABILITY_MIND_PROTOCOL,
        ABILITY_ARRAY_PROTOCOL,
        ABILITY_GUARD_INSTINCT,
        ABILITY_STORM_INSTINCT,
        ABILITY_COUNTERPUNCH,
        ABILITY_KINGS_DOMAIN,
        ABILITY_COLOSSAL,
        ABILITY_TRASH_ALCHEMY,
        ABILITY_POTENTIAL,
        ABILITY_WHY_NOT,
        ABILITY_SIEGE_INSTINCT,
        ABILITY_CRASH_PROTOCOL,
        ABILITY_HIDDEN_STASH,
        ABILITY_VANISHING_ACT,
        ABILITY_GLACIAL_FORTRESS,
    };
    u16 ability;
    u16 eligibleCount = 0;
    u16 i;

    for(ability = ABILITY_STRONG_WINDS; ability <= ABILITY_GLACIAL_FORTRESS; ++ability)
    {
        if(RogueGift_IsDynamicUniqueAbilityEligible(ability))
            ++eligibleCount;
    }

    EXPECT_EQ(eligibleCount, 583);
    EXPECT_EQ(RogueGift_GetDynamicUniqueAbilityPoolCount(), 583);
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_STRONG_WINDS));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_STARMOBILE));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_FLOCK_STEP));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_COLD_PREMONITION));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_DEAD_HEAT));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_SPIRIT_FEAST));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_EMERALD_ACCORD));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_SAND_COMMAND));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_BLAST_SHIELD));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_FLAK_SHIELD));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_BOG_BODY));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_GUIDING_FLAMES));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_FALSE_GROUND));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_TUNDRA_REIGN));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_ASTRAL_REIGN));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_SWORD_AND_BOARD));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_WANDERING_HUNTER));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_SMOG_REFINERY));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_SNOWBALL_FIGHT));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_TEMPORAL_SHIFT));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_HORN_LOCK));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_COUNTERSPELL));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_FEVER_PITCH));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_RAPID_REPLICA));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_MENHIR));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_COUNTERSTEP));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_CHAOS_THEORY));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_SHIP_OF_THESEUS));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_WORLD_ENGINE));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_CHROMATIC_FLUX));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_MIRROR_WORLD));
    EXPECT(RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_LIVING_LIBRARY));
    EXPECT(!RogueGift_IsDynamicUniqueAbilityEligible(ABILITY_GLACIAL_FORTRESS));
    EXPECT(RogueGift_IsAnomalousUniqueAbility(ABILITY_CHAOS_THEORY));
    EXPECT(RogueGift_IsAnomalousUniqueAbility(ABILITY_SHIP_OF_THESEUS));
    EXPECT(RogueGift_IsAnomalousUniqueAbility(ABILITY_WORLD_ENGINE));
    EXPECT(RogueGift_IsAnomalousUniqueAbility(ABILITY_CHROMATIC_FLUX));
    EXPECT(RogueGift_IsAnomalousUniqueAbility(ABILITY_MIRROR_WORLD));
    EXPECT(RogueGift_IsAnomalousUniqueAbility(ABILITY_LIVING_LIBRARY));
    EXPECT(!RogueGift_IsAnomalousUniqueAbility(ABILITY_ADAPTIVE_ORIGIN));

    for(i = 0; i < ARRAY_COUNT(sExpectedExclusions); ++i)
        EXPECT(!RogueGift_IsDynamicUniqueAbilityEligible(sExpectedExclusions[i]));
}

TEST("Dynamic legendary payload stores direct ten bit unique ability ids")
{
    RogueGiftId customMonId = DynamicOriginalUniqueAbilityCustomMonId(1, 2, 3, ABILITY_COUNTERSPELL);

    EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(customMonId), ABILITY_COUNTERSPELL);
    EXPECT_NE(RogueGift_GetCustomMonAbility(customMonId, 0), ABILITY_NONE);
}

TEST("Dynamic legendary standard ability seed decodes stably")
{
    RogueGiftId seedOneId = DynamicOriginalUniqueAbilityCustomMonId(1, 2, 1, ABILITY_STARMOBILE);
    RogueGiftId seedThreeId = DynamicOriginalUniqueAbilityCustomMonId(1, 2, 3, ABILITY_STARMOBILE);

    EXPECT_EQ(RogueGift_GetCustomMonAbility(seedOneId, 0), RogueGift_GetCustomMonAbility(seedOneId, 0));
    EXPECT_NE(RogueGift_GetCustomMonAbility(seedOneId, 0), ABILITY_NONE);
    EXPECT_NE(RogueGift_GetCustomMonAbility(seedThreeId, 0), ABILITY_NONE);
    EXPECT_NE(RogueGift_GetCustomMonAbility(seedOneId, 0), RogueGift_GetCustomMonAbility(seedThreeId, 0));
}



TEST("Dream Sequence gifts can learn Dream Eater from the tutor and see it in the Pokedex")
{
    struct Pokemon mon;
    static const u16 abilities[] = { ABILITY_DREAM_SEQUENCE, ABILITY_IMPACT };
    u16 moves[MOVES_COUNT];
    u16 count;
    u16 i;
    u32 dreamEaterCount;

    for (u16 j = 0; j < ARRAY_COUNT(abilities); ++j)
    {
        u16 ability = abilities[j];
        RogueGiftId id = DynamicOriginalUniqueAbilityCustomMonId(1, 2, 1, ability);
        RogueGift_CreateMon(id, &mon, SPECIES_BULBASAUR, 50, USE_RANDOM_IVS);
        EXPECT_EQ(GetMonUniqueAbility(&mon), ability);
        EXPECT(!MonKnowsMove(&mon, MOVE_DREAM_EATER));
        EXPECT_EQ(RoguePokedex_GetAddedAbilityTutorMove(SPECIES_BULBASAUR, GetMonData(&mon, MON_DATA_OT_ID)),
                  ability == ABILITY_DREAM_SEQUENCE ? MOVE_DREAM_EATER : MOVE_NONE);

        count = GetTutorMoves(&mon, moves, ARRAY_COUNT(moves));
        dreamEaterCount = 0;
        for (i = 0; i < count; ++i)
            dreamEaterCount += moves[i] == MOVE_DREAM_EATER;
        EXPECT_EQ(dreamEaterCount, ability == ABILITY_DREAM_SEQUENCE);
    }

    EXPECT_EQ(RoguePokedex_GetAddedAbilityTutorMove(SPECIES_DROWZEE, 0), MOVE_NONE);
    EXPECT_EQ(RoguePokedex_GetAddedAbilityTutorMove(SPECIES_HYPNO, 0), MOVE_NONE);
}

TEST("Abyssal Maw gifts offer Ice Fang as a second bite through the tutor")
{
    struct Pokemon mon;
    u16 moves[MOVES_COUNT];
    RogueGiftId id = DynamicOriginalUniqueAbilityCustomMonId(1, 2, 1, ABILITY_ABYSSAL_MAW);
    RogueGift_CreateMon(id, &mon, SPECIES_BULBASAUR, 50, USE_RANDOM_IVS);
    EXPECT_EQ(RoguePokedex_GetAddedAbilityTutorMove(SPECIES_BULBASAUR, GetMonData(&mon, MON_DATA_OT_ID)), MOVE_ICE_FANG);
    u16 count = GetTutorMoves(&mon, moves, ARRAY_COUNT(moves));
    u32 matches = 0;
    for (u32 i = 0; i < count; i++)
        matches += moves[i] == MOVE_ICE_FANG;
    EXPECT_EQ(matches, 1);
}

TEST("Cross Training supports Blaze Kick and grants tutor and Pokedex access to Ice Punch")
{
    struct Pokemon mon;
    u16 moves[MOVES_COUNT];
    RogueGiftId id = DynamicOriginalUniqueAbilityCustomMonId(1, 2, 1, ABILITY_CROSS_TRAINING);
    RogueGift_CreateMon(id, &mon, SPECIES_BULBASAUR, 50, USE_RANDOM_IVS);
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_CROSS_TRAINING, MOVE_BLAZE_KICK));
    EXPECT_EQ(RoguePokedex_GetAddedAbilityTutorMove(SPECIES_BULBASAUR, GetMonData(&mon, MON_DATA_OT_ID)), MOVE_ICE_PUNCH);
    u16 count = GetTutorMoves(&mon, moves, ARRAY_COUNT(moves));
    u32 matches = 0;
    for (u32 i = 0; i < count; i++)
        matches += moves[i] == MOVE_ICE_PUNCH;
    EXPECT_EQ(matches, 1);
}

TEST("Dynamic unique ability synergy profiles preserve all audited pairings")
{
    u16 ability;
    u16 pairedAbilityCount = 0;

    for(ability = ABILITY_STRONG_WINDS; ability <= ABILITY_LIVING_LIBRARY; ++ability)
    {
        u16 profileId = RogueGift_DebugGetDynamicSynergyProfileId(ability);
        if (profileId)
        {
            u16 move = RogueGift_DebugSelectDynamicSynergyMove(SPECIES_DITTO, ability, MOVE_NONE, MOVE_NONE);
            EXPECT_NE(move, MOVE_NONE);
            EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ability, move));
            ++pairedAbilityCount;
        }
    }

    EXPECT_EQ(pairedAbilityCount, 261);
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(SPECIES_DITTO, ABILITY_WANING_MOON, 0, 0), MOVE_ECLIPSE);
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(SPECIES_DITTO, ABILITY_BREAKDANCE, 0, 0), MOVE_FAKE_OUT);
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(SPECIES_DITTO, ABILITY_PUFFED_UP, 0, 0), MOVE_FAKE_OUT);
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(SPECIES_DITTO, ABILITY_RATTLE_OFF, 0, 0), MOVE_SPIKY_SHIELD);
    EXPECT(!RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_RATTLE_OFF, MOVE_SPIKES));
}

TEST("Newest dynamic unique abilities use their required synergy profiles")
{
    EXPECT_EQ(RogueGift_DebugGetDynamicSynergyProfileId(ABILITY_TUNDRA_REIGN), 0);
    EXPECT_EQ(RogueGift_DebugGetDynamicSynergyProfileId(ABILITY_ASTRAL_REIGN), 0);
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SWORD_AND_BOARD, MOVE_PROTECT));
    EXPECT_EQ(RogueGift_DebugGetDynamicSynergyProfileId(ABILITY_WANDERING_HUNTER), 0);
    EXPECT_EQ(RogueGift_DebugGetDynamicSynergyProfileId(ABILITY_FALSE_GROUND), 0);
    EXPECT_EQ(RogueGift_DebugGetDynamicSynergyProfileId(ABILITY_SMOG_REFINERY), 0);
    EXPECT_EQ(RogueGift_DebugGetDynamicSynergyProfileId(ABILITY_TEMPORAL_SHIFT), 0);
    EXPECT_EQ(RogueGift_DebugGetDynamicSynergyProfileId(ABILITY_COUNTERSPELL), 0);
    EXPECT_EQ(RogueGift_DebugGetDynamicSynergyProfileId(ABILITY_FEVER_PITCH), 0);
    EXPECT_EQ(RogueGift_DebugGetDynamicSynergyProfileId(ABILITY_VANISHING_ACT), 0);
    EXPECT_EQ(RogueGift_DebugGetDynamicSynergyProfileId(ABILITY_MENHIR), 0);
    EXPECT_EQ(RogueGift_DebugGetDynamicSynergyProfileId(ABILITY_COUNTERSTEP), 0);
    EXPECT_EQ(RogueGift_DebugGetDynamicSynergyProfileId(ABILITY_CHAOS_THEORY), 0);
    EXPECT_EQ(RogueGift_DebugGetDynamicSynergyProfileId(ABILITY_SHIP_OF_THESEUS), 0);
    EXPECT_EQ(RogueGift_DebugGetDynamicSynergyProfileId(ABILITY_WORLD_ENGINE), 0);
    EXPECT_EQ(RogueGift_DebugGetDynamicSynergyProfileId(ABILITY_CHROMATIC_FLUX), 0);
    EXPECT_EQ(RogueGift_DebugGetDynamicSynergyProfileId(ABILITY_MIRROR_WORLD), 0);
    EXPECT_EQ(RogueGift_DebugGetDynamicSynergyProfileId(ABILITY_LIVING_LIBRARY), 0);
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(SPECIES_DITTO, ABILITY_RAPID_REPLICA, 0, 0), MOVE_TRANSFORM);
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_RAPID_REPLICA, MOVE_TRANSFORM));
    EXPECT(!RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_RAPID_REPLICA, MOVE_COPYCAT));
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(SPECIES_DITTO, ABILITY_HORN_LOCK, 0, 0), MOVE_RAGING_BULL);
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_HORN_LOCK, MOVE_RAGING_BULL));
    EXPECT(!RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_HORN_LOCK, MOVE_CLOSE_COMBAT));
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(
        SPECIES_DITTO, ABILITY_HORN_LOCK, MOVE_TACKLE, MOVE_CELEBRATE), MOVE_RAGING_BULL);
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(
        SPECIES_DITTO, ABILITY_HORN_LOCK, MOVE_RAGING_BULL, MOVE_CELEBRATE), MOVE_NONE);
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(SPECIES_DITTO, ABILITY_SNOWBALL_FIGHT, 0, 0), MOVE_FLING);
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SNOWBALL_FIGHT, MOVE_FLING));
    EXPECT(!RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SNOWBALL_FIGHT, MOVE_U_TURN));
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(
        SPECIES_DITTO, ABILITY_SNOWBALL_FIGHT, MOVE_TACKLE, MOVE_CELEBRATE), MOVE_FLING);
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(
        SPECIES_DITTO, ABILITY_SNOWBALL_FIGHT, MOVE_FLING, MOVE_CELEBRATE), MOVE_NONE);
}

TEST("Direct move synergy uses battle semantics instead of learnability")
{
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SWORD_AND_BOARD, MOVE_PROTECT));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SWORD_AND_BOARD, MOVE_DETECT));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SWORD_AND_BOARD, MOVE_SPIKY_SHIELD));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SWORD_AND_BOARD, MOVE_BANEFUL_BUNKER));
    EXPECT(!RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SWORD_AND_BOARD, MOVE_SWORDS_DANCE));

    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_GUIDING_FLAMES, MOVE_SHADOW_BALL));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_GUIDING_FLAMES, MOVE_CONFUSE_RAY));
    EXPECT(!RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_GUIDING_FLAMES, MOVE_FLAMETHROWER));

    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_FLOWER_FIELD, MOVE_PROTECT));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_FLOWER_FIELD, MOVE_TAUNT));
    EXPECT(!RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_FLOWER_FIELD, MOVE_BODY_SLAM));

    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_BRAVERY, MOVE_ROOST));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_WATER_GLIDE, MOVE_HURRICANE));
    EXPECT(!RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_WATER_GLIDE, MOVE_ROOST));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_BAG_OF_TRICKS, MOVE_TAUNT));
    EXPECT(!RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_BAG_OF_TRICKS, MOVE_HEAL_PULSE));

    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_RUMBLE_ROLL, MOVE_EARTH_POWER));
    EXPECT(!RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_RUMBLE_ROLL, MOVE_SPIKES));

    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SIGHTING_SYSTEM, MOVE_DYNAMIC_PUNCH));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SIGHTING_SYSTEM, MOVE_INFERNO));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SIGHTING_SYSTEM, MOVE_ZAP_CANNON));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SIGHTING_SYSTEM, MOVE_SING));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SIGHTING_SYSTEM, MOVE_FOCUS_BLAST));
    EXPECT(!RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SIGHTING_SYSTEM, MOVE_TACKLE));

    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_TANTRUM, MOVE_FOCUS_BLAST));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_MARKSMAN, MOVE_ZAP_CANNON));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_MONSOON, MOVE_U_TURN));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_INTENT, MOVE_DYNAMIC_PUNCH));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_TOXIC_DELUGE, MOVE_GUNK_SHOT));
    EXPECT(!RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_TOXIC_DELUGE, MOVE_TOXIC));
    EXPECT(!RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_TOXIC_DELUGE, MOVE_FLAMETHROWER));

    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SOLARBOOST, MOVE_WEATHER_BALL));
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(SPECIES_DITTO, ABILITY_STEALTH, 0, 0), MOVE_SHADOW_FORCE);
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_FAULT_FINDER, MOVE_EARTHQUAKE));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_FAULT_FINDER, MOVE_IRON_HEAD));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_HOT_SHELLS, MOVE_AURA_SPHERE));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_HECKLER, MOVE_BODY_SLAM));

}

TEST("Legendary synergy uses battle move flags and ability-specific triggers")
{
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SOARING_GALE, MOVE_MACH_WING));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SOARING_GALE, MOVE_STEEL_WING));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SOARING_GALE, MOVE_TAILWIND));
    EXPECT(!RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SOARING_GALE, MOVE_ROOST));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SERENE_VOICE, MOVE_DEAD_RINGER));
    EXPECT(!RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SERENE_VOICE, MOVE_SING));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_PYROMANCY, MOVE_OMINOUS_WIND));
    EXPECT(!RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_HEXCRAFT, MOVE_SWORDS_DANCE));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_EJECT, MOVE_BATON_PASS));
    EXPECT(!RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_ROADBURN, MOVE_BATON_PASS));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_ROADBURN, MOVE_SHED_TAIL));
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_MONSOON, MOVE_FOLD_SPACE));
}

TEST("Legendary synergies respect species restrictions and alternate move types")
{
    EXPECT_NE(RogueGift_DebugSelectDynamicSynergyMove(SPECIES_DITTO, ABILITY_SPIRIT_FEAST, MOVE_HYPERSPACE_FURY, MOVE_NONE), MOVE_NONE);
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(SPECIES_HOOPA_UNBOUND, ABILITY_SPIRIT_FEAST, MOVE_HYPERSPACE_FURY, MOVE_NONE), MOVE_NONE);
    EXPECT_NE(RogueGift_DebugSelectDynamicSynergyMove(SPECIES_DITTO, ABILITY_SHORT_CIRCUIT, MOVE_AURA_WHEEL, MOVE_NONE), MOVE_NONE);
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(SPECIES_MORPEKO_FULL_BELLY, ABILITY_SHORT_CIRCUIT, MOVE_AURA_WHEEL, MOVE_NONE), MOVE_NONE);
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(SPECIES_DITTO, ABILITY_SHORT_CIRCUIT, MOVE_LASER_BLADE, MOVE_NONE), MOVE_NONE);
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(SPECIES_DITTO, ABILITY_THERMAL_LIFT, MOVE_LASER_BLADE, MOVE_NONE), MOVE_NONE);
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_BRAIN_SURF, MOVE_BRAIN_FREEZE));
    bool8 rolledLaserBlade = FALSE;
    SeedRng(42);
    for (u16 i = 0; i < 512 && !rolledLaserBlade; ++i)
    {
        u16 move = RogueGift_DebugSelectDynamicSynergyMove(SPECIES_DITTO, ABILITY_SHORT_CIRCUIT, MOVE_NONE, MOVE_NONE);
        EXPECT_NE(move, MOVE_AURA_WHEEL);
        rolledLaserBlade = move == MOVE_LASER_BLADE;
    }
    EXPECT(rolledLaserBlade);
}

TEST("Evolved Unique recipients exclude sibling evolution moves")
{
    EXPECT(RogueGift_DebugIsMoveNativeToEvolutionFamily(SPECIES_VAPOREON, MOVE_VOLT_SWITCH));
    EXPECT_EQ(RogueGift_DebugGetEvolutionFamilyExoticMoveCount(SPECIES_VAPOREON),
              RogueGift_DebugGetEvolutionFamilyExoticMoveCount(SPECIES_EEVEE));
}

TEST("Qualifying custom moves preserve the rest of the rolled payload")
{
    // A random exotic move can satisfy the interaction.
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(
        SPECIES_DITTO, ABILITY_TOXIC_TANDEM, MOVE_GUNK_SHOT, MOVE_HYDRO_STEAM), MOVE_NONE);

    // The changed-type move is checked by the same semantic matcher.
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(
        SPECIES_DITTO, ABILITY_THERMAL_LIFT, MOVE_FIRE_LASH, MOVE_HYDRO_STEAM), MOVE_NONE);

    // Without a qualifying custom move, an eligible move is requested.
    SeedRng(0);
    EXPECT_NE(RogueGift_DebugSelectDynamicSynergyMove(
        SPECIES_DITTO, ABILITY_SWORD_AND_BOARD, MOVE_HYDRO_STEAM, MOVE_CHILLING_WATER), MOVE_NONE);
}

TEST("Galarian bird unique abilities use the required legendary synergy profiles")
{
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(SPECIES_DITTO, ABILITY_COLD_PREMONITION, 0, 0), MOVE_FREEZING_GLARE);
    EXPECT_EQ(RogueGift_DebugSelectDynamicSynergyMove(SPECIES_DITTO, ABILITY_DEAD_HEAT, 0, 0), MOVE_NONE);
    EXPECT(RogueGift_DebugDoesMoveMatchDynamicSynergy(ABILITY_SPIRIT_FEAST, MOVE_FOUL_PLAY));
}

TEST("Legendary sound synergy rolls more than five distinct non-native moves")
{
    bool8 seen[MOVES_COUNT] = {0};
    u16 count = 0;
    for (u16 seed = 0; seed < 100 && count < 10; ++seed)
    {
        SeedRng(seed);
        u16 move = RogueGift_DebugSelectDynamicSynergyMove(SPECIES_EXPLOUD, ABILITY_FINAL_STEP, 0, 0);
        EXPECT_NE(move, MOVE_NONE);
        EXPECT(gBattleMoves[move].soundMove);
        EXPECT(!RogueGift_DebugIsMoveNativeToEvolutionFamily(SPECIES_WHISMUR, move));
        if (!seen[move])
        {
            seen[move] = TRUE;
            ++count;
        }
    }
    EXPECT_GT(count, 5);
}

TEST("Dynamic Unique pool only includes Gimmighoul Chest Form")
{
#ifdef ROGUE_EXPANSION
    EXPECT(RogueGift_DebugIsSpeciesInDynamicUniquePool(SPECIES_GIMMIGHOUL_CHEST));
    EXPECT(!RogueGift_DebugIsSpeciesInDynamicUniquePool(SPECIES_GIMMIGHOUL_ROAMING));
#else
    ASSUME(FALSE);
#endif
}

TEST("Every eligible dynamic species has enough family-exotic moves")
{
    EXPECT(RogueGift_DebugAllDynamicSpeciesHaveExoticMoves(2));
}


TEST("Dynamic synergy selection respects physical special and mixed profiles")
{
    u16 physicalCounts[3] = {0};
    u16 specialCounts[3] = {0};
    u16 seed;

    for(seed = 0; seed < 256; ++seed)
    {
        SeedRng(seed);
        ++physicalCounts[gBattleMoves[RogueGift_DebugSelectDynamicSynergyMove(SPECIES_NINJASK, ABILITY_GUIDING_FLAMES, 0, 0)].split];
        SeedRng(seed);
        ++specialCounts[gBattleMoves[RogueGift_DebugSelectDynamicSynergyMove(SPECIES_ALAKAZAM, ABILITY_GUIDING_FLAMES, 0, 0)].split];
    }

    // All valid categories remain possible, while the stronger offensive stat
    // makes its matching category more likely.
    EXPECT_GT(physicalCounts[0], 0);
    EXPECT_GT(physicalCounts[1], 0);
    EXPECT_GT(physicalCounts[2], 0);
    EXPECT_GT(specialCounts[0], 0);
    EXPECT_GT(specialCounts[1], 0);
    EXPECT_GT(specialCounts[2], 0);
    EXPECT_GT(physicalCounts[0], physicalCounts[1]);
    EXPECT_GT(specialCounts[1], specialCounts[0]);
}






TEST("Dynamic type unique ability format decodes legendary payload")
{
    RogueGiftId customMonId = DynamicTypeUniqueAbilityCustomMonId(TYPE_FIRE, 0, 0, 1, 1, ABILITY_IMPACT);

    EXPECT_EQ(RogueGift_GetCustomMonType(customMonId, 0), TYPE_FIRE);
    EXPECT_EQ(RogueGift_GetCustomMonMoveCount(customMonId), 2);
    EXPECT_NE(RogueGift_GetCustomMonAbility(customMonId, 0), ABILITY_NONE);
    EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(customMonId), ABILITY_IMPACT);
    EXPECT_EQ(RogueGift_GetCustomMonRarity(customMonId), UNIQUE_RARITY_LEGENDARY);
}

TEST("Existing dynamic type format decodes without a unique ability")
{
    RogueGiftId customMonId = DynamicTypeCustomMonId(TYPE_FIRE, 0, 0, 0, 0, 0);

    EXPECT_EQ(RogueGift_GetCustomMonType(customMonId, 0), TYPE_FIRE);
    EXPECT_EQ(RogueGift_GetCustomMonMoveCount(customMonId), 1);
    EXPECT_EQ(RogueGift_GetCustomMonUniqueAbility(customMonId), ABILITY_NONE);
    EXPECT_EQ(RogueGift_GetCustomMonRarity(customMonId), UNIQUE_RARITY_COMMON);
}

TEST("Dynamic type formats decode all four altered-type move selectors")
{
    static const u16 sExpectedMoves[] =
    {
        MOVE_FIRE_LASH,
        MOVE_WILL_O_WISP,
        MOVE_OVERHEAT,
        MOVE_SACRED_FIRE,
    };
    u8 typeSlot;
    u8 typeMoveChoice;

    for(typeSlot = 0; typeSlot < 2; ++typeSlot)
    {
        for(typeMoveChoice = 0; typeMoveChoice < 4; ++typeMoveChoice)
        {
            RogueGiftId typedId = DynamicTypeCustomMonId(TYPE_FIRE, typeSlot, typeMoveChoice, 0, 0, 0);
            RogueGiftId typedUniqueId = DynamicTypeUniqueAbilityCustomMonId(TYPE_FIRE, typeSlot, typeMoveChoice, 0, 1, ABILITY_STARMOBILE);

            EXPECT_EQ(RogueGift_GetCustomMonType(typedId, typeSlot), TYPE_FIRE);
            EXPECT_EQ(RogueGift_GetCustomMonMove(typedId, 0), sExpectedMoves[typeMoveChoice]);
            EXPECT_EQ(RogueGift_GetCustomMonType(typedUniqueId, typeSlot), TYPE_FIRE);
            EXPECT_EQ(RogueGift_GetCustomMonMove(typedUniqueId, 0), sExpectedMoves[typeMoveChoice]);
        }
    }
}

TEST("Generated altered typings can roll every move choice in either slot")
{
    bool8 seen[2][4] = {{FALSE}};
    u16 seed;
    u8 seenCount = 0;

    for(seed = 0; seed < 2048 && seenCount < 8; ++seed)
    {
        RogueGiftId customMonId;
        u8 slot;
        u8 choice;

        SeedRng(seed);
        customMonId = RogueGift_CreateDynamicMonIdRaw(UNIQUE_RARITY_COMMON, SPECIES_BULBASAUR);
        if(((customMonId >> 28) & 3) != TEST_FORMAT_MON_TYPE)
            continue;

        slot = (customMonId >> 5) & 1;
        choice = (customMonId >> 6) & 3;
        if(!seen[slot][choice])
        {
            seen[slot][choice] = TRUE;
            ++seenCount;
        }
    }

    EXPECT_EQ(seenCount, 8);
}

TEST("Dynamic exotic move pool includes expanded curated moves")
{
    static const u16 sExpectedMoves[] =
    {
        MOVE_OBLIVION_WING,
        MOVE_DUAL_WINGBEAT,
        MOVE_ICE_SPINNER,
        MOVE_CLANGING_SCALES,
        MOVE_THOUSAND_ARROWS,
        MOVE_DIRE_CLAW,
        MOVE_TIDY_UP,
        MOVE_SHIMMER,
        MOVE_COLD_SNAP,
        MOVE_NIGHTFALL,
        MOVE_JETSTREAM,
        MOVE_THUNDERCRUSH,
        MOVE_FOUL_MIXTURE,
        MOVE_STAGE_FRIGHT,
        MOVE_WILD_GROWTH,
        MOVE_STATIC_BURST,
        MOVE_CHEAP_TRICK,
        MOVE_BRAINSTORM,
    };
    EXPECT_GE(RogueGift_DebugGetDynamicExoticMoveCount(), 227);
    for (u16 i = 0; i < ARRAY_COUNT(sExpectedMoves); ++i)
        EXPECT(RogueGift_DebugIsMoveExotic(sExpectedMoves[i]));

    for (u16 move = MOVE_ACID_RAIN; move <= MOVE_DEAD_RINGER; ++move)
        EXPECT(RogueGift_DebugIsMoveExotic(move));

}

TEST("Unique generation can roll every new exotic move")
{
    static const u16 additions[] = {
        MOVE_ACID_RAIN, MOVE_ECLIPSE, MOVE_INFESTED_TERRAIN, MOVE_PLAIN_TERRAIN,
        MOVE_SWIRLING_BLADE, MOVE_FLAME_RELAY, MOVE_PRESSURE_WASH, MOVE_FOLD_SPACE,
        MOVE_SHORTCHANGE, MOVE_DREDGE, MOVE_MACH_WING, MOVE_PETRIFY, MOVE_FLUTTER_KICK,
        MOVE_LASER_BLADE, MOVE_BAD_OMEN, MOVE_FRUIT_PUNCH, MOVE_RAIN_CHECK,
        MOVE_FIRE_DRILL, MOVE_BRAIN_FREEZE, MOVE_DEAD_RINGER,
    };
    bool8 seen[ARRAY_COUNT(additions)] = {0};
    u16 remaining = ARRAY_COUNT(additions);
    SeedRng(42);
    for (u16 roll = 0; roll < 2048 && remaining; ++roll)
    {
        // Ditto learns Plain Terrain naturally. Use a second family so every addition is eligible.
        u16 species = (roll & 1) ? SPECIES_DITTO : SPECIES_SHUCKLE;
        RogueGiftId gift = RogueGift_CreateDynamicMonIdRawWithTypingChance(UNIQUE_RARITY_COMMON, species, 0);
        for (u8 slot = 0; slot < 2; ++slot)
        {
            u16 move = RogueGift_GetCustomMonMove(gift, slot);
            for (u8 i = 0; i < ARRAY_COUNT(additions); ++i)
            {
                if (!seen[i] && additions[i] == move)
                {
                    seen[i] = TRUE;
                    --remaining;
                }
            }
        }
    }
    EXPECT_EQ(remaining, 0);
}

TEST("Standalone synergy moves are eligible as exotics")
{
    static const u16 sPromotedMoves[] =
    {
        MOVE_AIR_SLASH,
        MOVE_AQUA_STEP,
        MOVE_ATTACK_ORDER,
        MOVE_BITTER_BLADE,
        MOVE_BONEMERANG,
        MOVE_BONE_RUSH,
        MOVE_DRAGON_TAIL,
        MOVE_DRAIN_PUNCH,
        MOVE_FLARE_BLITZ,
        MOVE_FROST_BREATH,
        MOVE_JAW_LOCK,
        MOVE_PSYCHIC_FANGS,
        MOVE_SHADOW_BONE,
        MOVE_WATER_SHURIKEN,
        MOVE_DRAGON_HAMMER,
        MOVE_FREEZING_GLARE,
        MOVE_PHOTON_GEYSER,
        MOVE_SHELL_SIDE_ARM,
        MOVE_SPACIAL_REND,
        MOVE_TECHNO_BLAST,
        MOVE_TERA_STARSTORM,
        MOVE_UPROAR,
        MOVE_FUTURE_SIGHT,
        MOVE_POISON_JAB,
        MOVE_SACRED_FIRE,
        MOVE_SHIFT_GEAR,
        MOVE_BLAZE_KICK,
        MOVE_RAGING_BULL,
    };
    static const u16 sSynergyOnlyMoves[] =
    {
        MOVE_CHARGE,
        MOVE_MAGNET_RISE,
        MOVE_SWEET_KISS,
    };
    u8 i;

    for(i = 0; i < ARRAY_COUNT(sPromotedMoves); ++i)
        EXPECT(RogueGift_DebugIsMoveExotic(sPromotedMoves[i]));

    for(i = 0; i < ARRAY_COUNT(sSynergyOnlyMoves); ++i)
    {
        EXPECT(!RogueGift_DebugIsMoveExotic(sSynergyOnlyMoves[i]));
    }

    EXPECT(!RogueGift_DebugIsMoveExotic(MOVE_MIRROR_COAT));
}

TEST("Generated dynamic general moves are distinct and exclude the species profile")
{
    u16 seed;
    u8 checkedCount = 0;

    for(seed = 0; seed < 256 && checkedCount < 32; ++seed)
    {
        RogueGiftId customMonId;
        u16 move1;
        u16 move2;

        SeedRng(seed);
        customMonId = RogueGift_CreateDynamicMonIdRaw(UNIQUE_RARITY_EPIC, SPECIES_BULBASAUR);

        if(((customMonId >> 28) & 3) != 0)
            continue;

        move1 = RogueGift_GetCustomMonMove(customMonId, 0);
        move2 = RogueGift_GetCustomMonMove(customMonId, 1);
        EXPECT_NE(move1, move2);
        EXPECT(!RogueGift_DebugIsMoveNativeToEvolutionFamily(SPECIES_BULBASAUR, move1));
        EXPECT(!RogueGift_DebugIsMoveNativeToEvolutionFamily(SPECIES_BULBASAUR, move2));
        ++checkedCount;
    }

    EXPECT_EQ(checkedCount, 32);
}

TEST("Received movesets keep custom moves first without duplicates after evolution")
{
    RogueGiftId customMonId = DynamicOriginalCustomMonId(1, 2, 0);
    struct Pokemon baseMon;
    struct Pokemon evolvedMon;
    u8 i;
    u8 j;

    RogueGift_CreateMon(customMonId, &baseMon, SPECIES_BULBASAUR, 50, USE_RANDOM_IVS);
    RogueGift_CreateMon(customMonId, &evolvedMon, SPECIES_VENUSAUR, 50, USE_RANDOM_IVS);

    EXPECT_EQ(GetMonData(&baseMon, MON_DATA_MOVE1), RogueGift_GetCustomMonMove(customMonId, 0));
    EXPECT_EQ(GetMonData(&baseMon, MON_DATA_MOVE2), RogueGift_GetCustomMonMove(customMonId, 1));
    EXPECT_EQ(GetMonData(&evolvedMon, MON_DATA_MOVE1), RogueGift_GetCustomMonMove(customMonId, 0));
    EXPECT_EQ(GetMonData(&evolvedMon, MON_DATA_MOVE2), RogueGift_GetCustomMonMove(customMonId, 1));

    for(i = 0; i < MAX_MON_MOVES; ++i)
    {
        u16 baseMove = GetMonData(&baseMon, MON_DATA_MOVE1 + i);
        u16 evolvedMove = GetMonData(&evolvedMon, MON_DATA_MOVE1 + i);

        for(j = i + 1; j < MAX_MON_MOVES; ++j)
        {
            if(baseMove != MOVE_NONE)
                EXPECT_NE(baseMove, GetMonData(&baseMon, MON_DATA_MOVE1 + j));
            if(evolvedMove != MOVE_NONE)
                EXPECT_NE(evolvedMove, GetMonData(&evolvedMon, MON_DATA_MOVE1 + j));
        }
    }
}

TEST("Unique moves survive Safari, forgetting and evolution with a three-move Rare")
{
    struct Pokemon mon;
    u16 relearnable[255];
    u16 expected[3];
    u16 evolved = SPECIES_VENUSAUR;
    struct RogueSafariMon *record = NULL;
    RogueGiftId gift = DynamicTypeCustomMonId(TYPE_FIRE, 0, 0, MOVE_BRAIN_FREEZE, MOVE_DEAD_RINGER, ABILITY_NONE);

    EXPECT_EQ(RogueGift_GetCustomMonMoveCount(gift), 3);
    RogueGift_CreateMon(gift, &mon, SPECIES_BULBASAUR, 50, USE_RANDOM_IVS);
    for (u8 i = 0; i < 3; ++i)
        expected[i] = GetMonData(&mon, MON_DATA_MOVE1 + i);
    EXPECT_EQ(expected[1], MOVE_BRAIN_FREEZE);
    EXPECT_EQ(expected[2], MOVE_DEAD_RINGER);

    RogueSafari_PushMon(&mon);
    gRogueSaveBlock->dynamicUniquePokemon[0].customMonId = gift;
    RogueSave_FormatForWriting();
    EXPECT(RogueSave_FormatForReading());
    EXPECT(gRogueSaveBlock->dynamicUniquePokemon[0].customMonId == gift);
    for (u16 i = 0; i < ROGUE_SAFARI_TOTAL_MONS; ++i)
    {
        struct RogueSafariMon *entry = &gRogueSaveBlock->safariMons[i];
        if (entry->species == SPECIES_BULBASAUR && entry->customMonLookup
            && gRogueSaveBlock->safariMonCustomIds[entry->customMonLookup - 1] == gift)
        {
            record = entry;
            break;
        }
    }
    EXPECT(record != NULL);
    ZeroMonData(&mon);
    CreateMon(&mon, SPECIES_BULBASAUR, 5, USE_RANDOM_IVS, FALSE, 0, OT_ID_PLAYER_ID, 0);
    RogueSafari_CopyFromSafariMon(record, &mon.box);
    Rogue_ApplyCustomMonIdToMon(gRogueSaveBlock->safariMonCustomIds[record->customMonLookup - 1], &mon);
    SetMonData(&mon, MON_DATA_SPECIES, &evolved);
    for (u8 i = 0; i < MAX_MON_MOVES; ++i)
        SetMonMoveSlot(&mon, MOVE_TACKLE, i);

    u8 count = GetMoveRelearnerMoves(&mon, relearnable);
    for (u8 i = 0; i < 3; ++i)
    {
        EXPECT_EQ(RogueGift_GetCustomMonMove(RogueGift_GetCustomBoxMonId(&mon.box), i), expected[i]);
        bool8 found = FALSE;
        for (u8 j = 0; j < count; ++j)
            if (relearnable[j] == expected[i])
                found = TRUE;
        EXPECT(found);
    }
}

TEST("Generated abilities are non-native across rarity and evolution branches")
{
    static const u16 sSpecies[] =
    {
        SPECIES_BULBASAUR,
        SPECIES_EEVEE,
        SPECIES_RALTS,
    };
    static const u8 sRarities[] =
    {
        UNIQUE_RARITY_RARE,
        UNIQUE_RARITY_EPIC,
        UNIQUE_RARITY_LEGENDARY,
    };
    u8 speciesIndex;
    u8 rarityIndex;
    u16 seed;

    for(speciesIndex = 0; speciesIndex < ARRAY_COUNT(sSpecies); ++speciesIndex)
    {
        for(rarityIndex = 0; rarityIndex < ARRAY_COUNT(sRarities); ++rarityIndex)
        {
            for(seed = 0; seed < 32; ++seed)
            {
                RogueGiftId customMonId;
                u16 standardAbility;
                u16 uniqueAbility;

                SeedRng(seed);
                customMonId = RogueGift_CreateDynamicMonIdRaw(sRarities[rarityIndex], sSpecies[speciesIndex]);
                standardAbility = RogueGift_GetCustomMonAbility(customMonId, 0);
                uniqueAbility = RogueGift_GetCustomMonUniqueAbility(customMonId);

                if(standardAbility != ABILITY_NONE)
                    EXPECT(!RogueGift_DebugIsStandardAbilityNativeToEvolutionFamily(sSpecies[speciesIndex], standardAbility));
                if(uniqueAbility != ABILITY_NONE)
                    EXPECT(!RogueGift_DebugIsUniqueAbilityNativeToEvolutionFamily(sSpecies[speciesIndex], uniqueAbility));
            }
        }
    }
}

TEST("Generated altered type is distinct from both natural types")
{
    static const u16 sSpecies[] =
    {
        SPECIES_BULBASAUR,
        SPECIES_CHARIZARD,
        SPECIES_GYARADOS,
    };
    u8 speciesIndex;
    u16 seed;

    for(speciesIndex = 0; speciesIndex < ARRAY_COUNT(sSpecies); ++speciesIndex)
    {
        for(seed = 0; seed < 256; ++seed)
        {
            RogueGiftId customMonId;
            u8 format;
            u8 newType;

            SeedRng(seed);
            customMonId = RogueGift_CreateDynamicMonIdRaw(UNIQUE_RARITY_COMMON, sSpecies[speciesIndex]);
            format = (customMonId >> 28) & 3;
            if(format != TEST_FORMAT_MON_TYPE)
                continue;

            newType = customMonId & 0x1F;
            EXPECT_NE(newType, gSpeciesInfo[sSpecies[speciesIndex]].types[0]);
            EXPECT_NE(newType, gSpeciesInfo[sSpecies[speciesIndex]].types[1]);
        }
    }
}

TEST("Generated legendary standard ability seeds avoid native abilities")
{
    u16 seed;

    for(seed = 0; seed < 128; ++seed)
    {
        RogueGiftId customMonId;
        u16 generatedAbility;

        SeedRng(seed);
        customMonId = RogueGift_CreateDynamicMonIdRaw(UNIQUE_RARITY_LEGENDARY, SPECIES_BULBASAUR);
        generatedAbility = RogueGift_GetCustomMonAbility(customMonId, 0);

        EXPECT_NE(generatedAbility, ABILITY_NONE);
        EXPECT(!RogueGift_DebugIsStandardAbilityNativeToEvolutionFamily(SPECIES_BULBASAUR, generatedAbility));
    }
}

TEST("Generated legendary unique ability never duplicates the species native unique ability")
{
    static const struct
    {
        u16 species;
        u16 uniqueAbility;
    } sCases[] =
    {
        { SPECIES_SHUCKLE,  ABILITY_SILVER_LINING },
        { SPECIES_RAYQUAZA, ABILITY_EMERALD_ACCORD },
        { SPECIES_LANDORUS, ABILITY_SAND_COMMAND },
        { SPECIES_MINIOR,   ABILITY_BLAST_SHIELD },
        { SPECIES_CLODSIRE, ABILITY_BOG_BODY },
    };
    u8 i;
    u16 seed;

    for(i = 0; i < ARRAY_COUNT(sCases); ++i)
    {
        for(seed = 0; seed < 128; ++seed)
        {
            RogueGiftId customMonId;

            SeedRng(seed);
            customMonId = RogueGift_CreateDynamicMonIdRaw(UNIQUE_RARITY_LEGENDARY, sCases[i].species);
            EXPECT(!RogueGift_DebugIsUniqueAbilityNativeToEvolutionFamily(sCases[i].species, RogueGift_GetCustomMonUniqueAbility(customMonId)));
            EXPECT_NE(RogueGift_GetCustomMonUniqueAbility(customMonId), sCases[i].uniqueAbility);
        }
    }
}

TEST("Generated legendary direct interactions are usable in both typing formats")
{
    bool8 sawOriginal = FALSE;
    bool8 sawTyped = FALSE;
    u16 seed;

    for(seed = 0; seed < 4096 && (!sawOriginal || !sawTyped); ++seed)
    {
        RogueGiftId customMonId;
        u16 ability;
        u8 format;
        u8 i;
        bool8 found = FALSE;

        SeedRng(seed);
        customMonId = RogueGift_CreateDynamicMonIdRaw(UNIQUE_RARITY_LEGENDARY, SPECIES_DITTO);
        ability = RogueGift_GetCustomMonUniqueAbility(customMonId);
        if(RogueGift_DebugGetDynamicSynergyProfileId(ability) == 0)
            continue;

        for(i = 0; i < RogueGift_GetCustomMonMoveCount(customMonId); ++i)
        {
            if(RogueGift_DebugDoesMoveMatchDynamicSynergy(ability, RogueGift_GetCustomMonMove(customMonId, i)))
                found = TRUE;
        }
        EXPECT(found);

        format = (customMonId >> 28) & 3;
        if(format == TEST_FORMAT_ORIGINAL_UNIQUE_ABILITY)
            sawOriginal = TRUE;
        else if(format == TEST_FORMAT_MON_TYPE_UNIQUE_ABILITY)
            sawTyped = TRUE;
    }

    EXPECT(sawOriginal);
    EXPECT(sawTyped);
}



TEST("Generated Creation legendary includes a status move matching its effective primary type")
{
    bool8 sawOriginal = FALSE;
    bool8 sawTyped = FALSE;
    u32 seed;

    for(seed = 0; seed < 8192 && (!sawOriginal || !sawTyped); ++seed)
    {
        RogueGiftId customMonId;
        u8 format;
        u8 creationType;
        u16 i;
        bool8 foundMove = FALSE;

        SeedRng(seed);
        customMonId = RogueGift_CreateDynamicMonIdRaw(UNIQUE_RARITY_LEGENDARY, SPECIES_DITTO);
        if(RogueGift_GetCustomMonUniqueAbility(customMonId) != ABILITY_CREATION)
            continue;

        format = (customMonId >> 28) & 3;
        creationType = RogueGift_GetCustomMonType(customMonId, 0);
        if(creationType == TYPE_NONE)
            creationType = TYPE_NORMAL;
        for(i = 0; i < RogueGift_GetCustomMonMoveCount(customMonId); ++i)
        {
            if(RogueGift_DebugDoesMoveMatchCreationSynergy(creationType, RogueGift_GetCustomMonMove(customMonId, i)))
                foundMove = TRUE;
        }

        EXPECT(foundMove);
        if(format == TEST_FORMAT_ORIGINAL_UNIQUE_ABILITY)
            sawOriginal = TRUE;
        else if(format == TEST_FORMAT_MON_TYPE_UNIQUE_ABILITY)
            sawTyped = TRUE;
    }

    EXPECT(sawOriginal);
    EXPECT(sawTyped);
}

TEST("Creation synergy profiles select valid moves for every supported type")
{
    static const bool8 sSupportedTypes[NUMBER_OF_MON_TYPES] =
    {
        [TYPE_NORMAL] = TRUE,
        [TYPE_FIGHTING] = TRUE,
        [TYPE_FLYING] = TRUE,
        [TYPE_FIRE] = TRUE,
        [TYPE_WATER] = TRUE,
        [TYPE_POISON] = TRUE,
        [TYPE_GROUND] = TRUE,
        [TYPE_ROCK] = TRUE,
        [TYPE_BUG] = TRUE,
        [TYPE_GHOST] = TRUE,
        [TYPE_STEEL] = TRUE,
        [TYPE_GRASS] = TRUE,
        [TYPE_ELECTRIC] = TRUE,
        [TYPE_PSYCHIC] = TRUE,
        [TYPE_ICE] = TRUE,
        [TYPE_DRAGON] = TRUE,
        [TYPE_DARK] = TRUE,
        [TYPE_FAIRY] = TRUE,
    };
    u8 type;

    for(type = 0; type < NUMBER_OF_MON_TYPES; ++type)
    {
        u16 move;

        SeedRng(type);
        move = RogueGift_DebugSelectCreationSynergyMove(SPECIES_DITTO, type, MOVE_NONE);
        if(sSupportedTypes[type])
            EXPECT(RogueGift_DebugDoesMoveMatchCreationSynergy(type, move));
        else
            EXPECT_EQ(move, MOVE_NONE);
    }
}

TEST("Dynamic generation round-trips every rarity and typing format")
{
    static const u8 sRarities[] =
    {
        UNIQUE_RARITY_COMMON,
        UNIQUE_RARITY_RARE,
        UNIQUE_RARITY_EPIC,
        UNIQUE_RARITY_LEGENDARY,
    };
    static const u8 sOriginalMoveCounts[] = { 2, 1, 2, 2 };
    static const u8 sTypedMoveCounts[] = { 1, 3, 2, 2 };
    u8 i;

    for(i = 0; i < ARRAY_COUNT(sRarities); ++i)
    {
        bool8 sawOriginal = FALSE;
        bool8 sawTyped = FALSE;
        u16 seed;

        for(seed = 0; seed < 256 && (!sawOriginal || !sawTyped); ++seed)
        {
            u8 format;
            RogueGiftId customMonId;

            SeedRng(seed);
            customMonId = RogueGift_CreateDynamicMonIdRaw(sRarities[i], SPECIES_BULBASAUR);
            format = (customMonId >> 28) & 3;

            EXPECT_EQ(RogueGift_GetCustomMonRarity(customMonId), sRarities[i]);
            if(format == TEST_FORMAT_MON_TYPE || format == TEST_FORMAT_MON_TYPE_UNIQUE_ABILITY)
            {
                sawTyped = TRUE;
                EXPECT_EQ(RogueGift_GetCustomMonMoveCount(customMonId), sTypedMoveCounts[i]);
            }
            else
            {
                sawOriginal = TRUE;
                EXPECT_EQ(RogueGift_GetCustomMonMoveCount(customMonId), sOriginalMoveCounts[i]);
            }
        }

        EXPECT(sawOriginal);
        EXPECT(sawTyped);
    }
}
