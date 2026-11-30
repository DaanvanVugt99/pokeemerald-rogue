#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Dead Ringer borrows the target's Special Attack and its stages", s16 damage)
{
    u16 userStat, targetStat, setup;
    PARAMETRIZE { userStat = 50; targetStat = 100; setup = MOVE_CELEBRATE; }
    PARAMETRIZE { userStat = 200; targetStat = 100; setup = MOVE_CELEBRATE; }
    PARAMETRIZE { userStat = 50; targetStat = 200; setup = MOVE_CELEBRATE; }
    PARAMETRIZE { userStat = 50; targetStat = 100; setup = MOVE_NASTY_PLOT; }
    GIVEN {
        PLAYER(SPECIES_AUDINO) { SpAttack(userStat); Moves(MOVE_CELEBRATE, MOVE_DEAD_RINGER); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_NASTY_PLOT, MOVE_CELEBRATE); SpAttack(targetStat); HP(1000); MaxHP(1000); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, setup); }
        TURN { MOVE(player, MOVE_DEAD_RINGER); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DEAD_RINGER, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
        EXPECT_GT(results[2].damage, results[0].damage);
        EXPECT_EQ(results[2].damage, results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Dead Ringer rings through Substitute")
{
    GIVEN {
        PLAYER(SPECIES_AUDINO);
        OPPONENT(SPECIES_WOBBUFFET) { HP(1000); MaxHP(1000); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_SUBSTITUTE); }
        TURN { MOVE(player, MOVE_DEAD_RINGER); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SUBSTITUTE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DEAD_RINGER, player);
        HP_BAR(opponent);
    } THEN {
        EXPECT(opponent->status2 & STATUS2_SUBSTITUTE);
    }
}
