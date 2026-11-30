#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Rain Check lands on the replacement two turns later")
{
    GIVEN {
        PLAYER(SPECIES_SIMIPOUR);
        PLAYER(SPECIES_PELIPPER);
        OPPONENT(SPECIES_SNORLAX) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_TORKOAL) { Ability(ABILITY_SHELL_ARMOR); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_RAIN_CHECK); }
        TURN { SWITCH(opponent, 1); SWITCH(player, 1); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_RAIN_CHECK, player);
        MESSAGE("A downpour looms over Foe Snorlax!");
        NONE_OF { HP_BAR(opponent); }
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        MESSAGE("Foe Torkoal took the Rain Check attack!");
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_RAIN_CHECK_HIT, player);
        HP_BAR(opponent);
        MESSAGE("It's super effective!");
    }
}

SINGLE_BATTLE_TEST("Rain Check shares its target slot with other delayed attacks")
{
    u32 followup;
    PARAMETRIZE { followup = MOVE_RAIN_CHECK; }
    PARAMETRIZE { followup = MOVE_FUTURE_SIGHT; }
    GIVEN {
        PLAYER(SPECIES_PELIPPER);
        OPPONENT(SPECIES_SNORLAX) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_RAIN_CHECK); }
        TURN { MOVE(player, followup); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_RAIN_CHECK, player);
        MESSAGE("But it failed!");
    } THEN {
        EXPECT_EQ(gWishFutureKnock.futureSightMove[GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT)], MOVE_RAIN_CHECK);
    }
}

SINGLE_BATTLE_TEST("Rain Check can be absorbed by a Water Absorb switch-in")
{
    GIVEN {
        PLAYER(SPECIES_SIMIPOUR) { MovesWithPP({MOVE_RAIN_CHECK, 10}, {MOVE_CELEBRATE, 10}); }
        OPPONENT(SPECIES_SNORLAX) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_VAPOREON) { Ability(ABILITY_WATER_ABSORB); HP(50); MaxHP(100); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_RAIN_CHECK); }
        TURN { MOVE(player, MOVE_CELEBRATE); SWITCH(opponent, 1); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        MESSAGE("Foe Vaporeon took the Rain Check attack!");
        ABILITY_POPUP(opponent, ABILITY_WATER_ABSORB);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(opponent->hp, 75);
        EXPECT_EQ(player->pp[0], 9);
        EXPECT_EQ(player->pp[1], 8);
    }
}
