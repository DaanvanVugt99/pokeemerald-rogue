#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(gBattleMoves[MOVE_DREDGE].type == TYPE_GROUND);
    ASSUME(gBattleMoves[MOVE_DREDGE].split == SPLIT_PHYSICAL);
    ASSUME(gBattleMoves[MOVE_DREDGE].power == 45);
}

SINGLE_BATTLE_TEST("Dredge lets Cradily gather sediment and use Spit Up")
{
    GIVEN {
        PLAYER(SPECIES_CRADILY);
        OPPONENT(SPECIES_SNORLAX) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_DREDGE); }
        TURN { MOVE(player, MOVE_SPIT_UP); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DREDGE, player);
        HP_BAR(opponent);
        MESSAGE("Cradily stockpiled 1!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SPIT_UP, player);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(gDisableStructs[B_POSITION_PLAYER_LEFT].stockpileCounter, 0);
    }
}

SINGLE_BATTLE_TEST("Dredge deals damage at three stocks without boosting defenses")
{
    GIVEN {
        PLAYER(SPECIES_CRADILY);
        OPPONENT(SPECIES_SNORLAX) { HP(900); MaxHP(900); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_DREDGE); }
        TURN { MOVE(player, MOVE_DREDGE); }
        TURN { MOVE(player, MOVE_DREDGE); }
        TURN { MOVE(player, MOVE_DREDGE); }
    } SCENE {
        MESSAGE("Cradily stockpiled 3!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DREDGE, player);
        HP_BAR(opponent);
        NOT MESSAGE("Cradily stockpiled 3!");
    } THEN {
        EXPECT_EQ(gDisableStructs[B_POSITION_PLAYER_LEFT].stockpileCounter, 3);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Dredge and Stockpile both fuel Swallow and preserve unrelated stat boosts")
{
    GIVEN {
        PLAYER(SPECIES_GARBODOR) { HP(50); MaxHP(400); }
        OPPONENT(SPECIES_SNORLAX) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_AMNESIA); }
        TURN { MOVE(player, MOVE_STOCKPILE); }
        TURN { MOVE(player, MOVE_DREDGE); }
        TURN { MOVE(player, MOVE_SWALLOW); }
    } THEN {
        EXPECT_EQ(player->hp, 250);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ(gDisableStructs[B_POSITION_PLAYER_LEFT].stockpileCounter, 0);
    }
}

SINGLE_BATTLE_TEST("Dredge needs a successful hit to add a stock")
{
    u16 target;
    PARAMETRIZE { target = SPECIES_PIDGEY; }
    PARAMETRIZE { target = SPECIES_SNORLAX; }
    GIVEN {
        PLAYER(SPECIES_CRADILY);
        OPPONENT(target);
    } WHEN {
        TURN {
            MOVE(player, MOVE_DREDGE);
            if (target == SPECIES_SNORLAX)
                MOVE(opponent, MOVE_PROTECT);
        }
    } THEN {
        EXPECT_EQ(gDisableStructs[B_POSITION_PLAYER_LEFT].stockpileCounter, 0);
    }
}
