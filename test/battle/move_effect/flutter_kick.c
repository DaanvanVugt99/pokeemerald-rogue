#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(gBattleMoves[MOVE_FLUTTER_KICK].effect == EFFECT_MULTI_HIT);
    ASSUME(gBattleMoves[MOVE_FLUTTER_KICK].power == 15);
    ASSUME(gBattleMoves[MOVE_FLUTTER_KICK].type == TYPE_FIGHTING);
    ASSUME(gBattleMoves[MOVE_FLUTTER_KICK].accuracy == 100);
    ASSUME(gBattleMoves[MOVE_FLUTTER_KICK].pp == 15);
    ASSUME(gBattleMoves[MOVE_FLUTTER_KICK].priority == 1);
    ASSUME(gBattleMoves[MOVE_FLUTTER_KICK].split == SPLIT_PHYSICAL);
    ASSUME(gBattleMoves[MOVE_FLUTTER_KICK].makesContact);
    ASSUME(gBattleMoves[MOVE_FLUTTER_KICK].kickingMove);
}

SINGLE_BATTLE_TEST("Flutter Kick lets a slower Hitmontop land five kicks before its foe")
{
    GIVEN {
        PLAYER(SPECIES_HITMONTOP) { Speed(5); Item(ITEM_LOADED_DICE); Ability(ABILITY_TECHNICIAN); }
        OPPONENT(SPECIES_SNORLAX) { Speed(100); HP(1000); MaxHP(1000); Moves(MOVE_TACKLE); }
    } WHEN {
        TURN { MOVE(player, MOVE_FLUTTER_KICK, WITH_RNG(RNG_LOADED_DICE, 5)); MOVE(opponent, MOVE_TACKLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FLUTTER_KICK, player);
        MESSAGE("Hit 5 time(s)!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, opponent);
    }
}

SINGLE_BATTLE_TEST("Flutter Kick gets Technician's damage boost on each strike", s16 first, s16 second)
{
    u16 ability;
    PARAMETRIZE { ability = ABILITY_INTIMIDATE; }
    PARAMETRIZE { ability = ABILITY_TECHNICIAN; }
    GIVEN {
        PLAYER(SPECIES_HITMONTOP) { Ability(ability); }
        OPPONENT(SPECIES_SNORLAX) { HP(1000); MaxHP(1000); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_FLUTTER_KICK, WITH_RNG(RNG_HITS, 2)); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].first);
        HP_BAR(opponent, captureDamage: &results[i].second);
        MESSAGE("Hit 2 time(s)!");
    } FINALLY {
        EXPECT_GT(results[1].first, results[0].first);
        EXPECT_GT(results[1].second, results[0].second);
    }
}
