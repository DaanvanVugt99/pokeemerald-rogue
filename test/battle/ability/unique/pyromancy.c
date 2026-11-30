#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Pyromancy doubles Ember and Infernal Parade burn chances")
{
    u16 move;
    PARAMETRIZE { move = MOVE_EMBER; }
    PARAMETRIZE { move = MOVE_INFERNAL_PARADE; }
    PASSES_RANDOMLY(move == MOVE_EMBER ? 20 : 60, 100, RNG_SECONDARY_EFFECT);
    GIVEN {
        PLAYER(SPECIES_CHANDELURE) { Moves(move); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(500); HP(500); SpDefense(255); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, move); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(opponent->status1 & STATUS1_BURN, STATUS1_BURN);
    }
}

SINGLE_BATTLE_TEST("Pyromancy doubles Ominous Wind's stat boost chance")
{
    PASSES_RANDOMLY(20, 100, RNG_SECONDARY_EFFECT);
    GIVEN {
        PLAYER(SPECIES_LITWICK) { Moves(MOVE_OMINOUS_WIND); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_OMINOUS_WIND); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Pyromancy heals only the HP a foe actually loses to burn")
{
    u16 hp;
    PARAMETRIZE { hp = 160; }
    PARAMETRIZE { hp = 3; }
    GIVEN {
        PLAYER(SPECIES_CHANDELURE) { Ability(ABILITY_FLASH_FIRE); HP(80); MaxHP(160); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(hp); MaxHP(160); Status1(STATUS1_BURN); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent);
        ABILITY_POPUP(player, ABILITY_PYROMANCY);
        HP_BAR(player, damage: hp == 3 ? -3 : -10);
    }
}

DOUBLE_BATTLE_TEST("Pyromancy counts both burned foes and skips allied burn damage")
{
    GIVEN {
        PLAYER(SPECIES_LAMPENT) { HP(80); MaxHP(160); Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_BURN); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(160); Status1(STATUS1_BURN); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(320); Status1(STATUS1_BURN); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_CELEBRATE); MOVE(playerRight, MOVE_CELEBRATE); MOVE(opponentLeft, MOVE_CELEBRATE); MOVE(opponentRight, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(playerLeft->hp, 110);
    }
}

SINGLE_BATTLE_TEST("Pyromancy cannot drain a burn prevented by Magic Guard")
{
    GIVEN {
        PLAYER(SPECIES_CHANDELURE) { HP(80); MaxHP(160); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_CLEFABLE) { Ability(ABILITY_MAGIC_GUARD); Status1(STATUS1_BURN); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(player->hp, 80);
    }
}
