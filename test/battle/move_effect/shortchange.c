#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(gBattleMoves[MOVE_SHORTCHANGE].power == 55);
    ASSUME(gBattleMoves[MOVE_SHORTCHANGE].type == TYPE_DARK);
    ASSUME(gBattleMoves[MOVE_SHORTCHANGE].split == SPLIT_PHYSICAL);
    ASSUME(gBattleMoves[MOVE_SHORTCHANGE].makesContact);
}

SINGLE_BATTLE_TEST("Shortchange lets Ambipom swap items and Fling the prize")
{
    GIVEN {
        PLAYER(SPECIES_AMBIPOM) { Item(ITEM_SILK_SCARF); Ability(ABILITY_TECHNICIAN); }
        OPPONENT(SPECIES_SNORLAX) { HP(500); MaxHP(500); Item(ITEM_KINGS_ROCK); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SHORTCHANGE); }
        TURN { MOVE(player, MOVE_FLING); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SHORTCHANGE, player);
        HP_BAR(opponent);
        MESSAGE("Ambipom switched items with its opponent!");
        MESSAGE("Ambipom flung its King's Rock!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FLING, player);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(player->item, ITEM_NONE);
        EXPECT_EQ(opponent->item, ITEM_SILK_SCARF);
    }
}

SINGLE_BATTLE_TEST("Shortchange can give or take with one empty hand")
{
    u16 userItem, targetItem;
    PARAMETRIZE { userItem = ITEM_TOXIC_ORB; targetItem = ITEM_NONE; }
    PARAMETRIZE { userItem = ITEM_NONE; targetItem = ITEM_SILK_SCARF; }
    GIVEN {
        PLAYER(SPECIES_GLISCOR) { Item(userItem); }
        OPPONENT(SPECIES_SNORLAX) { Item(targetItem); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SHORTCHANGE); }
    } THEN {
        EXPECT_EQ(player->item, targetItem);
        EXPECT_EQ(opponent->item, userItem);
    }
}

SINGLE_BATTLE_TEST("Shortchange deals damage through Sticky Hold and with two empty hands")
{
    u16 item;
    PARAMETRIZE { item = ITEM_LEFTOVERS; }
    PARAMETRIZE { item = ITEM_NONE; }
    GIVEN {
        PLAYER(SPECIES_GREEDENT);
        OPPONENT(SPECIES_MUK) { Ability(ABILITY_STICKY_HOLD); Item(item); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SHORTCHANGE); }
    } SCENE {
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(player->item, ITEM_NONE);
        EXPECT_EQ(opponent->item, item);
    }
}

SINGLE_BATTLE_TEST("Shortchange cannot take an item through a broken Substitute")
{
    GIVEN {
        PLAYER(SPECIES_GLISCOR) { Attack(400); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(100); MaxHP(100); Defense(10); Item(ITEM_HARD_STONE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_SUBSTITUTE); }
        TURN { MOVE(player, MOVE_SHORTCHANGE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SUBSTITUTE, opponent);
    } THEN {
        EXPECT(!(opponent->status2 & STATUS2_SUBSTITUTE));
        EXPECT_EQ(opponent->item, ITEM_HARD_STONE);
    }
}
