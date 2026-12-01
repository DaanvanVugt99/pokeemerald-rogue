#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Ice Body prevents damage from hail")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_GLALIE) { Ability(ABILITY_ICE_BODY); }
    } WHEN {
        TURN { MOVE(player, MOVE_HAIL); MOVE(opponent, MOVE_SKILL_SWAP); }
    } SCENE {
        NONE_OF { HP_BAR(player); }
    }
}

SINGLE_BATTLE_TEST("Ice Body recovers 1/16th of Max HP in hail or snow")
{
    u16 weatherMove;
    PARAMETRIZE { weatherMove = MOVE_HAIL; }
    PARAMETRIZE { weatherMove = MOVE_SNOWSCAPE; }
    GIVEN {
        PLAYER(SPECIES_GLALIE) { Ability(ABILITY_ICE_BODY); HP(1); MaxHP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, weatherMove); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ICE_BODY);
        MESSAGE("Glalie's Ice Body healed it a little bit!");
        HP_BAR(player, damage: -(100 / 16));
    }
}

SINGLE_BATTLE_TEST("Ice Body has a 10% chance to freeze a contact attacker in clear weather")
{
    PASSES_RANDOMLY(1, 10, RNG_ICE_BODY);
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_GLALIE) { Ability(ABILITY_ICE_BODY); }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_ICE_BODY);
        STATUS_ICON(player, freeze: TRUE);
    }
}

SINGLE_BATTLE_TEST("Ice Body cannot freeze a non-contact attacker or an Ice type")
{
    u16 species, move;
    PARAMETRIZE { species = SPECIES_WOBBUFFET; move = MOVE_SWIFT; }
    PARAMETRIZE { species = SPECIES_GLALIE; move = MOVE_TACKLE; }
    GIVEN {
        PLAYER(species);
        OPPONENT(SPECIES_GLALIE) { Ability(ABILITY_ICE_BODY); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        NONE_OF {
            ABILITY_POPUP(opponent, ABILITY_ICE_BODY);
            STATUS_ICON(player, freeze: TRUE);
        }
    }
}
