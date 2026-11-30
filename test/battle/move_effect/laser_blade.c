#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Laser Blade rolls Fire or Electric once for both slashes", s16 damage[2])
{
    u32 roll;
    PARAMETRIZE { roll = 0; }
    PARAMETRIZE { roll = 1; }
    GIVEN {
        ASSUME(gBattleMoves[MOVE_LASER_BLADE].power == 40);
        ASSUME(gBattleMoves[MOVE_LASER_BLADE].split == SPLIT_PHYSICAL);
        ASSUME(gBattleMoves[MOVE_LASER_BLADE].slicingMove);
        PLAYER(SPECIES_IRON_VALIANT);
        OPPONENT(SPECIES_VAPOREON) { HP(1000); MaxHP(1000); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_LASER_BLADE, WITH_RNG(RNG_LASER_BLADE_TYPE, roll)); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LASER_BLADE, player);
        HP_BAR(opponent, captureDamage: &results[i].damage[0]);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LASER_BLADE, player);
        HP_BAR(opponent, captureDamage: &results[i].damage[1]);
        NONE_OF { HP_BAR(opponent); }
    } FINALLY {
        EXPECT_GT(results[1].damage[0], 3 * results[0].damage[0]);
        EXPECT_GT(results[1].damage[1], 3 * results[0].damage[1]);
    }
}
