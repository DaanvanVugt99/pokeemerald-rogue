#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Brain Freeze hits first with Ice and then with Psychic")
{
    s16 ice, psychic;
    GIVEN {
        ASSUME(gBattleMoves[MOVE_BRAIN_FREEZE].power == 50);
        PLAYER(SPECIES_MR_RIME);
        OPPONENT(SPECIES_TENTACRUEL) { HP(1000); MaxHP(1000); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_BRAIN_FREEZE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BRAIN_FREEZE, player);
        HP_BAR(opponent, captureDamage: &ice);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BRAIN_FREEZE, player);
        HP_BAR(opponent, captureDamage: &psychic);
        NONE_OF { HP_BAR(opponent); }
    } THEN {
        EXPECT_GT(psychic, 3 * ice);
    }
}

SINGLE_BATTLE_TEST("Brain Freeze only lands its Ice hit on a Dark type")
{
    GIVEN {
        PLAYER(SPECIES_VANILLUXE);
        OPPONENT(SPECIES_UMBREON) { HP(1000); MaxHP(1000); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_BRAIN_FREEZE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BRAIN_FREEZE, player);
        HP_BAR(opponent);
        NONE_OF { HP_BAR(opponent); }
    }
}
