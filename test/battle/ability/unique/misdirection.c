#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Paldea starters: Misdirection steals on a resisted Leafage if empty-handed")
{
    u16 species, item, ability;
    bool32 steals;
    PARAMETRIZE { species = SPECIES_ODDISH; item = ITEM_NONE; ability = ABILITY_CHLOROPHYLL; steals = TRUE; }
    PARAMETRIZE { species = SPECIES_ODDISH; item = ITEM_CHARCOAL; ability = ABILITY_CHLOROPHYLL; steals = FALSE; }
    PARAMETRIZE { species = SPECIES_GULPIN; item = ITEM_NONE; ability = ABILITY_STICKY_HOLD; steals = FALSE; }
    PARAMETRIZE { species = SPECIES_WOBBUFFET; item = ITEM_NONE; ability = ABILITY_TELEPATHY; steals = FALSE; }
    GIVEN {
        PLAYER(SPECIES_SPRIGATITO) { Item(item); Moves(MOVE_LEAFAGE); }
        OPPONENT(species) { Ability(ability); Item(ITEM_MAGNET); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_LEAFAGE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(player->item, steals ? ITEM_MAGNET : item);
        EXPECT_EQ(opponent->item, steals ? ITEM_NONE : ITEM_MAGNET);
    }
}
