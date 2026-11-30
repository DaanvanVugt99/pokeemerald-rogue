#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Paldea starters: Quickstep boosts only different-type attacks on the following turn")
{
    u16 followup;
    PARAMETRIZE { followup = MOVE_WING_ATTACK; }
    PARAMETRIZE { followup = MOVE_WATER_GUN; }
    PARAMETRIZE { followup = MOVE_GROWL; }
    GIVEN {
        PLAYER(SPECIES_QUAXLY) { Speed(10); Moves(MOVE_WATER_GUN, MOVE_WING_ATTACK, MOVE_GROWL); }
        OPPONENT(SPECIES_LOTAD) { Speed(100); MaxHP(1000); HP(1000); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_WATER_GUN); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, followup); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_WING_ATTACK); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WATER_GUN, player);
        ABILITY_POPUP(player, ABILITY_QUICKSTEP);
        if (followup == MOVE_WING_ATTACK) {
            ANIMATION(ANIM_TYPE_MOVE, followup, player);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        } else {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
            ANIMATION(ANIM_TYPE_MOVE, followup, player);
        }
        if (followup == MOVE_WATER_GUN) {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_WING_ATTACK, player);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        } else {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_WING_ATTACK, player);
        }
    }
}
