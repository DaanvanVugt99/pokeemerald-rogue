#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Calamity Cut senses unused super-effective attacks and respects crit immunity")
{
    u32 coverage, ability;
    PARAMETRIZE { coverage = MOVE_CLOSE_COMBAT; ability = ABILITY_KEEN_EYE; }
    PARAMETRIZE { coverage = MOVE_TACKLE; ability = ABILITY_KEEN_EYE; }
    PARAMETRIZE { coverage = MOVE_CHARM; ability = ABILITY_KEEN_EYE; }
    PARAMETRIZE { coverage = MOVE_CLOSE_COMBAT; ability = ABILITY_BATTLE_ARMOR; }
    GIVEN {
        PLAYER(SPECIES_ABSOL);
        OPPONENT(SPECIES_SKARMORY) { Ability(ability); Moves(MOVE_CELEBRATE, coverage); }
    } WHEN {
        TURN { MOVE(player, MOVE_BAD_OMEN, WITH_RNG(RNG_CRITICAL_HIT, FALSE)); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BAD_OMEN, player);
        if (coverage == MOVE_CLOSE_COMBAT && ability != ABILITY_BATTLE_ARMOR) {
            MESSAGE("A critical hit!");
        } else {
            NONE_OF { MESSAGE("A critical hit!"); }
        }
    }
}
