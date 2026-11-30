#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Totality makes only Blood Moon Dark-type during Eclipse")
{
    bool32 eclipse;
    u32 move;
    PARAMETRIZE { eclipse = FALSE; move = MOVE_BLOOD_MOON; }
    PARAMETRIZE { eclipse = TRUE; move = MOVE_BLOOD_MOON; }
    PARAMETRIZE { eclipse = TRUE; move = MOVE_HYPER_VOICE; }
    GIVEN {
        PLAYER(SPECIES_URSALUNA_BLOODMOON) { Ability(ABILITY_MINDS_EYE); UniqueAbility(ABILITY_TOTALITY); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(500); MaxHP(500); }
    } WHEN {
        if (eclipse)
            TURN { MOVE(opponent, MOVE_ECLIPSE); }
        TURN { MOVE(player, move); }
    } SCENE {
        HP_BAR(opponent);
        if (eclipse && move == MOVE_BLOOD_MOON)
            MESSAGE("It's super effective!");
        else
            NOT MESSAGE("It's super effective!");
    }
}
