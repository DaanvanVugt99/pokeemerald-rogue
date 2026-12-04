static const u16 *GetPichuFamilyTintLayers(u16 species)
{
    static const u16 pichu[16] = {
        [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED,
        [2] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 pichuSpikyEared[16] = {
        [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [2] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 pikachu[16] = {
        [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 pikachuCosplay[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [4] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 pikachuRockStar[16] = {
        [3] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [9] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 pikachuBelle[16] = {
        [2] = RGB_RED, [4] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED,
        [1] = RGB_GREEN, [6] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 pikachuPopStar[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [9] = RGB_RED, [11] = RGB_RED,
        [4] = RGB_GREEN, [8] = RGB_GREEN, [10] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 pikachuPhD[16] = {
        [4] = RGB_RED, [6] = RGB_RED, [8] = RGB_RED,
        [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 pikachuLibre[16] = {
        [3] = RGB_RED, [5] = RGB_RED, [7] = RGB_RED,
        [6] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 pikachuOriginalCap[16] = {
        [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [2] = RGB_GREEN, [5] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 pikachuHoennCap[16] = {
        [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED,
        [2] = RGB_GREEN, [4] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 pikachuKalosCap[16] = {
        [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [6] = RGB_GREEN,
    };
    static const u16 pikachuAlolaCap[16] = {
        [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 pikachuPartnerCap[16] = {
        [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [2] = RGB_GREEN, [5] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 pikachuWorldCap[16] = {
        [8] = RGB_RED, [9] = RGB_RED, [12] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN,
    };
    static const u16 pikachuGigantamax[16] = {
        [7] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED, [13] = RGB_RED, [15] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 raichu[16] = {
        [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 raichuAlolan[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 raichuMegaX[16] = {
        [6] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [15] = RGB_RED,
        [2] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 raichuMegaY[16] = {
        [2] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED, [9] = RGB_RED,
        [4] = RGB_GREEN, [8] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
    };

    switch (species)
    {
    case SPECIES_PICHU: return pichu;
    case SPECIES_PICHU_SPIKY_EARED: return pichuSpikyEared;
    case SPECIES_PIKACHU: return pikachu;
    case SPECIES_PIKACHU_COSPLAY: return pikachuCosplay;
    case SPECIES_PIKACHU_ROCK_STAR: return pikachuRockStar;
    case SPECIES_PIKACHU_BELLE: return pikachuBelle;
    case SPECIES_PIKACHU_POP_STAR: return pikachuPopStar;
    case SPECIES_PIKACHU_PH_D: return pikachuPhD;
    case SPECIES_PIKACHU_LIBRE: return pikachuLibre;
    case SPECIES_PIKACHU_ORIGINAL_CAP: return pikachuOriginalCap;
    case SPECIES_PIKACHU_HOENN_CAP: return pikachuHoennCap;
    case SPECIES_PIKACHU_SINNOH_CAP: return pikachuHoennCap;
    case SPECIES_PIKACHU_UNOVA_CAP: return pikachuOriginalCap;
    case SPECIES_PIKACHU_KALOS_CAP: return pikachuKalosCap;
    case SPECIES_PIKACHU_ALOLA_CAP: return pikachuAlolaCap;
    case SPECIES_PIKACHU_PARTNER_CAP: return pikachuPartnerCap;
    case SPECIES_PIKACHU_WORLD_CAP: return pikachuWorldCap;
    case SPECIES_PIKACHU_GIGANTAMAX: return pikachuGigantamax;
    case SPECIES_RAICHU: return raichu;
    case SPECIES_RAICHU_ALOLAN: return raichuAlolan;
    case SPECIES_RAICHU_MEGA_X: return raichuMegaX;
    case SPECIES_RAICHU_MEGA_Y: return raichuMegaY;
    default: return NULL;
    }
}

static bool8 IsSilvallyTintForm(u16 species)
{
    return species == SPECIES_SILVALLY_NORMAL || (species >= SPECIES_SILVALLY_FIGHTING && species <= SPECIES_SILVALLY_FAIRY);
}

static bool8 IsArceusTintForm(u16 species)
{
    return species == SPECIES_ARCEUS_NORMAL || (species >= SPECIES_ARCEUS_FIGHTING && species <= SPECIES_ARCEUS_FAIRY);
}

static const u16 *GetBattleTintLayers(u16 species)
{
    static const u16 fidough[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [8] = RGB_RED,
        [2] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN,
    };
    static const u16 dachsbun[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [2] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 kricketot[16] = {
        [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 kricketune[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
        [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 flabebe[16] = {
        [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [9] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 floette[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 florges[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [10] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 floetteEternal[16] = {
        [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [13] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 floetteMega[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED,
        [4] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 turtwig[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [7] = RGB_RED, [9] = RGB_RED,
        [10] = RGB_RED, [11] = RGB_RED,
        [4] = RGB_GREEN, [6] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 grotle[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED,
        [12] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 torterra[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [12] = RGB_RED,
        [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 sableye[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
        [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 megaSableye[16] = {
        [5] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 zygarde10[16] = {
        [2] = RGB_RED, [4] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 zygarde50[16] = {
        [2] = RGB_RED, [3] = RGB_RED,
        [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 zygardeComplete[16] = {
        [2] = RGB_RED, [3] = RGB_RED,
        [5] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 zygardeMega[16] = {
        [2] = RGB_RED, [5] = RGB_RED,
        [3] = RGB_GREEN, [4] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 miniorMeteor[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [11] = RGB_RED,
        [2] = RGB_GREEN, [3] = RGB_GREEN,
    };
    static const u16 miniorCore[16] = {
        [1] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [7] = RGB_RED, [9] = RGB_RED,
        [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [15] = RGB_RED,
        [2] = RGB_GREEN, [3] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 glameow[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [11] = RGB_RED,
        [3] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN,
    };
    static const u16 purugly[16] = {
        [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [7] = RGB_RED, [9] = RGB_RED,
        [10] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 inkay[16] = {
        [10] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [9] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 malamar[16] = {
        [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 megaMalamar[16] = {
        [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [3] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 zigzagoon[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [10] = RGB_RED,
        [3] = RGB_GREEN, [4] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 linoone[16] = {
        [2] = RGB_RED, [3] = RGB_RED, [13] = RGB_RED,
        [4] = RGB_GREEN, [5] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 zigzagoonGalarian[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [8] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 linooneGalarian[16] = {
        [5] = RGB_RED, [6] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 obstagoon[16] = {
        [5] = RGB_RED, [6] = RGB_RED,
        [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 poipole[16] = {
        [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED,
        [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 naganadel[16] = {
        [1] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [2] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 weezingGalarian[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [11] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN,
    };
    static const u16 greavard[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 houndstone[16] = {
        [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [8] = RGB_RED, [10] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [1] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN, [11] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 koffing[16] = {
        [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [3] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN,
        [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 wattrel[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [7] = RGB_GREEN, [9] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 kilowattrel[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [4] = RGB_GREEN, [5] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 aron[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [5] = RGB_RED,
        [4] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 lairon[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 aggron[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [14] = RGB_RED,
        [7] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 aggronMega[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [9] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 gastly[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 haunter[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 gengar[16] = {
        [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN,
    };
    static const u16 gengarMega[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [5] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 gengarGigantamax[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [10] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 squawkabilly[16] = {
        [4] = RGB_RED, [5] = RGB_RED, [7] = RGB_RED, // Plumage
        [1] = RGB_GREEN, [2] = RGB_GREEN, // Crest
    };
    static const u16 teddiursa[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 ursaring[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [6] = RGB_RED,
        [8] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 ursaluna[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 ursalunaBloodmoon[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [15] = RGB_RED,
        [2] = RGB_GREEN, [3] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 flutterMane[16] = {
        [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 slitherWing[16] = {
        [1] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED, [13] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 sandyShocks[16] = {
        [8] = RGB_RED, [9] = RGB_RED, [11] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 roaringMoon[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN,
    };
    static const u16 walkingWake[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [7] = RGB_RED,
        [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 gougingFire[16] = {
        [1] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [2] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN,
    };
    static const u16 ragingBolt[16] = {
        [5] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [4] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 koraidon[16] = {
        [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 ironHands[16] = {
        [2] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 ironJugulis[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [8] = RGB_RED, [10] = RGB_RED, [12] = RGB_RED, [14] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN,
    };
    static const u16 ironMoth[16] = {
        [3] = RGB_RED, [9] = RGB_RED, [15] = RGB_RED,
        [1] = RGB_GREEN, [4] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 ironThorns[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 ironValiant[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [11] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 ironLeaves[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 ironBoulder[16] = {
        [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [9] = RGB_GREEN, [11] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 ironCrown[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 miraidon[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [7] = RGB_RED, [9] = RGB_RED, [13] = RGB_RED,
        [8] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 tympole[16] = {
        [7] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 palpitoad[16] = {
        [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 seismitoad[16] = {
        [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [1] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN,
        [3] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 pancham[16] = {
        [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [11] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 ninetales[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED,
        [14] = RGB_RED,
    };
    static const u16 pidgeotto[16] = {
        [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [6] = RGB_GREEN,
        [7] = RGB_GREEN,
    };
    static const u16 pidgeot[16] = {
        [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED, [3] = RGB_GREEN,
        [4] = RGB_GREEN, [5] = RGB_GREEN,
    };
    static const u16 pidgeotMega[16] = {
        [6] = RGB_RED, [8] = RGB_RED, [10] = RGB_RED, [5] = RGB_GREEN,
        [9] = RGB_GREEN,
    };
    static const u16 primeape[16] = {
        [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 annihilape[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [4] = RGB_GREEN, [10] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN,
        [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 remoraid[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [7] = RGB_RED, [10] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN, [14] = RGB_GREEN,
    };
    // The automatic hue classifier picks out just one gray on this form.
    static const u16 castformEclipse[16] = {
        [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [6] = RGB_RED,
        [11] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
    };
    static const u16 alakazam[16] = {
        [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 clefairy[16] = {
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
        [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
    };
    static const u16 persian[16] = {
        [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 persianAlolan[16] = {
        [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [6] = RGB_RED, [7] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [8] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 golem[16] = {
        [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 lycanrocMidnight[16] = {
        [8] = RGB_RED, [10] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED,
        [2] = RGB_GREEN, [3] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 beartic[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 glaceon[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 quagsire[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 zapdos[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [5] = RGB_RED, [7] = RGB_RED,
        [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 castformRainy[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 espeon[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [13] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 castformSandy[16] = {
        [5] = RGB_RED, [7] = RGB_RED, [9] = RGB_RED, [13] = RGB_RED,
        [4] = RGB_GREEN, [6] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 clefable[16] = {
        [4] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED, [14] = RGB_RED,
        [5] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 lycanrocDusk[16] = {
        [7] = RGB_RED, [8] = RGB_RED, [10] = RGB_RED, [14] = RGB_RED,
        [2] = RGB_GREEN, [3] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 taurosCombat[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 cubone[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [10] = RGB_RED,
        [11] = RGB_RED, [12] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 marowak[16] = {
        [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED,
        [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN,
    };
    static const u16 marowakAlolan[16] = {
        [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [15] = RGB_RED,
        [5] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    // Keep the yellow inspection-frame electricity on its original secondary ramp.
    static const u16 blitzle[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [5] = RGB_RED, [10] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 zebstrika[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [8] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 castformNormal[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [12] = RGB_RED,
        [13] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 geodudeAlolan[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 reshiram[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
        [13] = RGB_GREEN,
    };
    static const u16 unown[16] = {
        [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [4] = RGB_GREEN, [5] = RGB_GREEN,
    };
    static const u16 ditto[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [7] = RGB_RED,
    };
    static const u16 bunnelby[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN,
    };
    static const u16 diggersby[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [10] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 flittle[16] = {
        [4] = RGB_RED, [5] = RGB_RED, [7] = RGB_RED,
        [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 espathra[16] = {
        [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [1] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 alakazamMega[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 rattataAlolan[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED,
        [9] = RGB_GREEN, [10] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 raticateAlolan[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 kartana[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [12] = RGB_RED,
        [13] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
        [11] = RGB_GREEN,
    };
    static const u16 bulbasaur[16] = {
        [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [15] = RGB_RED,
        [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 ivysaur[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED,
        [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 venusaur[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 venusaurMega[16] = {
        [8] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [2] = RGB_GREEN, [3] = RGB_GREEN,
    };
    static const u16 venusaurGigantamax[16] = {
        [3] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [11] = RGB_RED,
        [4] = RGB_GREEN, [10] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 piloswine[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [14] = RGB_RED,
    };
    static const u16 swinub[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
    };
    static const u16 suicune[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [13] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 ponyta[16] = {
        [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 rapidash[16] = {
        [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 charizard[16] = {
        [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [11] = RGB_GREEN,
        [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 charizardMegaY[16] = {
        [1] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [15] = RGB_RED,
        [3] = RGB_GREEN, [7] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
        [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 charmander[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [4] = RGB_GREEN, [5] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 charmeleon[16] = {
        [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN,
        [15] = RGB_GREEN,
    };
    static const u16 oricorioPomPom[16] = {
        [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 sneaselHisuian[16] = {
        [2] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [7] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 sneasler[16] = {
        [2] = RGB_RED, [4] = RGB_RED, [6] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 sneasel[16] = {
        [3] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [8] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [4] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 weavile[16] = {
        [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [15] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 pidove[16] = {
        [1] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [2] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 tranquill[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED, [13] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN,
    };
    static const u16 unfezant[16] = {
        [4] = RGB_RED, [7] = RGB_RED, [12] = RGB_RED, [14] = RGB_RED,
        [5] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 shellder[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 cloyster[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
        [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 sinistea[16] = {
        [5] = RGB_RED, [8] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [13] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 eevee[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [13] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 eeveeGigantamax[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [5] = RGB_RED, [8] = RGB_RED, [10] = RGB_RED,
        [4] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 vaporeon[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [3] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 jolteon[16] = {
        [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 flareon[16] = {
        [4] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [5] = RGB_GREEN,
    };
    static const u16 umbreon[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [7] = RGB_RED, [11] = RGB_RED,
        [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN,
    };
    static const u16 leafeon[16] = {
        [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 sylveon[16] = {
        [9] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [1] = RGB_GREEN, [4] = RGB_GREEN, [7] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 greatTusk[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 screamTail[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED,
        [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 bruteBonnet[16] = {
        [2] = RGB_RED, [4] = RGB_RED, [7] = RGB_RED, [11] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 ironTreads[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [14] = RGB_RED,
        [2] = RGB_GREEN, [3] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 ironBundle[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [14] = RGB_RED,
        [9] = RGB_GREEN, [10] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 smoochum[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [8] = RGB_RED, [11] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 jynx[16] = {
        [10] = RGB_RED, [11] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 chikorita[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 bayleef[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [11] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 meganium[16] = {
        [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 meganiumMega[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [9] = RGB_RED, [13] = RGB_RED,
        [3] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 shinx[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [4] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 luxio[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN,
    };
    static const u16 luxray[16] = {
        [4] = RGB_RED, [5] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [12] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [6] = RGB_GREEN,
    };
    static const u16 mareep[16] = {
        [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [2] = RGB_GREEN, [5] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 flaaffy[16] = {
        [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 ampharos[16] = {
        [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [7] = RGB_RED,
        [6] = RGB_GREEN, [8] = RGB_GREEN, [10] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 ampharosMega[16] = {
        [8] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [2] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN,
    };
    static const u16 polteageist[16] = {
        [3] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [8] = RGB_RED, [9] = RGB_RED, [13] = RGB_RED,
        [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 poltchageist[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [2] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 sinistcha[16] = {
        [13] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 tyrogue[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 hitmonlee[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 hitmonchan[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 hitmontop[16] = {
        [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 snover[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [13] = RGB_RED,
        [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 abomasnow[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED,
        [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 abomasnowMega[16] = {
        [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [1] = RGB_GREEN, [5] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 trapinch[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED,
    };
    static const u16 vibrava[16] = {
        [7] = RGB_RED, [8] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 flygon[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [5] = RGB_RED, [10] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [9] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 mismagius[16] = {
        [4] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN,
    };
    static const u16 aegislash[16] = {
        [2] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [1] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 crustle[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [13] = RGB_RED,
        [4] = RGB_GREEN, [6] = RGB_GREEN,
    };
    static const u16 metagross[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
        [14] = RGB_GREEN,
    };
    static const u16 floatzel[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [14] = RGB_RED,
        [9] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 absol[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 starly[16] = {
        [3] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [1] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 staravia[16] = {
        [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [4] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 staraptor[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [4] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 sealeo[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [8] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 walrein[16] = {
        [4] = RGB_RED, [7] = RGB_RED, [10] = RGB_RED,
        [3] = RGB_GREEN, [6] = RGB_GREEN,
    };
    static const u16 litleo[16] = {
        [2] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN, [6] = RGB_GREEN,
    };
    static const u16 pyroar[16] = {
        [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [15] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN,
    };
    static const u16 sandygast[16] = {
        [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 palossand[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
        [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 snorunt[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 glalie[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 glalieMega[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [2] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 froslass[16] = {
        [4] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [5] = RGB_GREEN,
    };
    static const u16 froslassMega[16] = {
        [11] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 torchic[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN,
    };
    static const u16 combusken[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 blaziken[16] = {
        [1] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [9] = RGB_RED,
        [3] = RGB_GREEN, [4] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 blaziken_mega[16] = {
        [5] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [2] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 regigigas[16] = {
        [8] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [15] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 regirock[16] = {
        [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED, [12] = RGB_RED,
        [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 regice[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED,
        [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 registeel[16] = {
        [1] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [7] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED,
        [6] = RGB_GREEN, [8] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 regieleki[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [11] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 regidrago[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [9] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [10] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 dreepy[16] = {
        [1] = RGB_RED, [4] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED, [13] = RGB_RED,
        [3] = RGB_GREEN, [5] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 drakloak[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
        [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 dragapult[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED,
        [12] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [9] = RGB_GREEN,
        [11] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 growlithe[16] = {
        [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [13] = RGB_RED, [14] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 arcanine[16] = {
        [4] = RGB_RED, [5] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED,
        [14] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 growlitheHisuian[16] = {
        [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [6] = RGB_GREEN,
    };
    static const u16 arcanineHisuian[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [4] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 pyukumuku[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 swirlix[16] = {
        [3] = RGB_RED, [4] = RGB_RED, [6] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [5] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 slurpuff[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 scorbunny[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 raboot[16] = {
        [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [4] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 cinderace[16] = {
        [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 cinderaceGigantamax[16] = {
        [4] = RGB_RED, [5] = RGB_RED, [7] = RGB_RED, [9] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 chienPao[16] = {
        [3] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [9] = RGB_RED, [11] = RGB_RED,
        [2] = RGB_GREEN, [4] = RGB_GREEN, [8] = RGB_GREEN, [10] = RGB_GREEN, [12] = RGB_GREEN,
        [13] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 sawsbuckWinter[16] = {
        [3] = RGB_RED, [7] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED,
        [12] = RGB_RED, [15] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 beedrill[16] = {
        [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [1] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 beedrill_mega[16] = {
        [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED, [15] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [5] = RGB_GREEN,
    };
    static const u16 zorua[16] = {
        [3] = RGB_RED, [4] = RGB_RED, [6] = RGB_RED, [10] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN,
    };
    static const u16 zoroark[16] = {
        [2] = RGB_RED, [3] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN,
    };
    static const u16 zorua_hisuian[16] = {
        [9] = RGB_RED, [11] = RGB_RED, [15] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 zoroark_hisuian[16] = {
        [8] = RGB_RED, [11] = RGB_RED, [14] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN, [5] = RGB_GREEN, [7] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 grubbin[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [7] = RGB_RED, [10] = RGB_RED, [13] = RGB_RED,
        [2] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 charjabug[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED,
        [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 vikavolt[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED,
        [10] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 weedle[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 dratini[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 ribombee[16] = {
        [7] = RGB_RED, [9] = RGB_RED, [11] = RGB_RED,
        [6] = RGB_GREEN, [8] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 swablu[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 altaria[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 psyduck[16] = {
        [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 krabby[16] = {
        [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 kingler[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [10] = RGB_GREEN,
        [11] = RGB_GREEN,
    };
    static const u16 abra[16] = {
        [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED,
        [14] = RGB_RED,
        [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 budew[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [12] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 cacturne[16] = {
        [3] = RGB_RED, [5] = RGB_RED, [9] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [1] = RGB_GREEN, [4] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 cacnea[16] = {
        [5] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 frillish[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [8] = RGB_RED,
        [3] = RGB_GREEN, [4] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 jellicent[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED,
        [2] = RGB_GREEN, [4] = RGB_GREEN, [9] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 nymble[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 lokix[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 sandshrew[16] = {
        [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 sandslash[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 sandshrewAlolan[16] = {
        [1] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [8] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 sandslashAlolan[16] = {
        [3] = RGB_RED, [6] = RGB_RED, [9] = RGB_RED,
        [5] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [12] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 hawlucha[16] = {
        [2] = RGB_RED, [4] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 hawluchaMega[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [8] = RGB_RED,
        [6] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 tirtouga[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [5] = RGB_RED, [9] = RGB_RED,
        [4] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 carracosta[16] = {
        [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [8] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [7] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 pawmi[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [5] = RGB_RED, [9] = RGB_RED, [11] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 pawmo[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [5] = RGB_RED, [7] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 pawmot[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [5] = RGB_RED,
        [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 helioptile[16] = {
        [6] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [13] = RGB_RED,
        [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 heliolisk[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [4] = RGB_GREEN, [5] = RGB_GREEN,
    };
    static const u16 typeNull[16] = {
        [3] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 silvally[16] = {
        [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 kabuto[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 kabutops[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [5] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 smoliv[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 dolliv[16] = {
        [2] = RGB_RED, [4] = RGB_RED, [7] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN,
    };
    static const u16 arboliva[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED,
        [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 palkia[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [7] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 palkia_origin[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [9] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 giratina_altered[16] = {
        [2] = RGB_RED, [8] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [14] = RGB_RED,
        [3] = RGB_GREEN, [5] = RGB_GREEN, [7] = RGB_GREEN, [9] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 giratina_origin[16] = {
        [2] = RGB_RED, [7] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [15] = RGB_RED,
        [6] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 dialga[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [10] = RGB_RED, [15] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 dialga_origin[16] = {
        [2] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 snivy[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [13] = RGB_RED,
        [4] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 servine[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [5] = RGB_RED,
        [3] = RGB_GREEN, [4] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 crabrawler[16] = {
        [9] = RGB_RED, [10] = RGB_RED, [13] = RGB_RED,
        [3] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 crabominable[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [5] = RGB_RED,
        [6] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 crabominable_mega[16] = {
        [7] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [6] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 petilil[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED, [12] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN,
    };
    static const u16 lilligant[16] = {
        [7] = RGB_RED, [8] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 lilligant_hisuian[16] = {
        [1] = RGB_RED, [5] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [10] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 burmy_plant_cloak[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 burmy_sandy_cloak[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [14] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 burmy_trash_cloak[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [15] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 wormadam_plant_cloak[16] = {
        [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 wormadam_sandy_cloak[16] = {
        [8] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 wormadam_trash_cloak[16] = {
        [8] = RGB_RED, [9] = RGB_RED, [11] = RGB_RED, [13] = RGB_RED,
        [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 mothim[16] = {
        [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 bagon[16] = {
        [7] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [6] = RGB_GREEN,
    };
    static const u16 shelgon[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [14] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 salamence[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 salamence_mega[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 clamperl[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [8] = RGB_RED, [10] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [9] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 huntail[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED, [10] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 gorebyss[16] = {
        [1] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [7] = RGB_RED, [12] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 meditite[16] = {
        [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 medicham[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [13] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 medicham_mega[16] = {
        [1] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [3] = RGB_GREEN, [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [14] = RGB_GREEN,
    };
    static const u16 frigibax[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED,
        [10] = RGB_GREEN, [11] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 arctibax[16] = {
        [2] = RGB_RED, [4] = RGB_RED, [6] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN, [5] = RGB_GREEN,
    };
    static const u16 baxcalibur[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [11] = RGB_RED,
        [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 baxcalibur_mega[16] = {
        [10] = RGB_RED, [11] = RGB_RED, [15] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 mime_jr[16] = {
        [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 mr_mime[16] = {
        [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN,
    };
    static const u16 mr_mime_galarian[16] = {
        [12] = RGB_RED, [13] = RGB_RED, [15] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN,
    };
    static const u16 mr_rime[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED,
        [6] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 morpeko_full_belly[16] = {
        [7] = RGB_RED, [8] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN,
    };
    static const u16 morpeko_hangry[16] = {
        [4] = RGB_RED, [5] = RGB_RED, [10] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN,
    };
    static const u16 ponyta_galarian[16] = {
        [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 rapidash_galarian[16] = {
        [6] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [5] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 togepi[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 togetic[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 togekiss[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [10] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 serperior[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [9] = RGB_RED, [11] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN,
    };
    static const u16 snom[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED,
        [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
    };
    static const u16 frosmoth[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 combee[16] = {
        [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [12] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [3] = RGB_GREEN, [4] = RGB_GREEN, [5] = RGB_GREEN,
    };
    static const u16 vespiquen[16] = {
        [6] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [4] = RGB_GREEN, [7] = RGB_GREEN,
    };
    static const u16 magikarp[16] = {
        [3] = RGB_RED, [4] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [12] = RGB_RED, [14] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 gyarados[16] = {
        [3] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED, [9] = RGB_RED,
        [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 gyaradosMega[16] = {
        [1] = RGB_RED, [4] = RGB_RED, [6] = RGB_RED,
        [3] = RGB_GREEN, [5] = RGB_GREEN, [9] = RGB_GREEN,
    };
    static const u16 rookidee[16] = {
        [3] = RGB_RED, [4] = RGB_RED, [9] = RGB_RED,
        [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 corvisquire[16] = {
        [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [14] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [6] = RGB_GREEN,
    };
    static const u16 corviknight[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED,
        [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 corviknightGigantamax[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED, [11] = RGB_RED,
        [4] = RGB_GREEN, [5] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 grookey[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED,
        [13] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 thwackey[16] = {
        [4] = RGB_RED, [5] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN, [11] = RGB_GREEN, [13] = RGB_GREEN,
    };
    static const u16 rillaboom[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED,
        [6] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 rillaboomGigantamax[16] = {
        [2] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED,
        [4] = RGB_GREEN, [7] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 solosis[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [13] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [11] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 duosion[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED, [8] = RGB_RED, [12] = RGB_RED,
        [3] = RGB_GREEN, [5] = RGB_GREEN, [6] = RGB_GREEN,
    };
    static const u16 reuniclus[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [15] = RGB_RED,
        [5] = RGB_GREEN, [6] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN, [12] = RGB_GREEN,
    };
    static const u16 hippopotas[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [8] = RGB_RED, [9] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN,
    };
    static const u16 hippowdon[16] = {
        [5] = RGB_RED, [6] = RGB_RED, [13] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [14] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 elekid[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [10] = RGB_RED,
        [9] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 electabuzz[16] = {
        [1] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [15] = RGB_GREEN,
    };
    static const u16 electivire[16] = {
        [6] = RGB_RED, [7] = RGB_RED, [9] = RGB_RED, [10] = RGB_RED,
        [5] = RGB_GREEN, [8] = RGB_GREEN,
    };
    static const u16 poliwhirl[16] = {
        [10] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [8] = RGB_GREEN,
        [9] = RGB_GREEN,
    };
    static const u16 poliwrath[16] = {
        [7] = RGB_RED, [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [1] = RGB_GREEN, [2] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [8] = RGB_GREEN,
        [9] = RGB_GREEN,
    };
    static const u16 kakuna[16] = {
        [2] = RGB_RED, [3] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [7] = RGB_RED,
        [10] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 vulpix[16] = {
        [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 pidgey[16] = {
        [11] = RGB_RED, [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
    };
    static const u16 mankey[16] = {
        [12] = RGB_RED, [13] = RGB_RED, [14] = RGB_RED, [15] = RGB_RED,
        [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN, [11] = RGB_GREEN,
    };
    static const u16 octillery[16] = {
        [2] = RGB_RED, [5] = RGB_RED, [6] = RGB_RED, [8] = RGB_RED,
        [1] = RGB_GREEN, [3] = RGB_GREEN, [4] = RGB_GREEN, [11] = RGB_GREEN,
    };
    if (species >= SPECIES_UNOWN_B && species <= SPECIES_UNOWN_QMARK)
        return unown;

    if (species == SPECIES_SINISTEA_PHONY || species == SPECIES_SINISTEA_ANTIQUE)
        return sinistea;
    if (species == SPECIES_EEVEE)
        return eevee;
    if (species == SPECIES_EEVEE_GIGANTAMAX)
        return eeveeGigantamax;
    if (species == SPECIES_VAPOREON)
        return vaporeon;
    if (species == SPECIES_JOLTEON)
        return jolteon;
    if (species == SPECIES_FLAREON)
        return flareon;
    if (species == SPECIES_UMBREON)
        return umbreon;
    if (species == SPECIES_LEAFEON)
        return leafeon;
    if (species == SPECIES_SYLVEON)
        return sylveon;
    if (species == SPECIES_SMOOCHUM)
        return smoochum;
    if (species == SPECIES_JYNX)
        return jynx;
    if (species == SPECIES_CHIKORITA)
        return chikorita;
    if (species == SPECIES_BAYLEEF)
        return bayleef;
    if (species == SPECIES_MEGANIUM)
        return meganium;
    if (species == SPECIES_MEGANIUM_MEGA)
        return meganiumMega;
    if (species == SPECIES_SHINX)
        return shinx;
    if (species == SPECIES_LUXIO)
        return luxio;
    if (species == SPECIES_LUXRAY)
        return luxray;
    if (species == SPECIES_MAREEP)
        return mareep;
    if (species == SPECIES_FLAAFFY)
        return flaaffy;
    if (species == SPECIES_AMPHAROS)
        return ampharos;
    if (species == SPECIES_AMPHAROS_MEGA)
        return ampharosMega;
    if (species == SPECIES_POLTEAGEIST_PHONY || species == SPECIES_POLTEAGEIST_ANTIQUE)
        return polteageist;
    if (species == SPECIES_POLTCHAGEIST_COUNTERFEIT || species == SPECIES_POLTCHAGEIST_ARTISAN)
        return poltchageist;
    if (species == SPECIES_SINISTCHA_UNREMARKABLE || species == SPECIES_SINISTCHA_MASTERPIECE)
        return sinistcha;
    if (species == SPECIES_TYROGUE)
        return tyrogue;
    if (species == SPECIES_HITMONLEE)
        return hitmonlee;
    if (species == SPECIES_HITMONCHAN)
        return hitmonchan;
    if (species == SPECIES_HITMONTOP)
        return hitmontop;
    if (species == SPECIES_SNOVER)
        return snover;
    if (species == SPECIES_ABOMASNOW)
        return abomasnow;
    if (species == SPECIES_ABOMASNOW_MEGA)
        return abomasnowMega;
    if (species == SPECIES_SHELLDER)
        return shellder;
    if (species == SPECIES_CLOYSTER)
        return cloyster;
    if (species == SPECIES_PIDOVE)
        return pidove;
    if (species == SPECIES_TRANQUILL)
        return tranquill;
    if (species == SPECIES_UNFEZANT)
        return unfezant;
    if (species == SPECIES_SNEASEL_HISUIAN)
        return sneaselHisuian;
    if (species == SPECIES_SNEASLER)
        return sneasler;
    if (species == SPECIES_SNEASEL)
        return sneasel;
    if (species == SPECIES_WEAVILE)
        return weavile;
    static const u16 arceus[16] = {
        [1] = RGB_RED, [2] = RGB_RED, [4] = RGB_RED, [5] = RGB_RED, [15] = RGB_RED,
        [6] = RGB_GREEN, [7] = RGB_GREEN, [8] = RGB_GREEN, [9] = RGB_GREEN, [10] = RGB_GREEN,
        [11] = RGB_GREEN, [12] = RGB_GREEN, [13] = RGB_GREEN, [14] = RGB_GREEN,
    };
    if (IsSilvallyTintForm(species))
        return silvally;
    if (IsArceusTintForm(species))
        return arceus;

    switch (species)
    {
    case SPECIES_DREEPY: return dreepy;
    case SPECIES_DRAKLOAK: return drakloak;
    case SPECIES_DRAGAPULT: return dragapult;
    case SPECIES_GROWLITHE: return growlithe;
    case SPECIES_ARCANINE: return arcanine;
    case SPECIES_GROWLITHE_HISUIAN: return growlitheHisuian;
    case SPECIES_ARCANINE_HISUIAN: return arcanineHisuian;
    case SPECIES_PYUKUMUKU: return pyukumuku;
    case SPECIES_SWIRLIX: return swirlix;
    case SPECIES_SLURPUFF: return slurpuff;
    case SPECIES_SCORBUNNY: return scorbunny;
    case SPECIES_RABOOT: return raboot;
    case SPECIES_CINDERACE: return cinderace;
    case SPECIES_CINDERACE_GIGANTAMAX: return cinderaceGigantamax;
    case SPECIES_CHIEN_PAO: return chienPao;
    case SPECIES_SAWSBUCK_WINTER: return sawsbuckWinter;
    case SPECIES_BEEDRILL: return beedrill;
    case SPECIES_BEEDRILL_MEGA: return beedrill_mega;
    case SPECIES_ZORUA: return zorua;
    case SPECIES_ZOROARK: return zoroark;
    case SPECIES_ZORUA_HISUIAN: return zorua_hisuian;
    case SPECIES_ZOROARK_HISUIAN: return zoroark_hisuian;
    case SPECIES_GRUBBIN: return grubbin;
    case SPECIES_CHARJABUG: return charjabug;
    case SPECIES_VIKAVOLT: return vikavolt;
    case SPECIES_WEEDLE: return weedle;
    case SPECIES_DRATINI: return dratini;
    case SPECIES_RIBOMBEE: return ribombee;
    case SPECIES_SWABLU: return swablu;
    case SPECIES_ALTARIA: return altaria;
    case SPECIES_PSYDUCK: return psyduck;
    case SPECIES_KRABBY: return krabby;
    case SPECIES_KINGLER: return kingler;
    case SPECIES_ABRA: return abra;
    case SPECIES_BUDEW: return budew;
    case SPECIES_CACNEA: return cacnea;
    case SPECIES_CACTURNE: return cacturne;
    case SPECIES_FRILLISH: return frillish;
    case SPECIES_JELLICENT: return jellicent;
    case SPECIES_NYMBLE: return nymble;
    case SPECIES_LOKIX: return lokix;
    case SPECIES_SANDSHREW: return sandshrew;
    case SPECIES_SANDSLASH: return sandslash;
    case SPECIES_SANDSHREW_ALOLAN: return sandshrewAlolan;
    case SPECIES_SANDSLASH_ALOLAN: return sandslashAlolan;
    case SPECIES_HAWLUCHA: return hawlucha;
    case SPECIES_HAWLUCHA_MEGA: return hawluchaMega;
    case SPECIES_TIRTOUGA: return tirtouga;
    case SPECIES_CARRACOSTA: return carracosta;
    case SPECIES_PAWMI: return pawmi;
    case SPECIES_PAWMO: return pawmo;
    case SPECIES_PAWMOT: return pawmot;
    case SPECIES_HELIOPTILE: return helioptile;
    case SPECIES_HELIOLISK: return heliolisk;
    case SPECIES_TYPE_NULL: return typeNull;
    case SPECIES_KABUTO: return kabuto;
    case SPECIES_KABUTOPS: return kabutops;
    case SPECIES_SMOLIV: return smoliv;
    case SPECIES_DOLLIV: return dolliv;
    case SPECIES_ARBOLIVA: return arboliva;
    case SPECIES_PALKIA: return palkia;
    case SPECIES_PALKIA_ORIGIN: return palkia_origin;
    case SPECIES_GIRATINA_ALTERED: return giratina_altered;
    case SPECIES_GIRATINA_ORIGIN: return giratina_origin;
    case SPECIES_DIALGA: return dialga;
    case SPECIES_DIALGA_ORIGIN: return dialga_origin;
    case SPECIES_SNIVY: return snivy;
    case SPECIES_SERVINE: return servine;
    case SPECIES_CRABRAWLER: return crabrawler;
    case SPECIES_CRABOMINABLE: return crabominable;
    case SPECIES_CRABOMINABLE_MEGA: return crabominable_mega;
    case SPECIES_PETILIL: return petilil;
    case SPECIES_LILLIGANT: return lilligant;
    case SPECIES_LILLIGANT_HISUIAN: return lilligant_hisuian;
    case SPECIES_BURMY_PLANT_CLOAK: return burmy_plant_cloak;
    case SPECIES_BURMY_SANDY_CLOAK: return burmy_sandy_cloak;
    case SPECIES_BURMY_TRASH_CLOAK: return burmy_trash_cloak;
    case SPECIES_WORMADAM_PLANT_CLOAK: return wormadam_plant_cloak;
    case SPECIES_WORMADAM_SANDY_CLOAK: return wormadam_sandy_cloak;
    case SPECIES_WORMADAM_TRASH_CLOAK: return wormadam_trash_cloak;
    case SPECIES_MOTHIM: return mothim;
    case SPECIES_BAGON: return bagon;
    case SPECIES_SHELGON: return shelgon;
    case SPECIES_SALAMENCE: return salamence;
    case SPECIES_SALAMENCE_MEGA: return salamence_mega;
    case SPECIES_CLAMPERL: return clamperl;
    case SPECIES_HUNTAIL: return huntail;
    case SPECIES_GOREBYSS: return gorebyss;
    case SPECIES_MEDITITE: return meditite;
    case SPECIES_MEDICHAM: return medicham;
    case SPECIES_MEDICHAM_MEGA: return medicham_mega;
    case SPECIES_FRIGIBAX: return frigibax;
    case SPECIES_ARCTIBAX: return arctibax;
    case SPECIES_BAXCALIBUR: return baxcalibur;
    case SPECIES_BAXCALIBUR_MEGA: return baxcalibur_mega;
    case SPECIES_MIME_JR: return mime_jr;
    case SPECIES_MR_MIME: return mr_mime;
    case SPECIES_MR_MIME_GALARIAN: return mr_mime_galarian;
    case SPECIES_MR_RIME: return mr_rime;
    case SPECIES_MORPEKO_FULL_BELLY: return morpeko_full_belly;
    case SPECIES_MORPEKO_HANGRY: return morpeko_hangry;
    case SPECIES_PONYTA_GALARIAN: return ponyta_galarian;
    case SPECIES_RAPIDASH_GALARIAN: return rapidash_galarian;
    case SPECIES_TOGEPI: return togepi;
    case SPECIES_TOGETIC: return togetic;
    case SPECIES_TOGEKISS: return togekiss;
    case SPECIES_SERPERIOR: return serperior;
    case SPECIES_SNOM: return snom;
    case SPECIES_FROSMOTH: return frosmoth;
    case SPECIES_COMBEE: return combee;
    case SPECIES_VESPIQUEN: return vespiquen;
    case SPECIES_MAGIKARP: return magikarp;
    case SPECIES_GYARADOS: return gyarados;
    case SPECIES_GYARADOS_MEGA: return gyaradosMega;
    case SPECIES_ROOKIDEE: return rookidee;
    case SPECIES_CORVISQUIRE: return corvisquire;
    case SPECIES_CORVIKNIGHT: return corviknight;
    case SPECIES_CORVIKNIGHT_GIGANTAMAX: return corviknightGigantamax;
    case SPECIES_GROOKEY: return grookey;
    case SPECIES_THWACKEY: return thwackey;
    case SPECIES_RILLABOOM: return rillaboom;
    case SPECIES_RILLABOOM_GIGANTAMAX: return rillaboomGigantamax;
    case SPECIES_SOLOSIS: return solosis;
    case SPECIES_DUOSION: return duosion;
    case SPECIES_REUNICLUS: return reuniclus;
    case SPECIES_HIPPOPOTAS: return hippopotas;
    case SPECIES_HIPPOWDON: return hippowdon;
    case SPECIES_ELEKID: return elekid;
    case SPECIES_ELECTABUZZ: return electabuzz;
    case SPECIES_ELECTIVIRE: return electivire;
    case SPECIES_POLIWHIRL: return poliwhirl;
    case SPECIES_POLIWRATH: return poliwrath;
    case SPECIES_KAKUNA: return kakuna;
    case SPECIES_NINETALES: return ninetales;
    case SPECIES_PIDGEOTTO: return pidgeotto;
    case SPECIES_PIDGEOT: return pidgeot;
    case SPECIES_PIDGEOT_MEGA: return pidgeotMega;
    case SPECIES_PRIMEAPE: return primeape;
    case SPECIES_ANNIHILAPE: return annihilape;
    case SPECIES_FLUTTER_MANE: return flutterMane;
    case SPECIES_SLITHER_WING: return slitherWing;
    case SPECIES_SANDY_SHOCKS: return sandyShocks;
    case SPECIES_ROARING_MOON: return roaringMoon;
    case SPECIES_WALKING_WAKE: return walkingWake;
    case SPECIES_GOUGING_FIRE: return gougingFire;
    case SPECIES_RAGING_BOLT: return ragingBolt;
    case SPECIES_KORAIDON: return koraidon;
    case SPECIES_IRON_HANDS: return ironHands;
    case SPECIES_IRON_JUGULIS: return ironJugulis;
    case SPECIES_IRON_MOTH: return ironMoth;
    case SPECIES_IRON_THORNS: return ironThorns;
    case SPECIES_IRON_VALIANT: return ironValiant;
    case SPECIES_IRON_LEAVES: return ironLeaves;
    case SPECIES_IRON_BOULDER: return ironBoulder;
    case SPECIES_IRON_CROWN: return ironCrown;
    case SPECIES_MIRAIDON: return miraidon;
    case SPECIES_TEDDIURSA: return teddiursa;
    case SPECIES_URSARING: return ursaring;
    case SPECIES_URSALUNA: return ursaluna;
    case SPECIES_URSALUNA_BLOODMOON: return ursalunaBloodmoon;
    case SPECIES_SQUAWKABILLY_GREEN_PLUMAGE:
    case SPECIES_SQUAWKABILLY_BLUE_PLUMAGE:
    case SPECIES_SQUAWKABILLY_YELLOW_PLUMAGE:
    case SPECIES_SQUAWKABILLY_WHITE_PLUMAGE:
        return squawkabilly;
    case SPECIES_GREAVARD: return greavard;
    case SPECIES_HOUNDSTONE: return houndstone;
    case SPECIES_POIPOLE: return poipole;
    case SPECIES_NAGANADEL: return naganadel;
    case SPECIES_WEEZING_GALARIAN: return weezingGalarian;
    case SPECIES_FIDOUGH: return fidough;
    case SPECIES_DACHSBUN: return dachsbun;
    case SPECIES_KRICKETOT: return kricketot;
    case SPECIES_KRICKETUNE: return kricketune;
    case SPECIES_FLABEBE_RED_FLOWER:
    case SPECIES_FLABEBE_YELLOW_FLOWER:
    case SPECIES_FLABEBE_ORANGE_FLOWER:
    case SPECIES_FLABEBE_BLUE_FLOWER:
    case SPECIES_FLABEBE_WHITE_FLOWER: return flabebe;
    case SPECIES_FLOETTE_RED_FLOWER:
    case SPECIES_FLOETTE_YELLOW_FLOWER:
    case SPECIES_FLOETTE_ORANGE_FLOWER:
    case SPECIES_FLOETTE_BLUE_FLOWER:
    case SPECIES_FLOETTE_WHITE_FLOWER: return floette;
    case SPECIES_FLORGES_RED_FLOWER:
    case SPECIES_FLORGES_YELLOW_FLOWER:
    case SPECIES_FLORGES_ORANGE_FLOWER:
    case SPECIES_FLORGES_BLUE_FLOWER:
    case SPECIES_FLORGES_WHITE_FLOWER: return florges;
    case SPECIES_FLOETTE_ETERNAL_FLOWER: return floetteEternal;
    case SPECIES_FLOETTE_MEGA: return floetteMega;
    case SPECIES_TURTWIG: return turtwig;
    case SPECIES_GROTLE: return grotle;
    case SPECIES_TORTERRA: return torterra;
    case SPECIES_SABLEYE: return sableye;
    case SPECIES_SABLEYE_MEGA: return megaSableye;
    case SPECIES_ZYGARDE_10_AURA_BREAK:
    case SPECIES_ZYGARDE_10_POWER_CONSTRUCT: return zygarde10;
    case SPECIES_ZYGARDE_50_AURA_BREAK:
    case SPECIES_ZYGARDE_50_POWER_CONSTRUCT: return zygarde50;
    case SPECIES_ZYGARDE_COMPLETE: return zygardeComplete;
    case SPECIES_ZYGARDE_MEGA: return zygardeMega;
    case SPECIES_MINIOR_METEOR_RED:
    case SPECIES_MINIOR_METEOR_ORANGE:
    case SPECIES_MINIOR_METEOR_YELLOW:
    case SPECIES_MINIOR_METEOR_GREEN:
    case SPECIES_MINIOR_METEOR_BLUE:
    case SPECIES_MINIOR_METEOR_INDIGO:
    case SPECIES_MINIOR_METEOR_VIOLET: return miniorMeteor;
    case SPECIES_MINIOR_CORE_RED:
    case SPECIES_MINIOR_CORE_ORANGE:
    case SPECIES_MINIOR_CORE_YELLOW:
    case SPECIES_MINIOR_CORE_GREEN:
    case SPECIES_MINIOR_CORE_BLUE:
    case SPECIES_MINIOR_CORE_INDIGO:
    case SPECIES_MINIOR_CORE_VIOLET: return miniorCore;
    case SPECIES_GLAMEOW: return glameow;
    case SPECIES_PURUGLY: return purugly;
    case SPECIES_INKAY: return inkay;
    case SPECIES_MALAMAR: return malamar;
    case SPECIES_MALAMAR_MEGA: return megaMalamar;
    case SPECIES_ZIGZAGOON: return zigzagoon;
    case SPECIES_LINOONE: return linoone;
    case SPECIES_ZIGZAGOON_GALARIAN: return zigzagoonGalarian;
    case SPECIES_LINOONE_GALARIAN: return linooneGalarian;
    case SPECIES_OBSTAGOON: return obstagoon;
    case SPECIES_KOFFING: return koffing;
    case SPECIES_WATTREL: return wattrel;
    case SPECIES_KILOWATTREL: return kilowattrel;
    case SPECIES_ARON: return aron;
    case SPECIES_LAIRON: return lairon;
    case SPECIES_AGGRON: return aggron;
    case SPECIES_AGGRON_MEGA: return aggronMega;
    case SPECIES_GASTLY: return gastly;
    case SPECIES_HAUNTER: return haunter;
    case SPECIES_GENGAR: return gengar;
    case SPECIES_GENGAR_MEGA: return gengarMega;
    case SPECIES_GENGAR_GIGANTAMAX: return gengarGigantamax;
    case SPECIES_GREAT_TUSK: return greatTusk;
    case SPECIES_SCREAM_TAIL: return screamTail;
    case SPECIES_BRUTE_BONNET: return bruteBonnet;
    case SPECIES_IRON_TREADS: return ironTreads;
    case SPECIES_IRON_BUNDLE: return ironBundle;
    case SPECIES_REMORAID: return remoraid;
    case SPECIES_CASTFORM_ECLIPSE: return castformEclipse;
    case SPECIES_ALAKAZAM: return alakazam;
    case SPECIES_CLEFAIRY: return clefairy;
    case SPECIES_TYMPOLE: return tympole;
    case SPECIES_PALPITOAD: return palpitoad;
    case SPECIES_SEISMITOAD: return seismitoad;
    case SPECIES_PANCHAM: return pancham;
    case SPECIES_PERSIAN: return persian;
    case SPECIES_PERSIAN_ALOLAN: return persianAlolan;
    case SPECIES_GOLEM: return golem;
    case SPECIES_LYCANROC_MIDNIGHT: return lycanrocMidnight;
    case SPECIES_BEARTIC: return beartic;
    case SPECIES_GLACEON: return glaceon;
    case SPECIES_QUAGSIRE: return quagsire;
    case SPECIES_ZAPDOS: return zapdos;
    case SPECIES_CASTFORM_RAINY: return castformRainy;
    case SPECIES_ESPEON: return espeon;
    case SPECIES_CASTFORM_SANDY: return castformSandy;
    case SPECIES_CLEFABLE: return clefable;
    case SPECIES_LYCANROC_DUSK: return lycanrocDusk;
    case SPECIES_TAUROS_PALDEAN_COMBAT_BREED: return taurosCombat;
    case SPECIES_CUBONE: return cubone;
    case SPECIES_MAROWAK: return marowak;
    case SPECIES_MAROWAK_ALOLAN: return marowakAlolan;
    case SPECIES_BLITZLE: return blitzle;
    case SPECIES_ZEBSTRIKA: return zebstrika;
    case SPECIES_CASTFORM_NORMAL: return castformNormal;
    case SPECIES_GEODUDE_ALOLAN: return geodudeAlolan;
    case SPECIES_RESHIRAM: return reshiram;
    case SPECIES_UNOWN: return unown;
    case SPECIES_DITTO: return ditto;
    case SPECIES_BUNNELBY: return bunnelby;
    case SPECIES_DIGGERSBY: return diggersby;
    case SPECIES_FLITTLE: return flittle;
    case SPECIES_ESPATHRA: return espathra;
    case SPECIES_ALAKAZAM_MEGA: return alakazamMega;
    case SPECIES_RATTATA_ALOLAN: return rattataAlolan;
    case SPECIES_RATICATE_ALOLAN: return raticateAlolan;
    case SPECIES_KARTANA: return kartana;
    case SPECIES_BULBASAUR: return bulbasaur;
    case SPECIES_IVYSAUR: return ivysaur;
    case SPECIES_VENUSAUR: return venusaur;
    case SPECIES_VENUSAUR_MEGA: return venusaurMega;
    case SPECIES_VENUSAUR_GIGANTAMAX: return venusaurGigantamax;
    case SPECIES_PILOSWINE: return piloswine;
    case SPECIES_SWINUB: return swinub;
    case SPECIES_SUICUNE: return suicune;
    case SPECIES_PONYTA: return ponyta;
    case SPECIES_RAPIDASH: return rapidash;
    case SPECIES_CHARIZARD: return charizard;
    case SPECIES_CHARIZARD_MEGA_Y: return charizardMegaY;
    case SPECIES_CHARMANDER: return charmander;
    case SPECIES_CHARMELEON: return charmeleon;
    case SPECIES_ORICORIO_POM_POM: return oricorioPomPom;
    case SPECIES_TRAPINCH: return trapinch;
    case SPECIES_VIBRAVA: return vibrava;
    case SPECIES_FLYGON: return flygon;
    case SPECIES_MISMAGIUS: return mismagius;
    case SPECIES_AEGISLASH_SHIELD:
    case SPECIES_AEGISLASH_BLADE: return aegislash;
    case SPECIES_CRUSTLE: return crustle;
    case SPECIES_METAGROSS: return metagross;
    case SPECIES_FLOATZEL: return floatzel;
    case SPECIES_VULPIX: return vulpix;
    case SPECIES_PIDGEY: return pidgey;
    case SPECIES_MANKEY: return mankey;
    case SPECIES_OCTILLERY: return octillery;
    case SPECIES_TORCHIC: return torchic;
    case SPECIES_COMBUSKEN: return combusken;
    case SPECIES_REGIGIGAS: return regigigas;
    case SPECIES_REGIROCK: return regirock;
    case SPECIES_REGICE: return regice;
    case SPECIES_REGISTEEL: return registeel;
    case SPECIES_REGIELEKI: return regieleki;
    case SPECIES_REGIDRAGO: return regidrago;
    case SPECIES_BLAZIKEN_MEGA: return blaziken_mega;
    case SPECIES_BLAZIKEN: return blaziken;
    case SPECIES_SNORUNT: return snorunt;
    case SPECIES_GLALIE: return glalie;
    case SPECIES_GLALIE_MEGA: return glalieMega;
    case SPECIES_FROSLASS: return froslass;
    case SPECIES_FROSLASS_MEGA: return froslassMega;
    case SPECIES_SEALEO: return sealeo;
    case SPECIES_WALREIN: return walrein;
    case SPECIES_SANDYGAST: return sandygast;
    case SPECIES_PALOSSAND: return palossand;
    case SPECIES_LITLEO: return litleo;
    case SPECIES_PYROAR: return pyroar;
    case SPECIES_ABSOL: return absol;
    case SPECIES_STARLY: return starly;
    case SPECIES_STARAVIA: return staravia;
    case SPECIES_STARAPTOR: return staraptor;
    default: return GetPichuFamilyTintLayers(species);
    }
}
