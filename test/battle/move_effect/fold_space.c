#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(gBattleMoves[MOVE_FOLD_SPACE].priority == -7);
    ASSUME(gBattleMoves[MOVE_FOLD_SPACE].pp == 5);
}

SINGLE_BATTLE_TEST("Fold Space twists the field and brings in a slower ally")
{
    GIVEN {
        PLAYER(SPECIES_CLAYDOL) { Speed(100); }
        PLAYER(SPECIES_SNORLAX) { Speed(10); }
        OPPONENT(SPECIES_GRUMPIG) { Speed(50); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_FOLD_SPACE); SEND_OUT(player, 1); }
        TURN { MOVE(player, MOVE_SPLASH); }
        TURN { MOVE(player, MOVE_SPLASH); }
        TURN { MOVE(player, MOVE_SPLASH); }
    } SCENE {
        MESSAGE("Foe Grumpig used Celebrate!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FOLD_SPACE, player);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FOLD_SPACE_EXIT, player);
        MESSAGE("Go! Snorlax!");
        MESSAGE("Snorlax used Splash!");
        MESSAGE("Foe Grumpig used Celebrate!");
        MESSAGE("Snorlax used Splash!");
        MESSAGE("Foe Grumpig used Celebrate!");
        MESSAGE("The twisted dimensions returned to normal!");
        MESSAGE("Foe Grumpig used Celebrate!");
        MESSAGE("Snorlax used Splash!");
    }
}

SINGLE_BATTLE_TEST("Fold Space ends an existing Trick Room and still switches")
{
    GIVEN {
        PLAYER(SPECIES_ORANGURU) { Speed(50); }
        PLAYER(SPECIES_SNORLAX) { Speed(10); }
        OPPONENT(SPECIES_GRUMPIG) { Speed(100); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_TRICK_ROOM); }
        TURN { MOVE(player, MOVE_FOLD_SPACE); SEND_OUT(player, 1); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_SNORLAX);
        EXPECT_EQ(gFieldTimers.trickRoomTimer, 0);
        EXPECT(!(gFieldStatuses & STATUS_FIELD_TRICK_ROOM));
    }
}

SINGLE_BATTLE_TEST("Fold Space sets Trick Room even without a replacement")
{
    GIVEN {
        PLAYER(SPECIES_CHIMECHO);
        OPPONENT(SPECIES_GRUMPIG);
    } WHEN {
        TURN { MOVE(player, MOVE_FOLD_SPACE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FOLD_SPACE, player);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_FOLD_SPACE_EXIT, player);
    } THEN {
        EXPECT_EQ(gFieldTimers.trickRoomTimer, 2);
        EXPECT(gFieldStatuses & STATUS_FIELD_TRICK_ROOM);
    }
}
