#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(gBattleMoves[MOVE_FIRE_DRILL].power == 60);
    ASSUME(gBattleMoves[MOVE_FIRE_DRILL].priority == -6);
    ASSUME(gBattleMoves[MOVE_FIRE_DRILL].type == TYPE_FIRE);
    ASSUME(gBattleMoves[MOVE_FIRE_DRILL].split == SPLIT_PHYSICAL);
    ASSUME(gBattleMoves[MOVE_FIRE_DRILL].makesContact);
}

SINGLE_BATTLE_TEST("Fire Drill locks in both replacements before either is revealed")
{
    GIVEN {
        PLAYER(SPECIES_SIMISEAR) { Speed(100); }
        PLAYER(SPECIES_RHYPERIOR) { Speed(40); }
        OPPONENT(SPECIES_SNORLAX) { Speed(10); Moves(MOVE_TACKLE); }
        OPPONENT(SPECIES_CHANSEY) { Speed(20); }
        OPPONENT(SPECIES_WYNAUT) { Speed(25); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_TACKLE); MOVE(player, MOVE_FIRE_DRILL); SEND_OUT(opponent, 2); SEND_OUT(player, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FIRE_DRILL, player);
        HP_BAR(opponent);
        MESSAGE("2 sent out Wynaut!");
        MESSAGE("Go! Rhyperior!");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_RHYPERIOR);
        EXPECT_EQ(opponent->species, SPECIES_WYNAUT);
    }
}

SINGLE_BATTLE_TEST("Fire Drill can force out the target even when the user has no reserve")
{
    GIVEN {
        PLAYER(SPECIES_RHYPERIOR);
        OPPONENT(SPECIES_SNORLAX) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_CHANSEY);
    } WHEN {
        TURN { MOVE(player, MOVE_FIRE_DRILL); SEND_OUT(opponent, 1); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_RHYPERIOR);
        EXPECT_EQ(opponent->species, SPECIES_CHANSEY);
    }
}

SINGLE_BATTLE_TEST("Fire Drill pivots when the target is anchored or has no reserve")
{
    bool32 anchor;
    PARAMETRIZE { anchor = FALSE; }
    PARAMETRIZE { anchor = TRUE; }
    GIVEN {
        PLAYER(SPECIES_SIMISEAR);
        PLAYER(SPECIES_RHYPERIOR);
        OPPONENT(SPECIES_CRADILY) { Ability(anchor ? ABILITY_SUCTION_CUPS : ABILITY_STORM_DRAIN); Moves(MOVE_CELEBRATE); }
        if (anchor) { OPPONENT(SPECIES_CHANSEY); }
    } WHEN {
        TURN { MOVE(player, MOVE_FIRE_DRILL); SEND_OUT(player, 1); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_RHYPERIOR);
        EXPECT_EQ(opponent->species, SPECIES_CRADILY);
    }
}

WILD_BATTLE_TEST("Fire Drill pivots and keeps the wild encounter active")
{
    GIVEN {
        PLAYER(SPECIES_SIMISEAR);
        PLAYER(SPECIES_RHYPERIOR);
        OPPONENT(SPECIES_SNORLAX) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_FIRE_DRILL); SEND_OUT(player, 1); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        MESSAGE("Go! Rhyperior!");
        MESSAGE("Rhyperior used Celebrate!");
    }
}

SINGLE_BATTLE_TEST("Fire Drill causes no switches through Protect or Flash Fire")
{
    bool32 protect;
    PARAMETRIZE { protect = FALSE; }
    PARAMETRIZE { protect = TRUE; }
    GIVEN {
        PLAYER(SPECIES_SIMISEAR);
        PLAYER(SPECIES_RHYPERIOR);
        OPPONENT(SPECIES_ARCANINE) { Ability(protect ? ABILITY_INTIMIDATE : ABILITY_FLASH_FIRE); }
        OPPONENT(SPECIES_CHANSEY);
    } WHEN {
        TURN { MOVE(player, MOVE_FIRE_DRILL); MOVE(opponent, protect ? MOVE_PROTECT : MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_SIMISEAR);
        EXPECT_EQ(opponent->species, SPECIES_ARCANINE);
    }
}

SINGLE_BATTLE_TEST("Fire Drill still hits when neither battler can leave")
{
    GIVEN {
        PLAYER(SPECIES_RHYPERIOR);
        OPPONENT(SPECIES_SNORLAX) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_FIRE_DRILL); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FIRE_DRILL, player);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_RHYPERIOR);
        EXPECT_EQ(opponent->species, SPECIES_SNORLAX);
    }
}

SINGLE_BATTLE_TEST("Fire Drill replaces a knocked-out target and its user in one wave")
{
    GIVEN {
        PLAYER(SPECIES_RHYPERIOR);
        PLAYER(SPECIES_SIMISEAR);
        OPPONENT(SPECIES_SNORLAX) { HP(1); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_CHANSEY);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(player, MOVE_FIRE_DRILL); SEND_OUT(opponent, 2); SEND_OUT(player, 1); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_SIMISEAR);
        EXPECT_EQ(opponent->species, SPECIES_WYNAUT);
    }
}

DOUBLE_BATTLE_TEST("Fire Drill leaves the user in place when allies share their last reserve")
{
    GIVEN {
        PLAYER(SPECIES_SIMISEAR);
        PLAYER(SPECIES_SNORLAX);
        PLAYER(SPECIES_RHYPERIOR);
        OPPONENT(SPECIES_CHANSEY);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_FIRE_DRILL, target: playerRight); SEND_OUT(playerRight, 2); }
    } THEN {
        EXPECT_EQ(playerLeft->species, SPECIES_SIMISEAR);
        EXPECT_EQ(playerRight->species, SPECIES_RHYPERIOR);
    }
}
