#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(gBattleMoves[MOVE_PETRIFY].power == 50);
    ASSUME(gBattleMoves[MOVE_PETRIFY].accuracy == 100);
    ASSUME(gBattleMoves[MOVE_PETRIFY].type == TYPE_ROCK);
    ASSUME(gBattleMoves[MOVE_PETRIFY].split == SPLIT_SPECIAL);
    ASSUME(!gBattleMoves[MOVE_PETRIFY].makesContact);
}

SINGLE_BATTLE_TEST("Petrify hits a Flying target before turning it into pure Rock")
{
    GIVEN {
        PLAYER(SPECIES_RUNERIGUS);
        OPPONENT(SPECIES_NOCTOWL) { HP(600); MaxHP(600); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_PETRIFY); }
        TURN { MOVE(player, MOVE_EARTHQUAKE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PETRIFY, player);
        HP_BAR(opponent);
        MESSAGE("It's super effective!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EARTHQUAKE, player);
        HP_BAR(opponent);
        MESSAGE("It's super effective!");
    } THEN {
        EXPECT_EQ(opponent->type1, TYPE_ROCK);
        EXPECT_EQ(opponent->type2, TYPE_ROCK);
        EXPECT_EQ(opponent->type3, TYPE_MYSTERY);
    }
}

SINGLE_BATTLE_TEST("Petrify wears off when the target switches out")
{
    GIVEN {
        PLAYER(SPECIES_CURSOLA);
        OPPONENT(SPECIES_SNORLAX) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_PETRIFY); }
        TURN { SWITCH(opponent, 1); MOVE(player, MOVE_CELEBRATE); }
        TURN { SWITCH(opponent, 0); MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(opponent->type1, TYPE_NORMAL);
        EXPECT_EQ(opponent->type2, TYPE_NORMAL);
    }
}

SINGLE_BATTLE_TEST("Petrify can break a Substitute without changing the target's type")
{
    GIVEN {
        PLAYER(SPECIES_CURSOLA) { SpAttack(400); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(100); MaxHP(100); SpDefense(10); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_SUBSTITUTE); }
        TURN { MOVE(player, MOVE_PETRIFY); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        EXPECT(!(opponent->status2 & STATUS2_SUBSTITUTE));
        EXPECT_EQ(opponent->type1, TYPE_PSYCHIC);
    }
}

SINGLE_BATTLE_TEST("Petrify damages a target with a locked type")
{
    GIVEN {
        PLAYER(SPECIES_SERPERIOR);
        OPPONENT(SPECIES_ARCEUS) { Ability(ABILITY_MULTITYPE); }
    } WHEN {
        TURN { MOVE(player, MOVE_PETRIFY); }
    } SCENE {
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(opponent->type1, TYPE_NORMAL);
    }
}
