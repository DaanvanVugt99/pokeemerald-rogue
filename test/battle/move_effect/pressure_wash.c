#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Pressure Wash clears the target's hazards on a knockout")
{
    GIVEN {
        PLAYER(SPECIES_BLASTOISE) { Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); Speed(1); }
        OPPONENT(SPECIES_WYNAUT) { Speed(2); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPIKES); MOVE(opponent, MOVE_SPIKES); }
        TURN { MOVE(player, MOVE_PRESSURE_WASH); SEND_OUT(opponent, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PRESSURE_WASH, player);
        HP_BAR(opponent);
        MESSAGE("The jet washed hazards away from the opposing side!");
        NONE_OF { HP_BAR(opponent); }
    } THEN {
        EXPECT_EQ(gSideTimers[B_SIDE_OPPONENT].spikesAmount, 0);
        EXPECT_EQ(gSideTimers[B_SIDE_PLAYER].spikesAmount, 1);
    }
}

SINGLE_BATTLE_TEST("Pressure Wash leaves hazards in place when blocked")
{
    GIVEN {
        PLAYER(SPECIES_OCTILLERY);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SPIKES); }
        TURN { MOVE(player, MOVE_PRESSURE_WASH); MOVE(opponent, MOVE_PROTECT); }
    } THEN {
        EXPECT_EQ(gSideTimers[B_SIDE_OPPONENT].spikesAmount, 1);
    }
}

DOUBLE_BATTLE_TEST("Pressure Wash can clear allied hazards by hitting its partner")
{
    GIVEN {
        PLAYER(SPECIES_CLAWITZER);
        PLAYER(SPECIES_BLASTOISE);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_STEALTH_ROCK); MOVE(playerRight, MOVE_SPIKES); }
        TURN { MOVE(playerLeft, MOVE_PRESSURE_WASH, target: playerRight); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PRESSURE_WASH, playerLeft);
        HP_BAR(playerRight);
        MESSAGE("The jet washed hazards away from your side!");
    } THEN {
        EXPECT(!(gSideStatuses[B_SIDE_PLAYER] & SIDE_STATUS_STEALTH_ROCK));
        EXPECT_EQ(gSideTimers[B_SIDE_OPPONENT].spikesAmount, 1);
    }
}
