#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(gBattleMoves[MOVE_FRUIT_PUNCH].power == 70);
    ASSUME(gBattleMoves[MOVE_FRUIT_PUNCH].type == TYPE_GRASS);
    ASSUME(gBattleMoves[MOVE_FRUIT_PUNCH].split == SPLIT_PHYSICAL);
    ASSUME(gBattleMoves[MOVE_FRUIT_PUNCH].punchingMove);
    ASSUME(gBattleMoves[MOVE_FRUIT_PUNCH].makesContact);
}

SINGLE_BATTLE_TEST("Fruit Punch gives empty-handed Simisage a Berry on hit")
{
    u16 berry;
    PARAMETRIZE { berry = ITEM_ORAN_BERRY; }
    PARAMETRIZE { berry = ITEM_CHERI_BERRY; }
    GIVEN {
        PLAYER(SPECIES_SIMISAGE);
        OPPONENT(SPECIES_SNORLAX) { HP(1); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_FRUIT_PUNCH, WITH_RNG(RNG_FRUIT_PUNCH_BERRY, berry)); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FRUIT_PUNCH, player);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(player->item, berry);
    }
}

SINGLE_BATTLE_TEST("Fruit Punch lets Greedent eat a newly found Sitrus Berry")
{
    GIVEN {
        PLAYER(SPECIES_GREEDENT) { Ability(ABILITY_CHEEK_POUCH); HP(40); MaxHP(120); }
        OPPONENT(SPECIES_SNORLAX) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_FRUIT_PUNCH, WITH_RNG(RNG_FRUIT_PUNCH_BERRY, ITEM_SITRUS_BERRY)); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_CHEEK_POUCH);
    } THEN {
        EXPECT_EQ(player->item, ITEM_NONE);
        EXPECT_GT(player->hp, 70);
    }
}

SINGLE_BATTLE_TEST("Fruit Punch keeps an occupied item slot and awards nothing through Protect")
{
    bool32 protect;
    PARAMETRIZE { protect = TRUE; }
    PARAMETRIZE { protect = FALSE; }
    GIVEN {
        PLAYER(SPECIES_GREEDENT) { Item(protect ? ITEM_NONE : ITEM_SILK_SCARF); }
        OPPONENT(SPECIES_SNORLAX);
    } WHEN {
        TURN { MOVE(player, MOVE_FRUIT_PUNCH); MOVE(opponent, protect ? MOVE_PROTECT : MOVE_CELEBRATE); }
    } SCENE {
        if (protect) {
            NONE_OF { HP_BAR(opponent); }
        } else {
            HP_BAR(opponent);
        }
    } THEN {
        EXPECT_EQ(player->item, protect ? ITEM_NONE : ITEM_SILK_SCARF);
    }
}
