#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(gBattleMoves[MOVE_MACH_WING].type == TYPE_FLYING);
    ASSUME(gBattleMoves[MOVE_MACH_WING].split == SPLIT_PHYSICAL);
    ASSUME(gBattleMoves[MOVE_MACH_WING].makesContact);
    ASSUME(!gBattleMoves[MOVE_MACH_WING].windMove);
    ASSUME(gBattleMoves[MOVE_MACH_WING].priority == 2);
    ASSUME(gBattleMoves[MOVE_MACH_WING].power == 60);
    ASSUME(gBattleMoves[MOVE_MACH_WING].accuracy == 100);
    ASSUME(gBattleMoves[MOVE_MACH_WING].pp == 5);
}

SINGLE_BATTLE_TEST("Mach Wing beats Ice Shard and hits Wind Rider")
{
    GIVEN {
        PLAYER(SPECIES_SWELLOW) { Speed(10); }
        OPPONENT(SPECIES_SHIFTRY) { Speed(100); Ability(ABILITY_WIND_RIDER); HP(500); MaxHP(500); }
    } WHEN {
        TURN { MOVE(player, MOVE_MACH_WING); MOVE(opponent, MOVE_ICE_SHARD); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_MACH_WING, player);
        HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ICE_SHARD, opponent);
    }
}
