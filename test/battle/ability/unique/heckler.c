#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Heckler shoves taunted foes after damage and can repeat without switching")
{
    GIVEN {
        PLAYER(SPECIES_ZIGZAGOON_GALARIAN) { Speed(100); Moves(MOVE_TACKLE, MOVE_SNARL); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); HP(1000); MaxHP(1000); Moves(MOVE_SCRATCH); }
        OPPONENT(SPECIES_WYNAUT) { Speed(50); HP(1000); MaxHP(1000); Moves(MOVE_SCRATCH); }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); MOVE(opponent, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_SNARL); MOVE(opponent, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_TACKLE); MOVE(opponent, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_SNARL); MOVE(opponent, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_TACKLE); MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
        NOT ABILITY_POPUP(player, ABILITY_HECKLER);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SNARL, player);
        MESSAGE("Foe Wobbuffet fell for the Taunt!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
        HP_BAR(opponent);
        MESSAGE("Foe Wynaut was dragged out!");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SNARL, player);
        MESSAGE("Foe Wynaut fell for the Taunt!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
        MESSAGE("Foe Wobbuffet was dragged out!");
    }
}

SINGLE_BATTLE_TEST("Heckler taunts with Parting Shot before pivoting")
{
    GIVEN {
        PLAYER(SPECIES_OBSTAGOON) { Speed(100); Moves(MOVE_PARTING_SHOT); }
        PLAYER(SPECIES_ODDISH) { Speed(25); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(50); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_PARTING_SHOT); SEND_OUT(player, 1); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_HECKLER);
        MESSAGE("Foe Wobbuffet fell for the Taunt!");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_ODDISH);
    }
}

DOUBLE_BATTLE_TEST("Heckler taunts each foe hit by Hyper Voice and respects Protect")
{
    bool32 protect;
    PARAMETRIZE { protect = FALSE; }
    PARAMETRIZE { protect = TRUE; }
    GIVEN {
        PLAYER(SPECIES_LINOONE_GALARIAN) { Moves(MOVE_HYPER_VOICE); }
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WYNAUT) { Moves(MOVE_PROTECT, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_HYPER_VOICE); MOVE(playerRight, MOVE_CELEBRATE); MOVE(opponentLeft, MOVE_CELEBRATE); MOVE(opponentRight, protect ? MOVE_PROTECT : MOVE_CELEBRATE); }
    } THEN {
        EXPECT(gDisableStructs[GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT)].tauntTimer != 0);
        EXPECT_EQ(gDisableStructs[GetBattlerAtPosition(B_POSITION_OPPONENT_RIGHT)].tauntTimer != 0, !protect);
    }
}
