#include "global.h"
#include "constants/rogue.h"
#include "battle_main.h"
#include "battle_anim.h"
#include "pokemon.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Prismatic Ghost Drain Punch hits a Ghost foe super effectively")
{
    u32 traits = OTID_FLAG_CUSTOM_MON | OTID_FLAG_DYNAMIC_CUSTOM_MON | (1u << 26)
        | (ABILITY_SILVER_LINING << 15) | (TYPE_FIRE << 5) | TYPE_GHOST;
    u16 first = MOVE_DRAIN_PUNCH, second = MOVE_SPIKES;
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) {
            struct Pokemon *mon = gBattleTestRunnerState->data.currentMon;
            CreateMon(mon, SPECIES_WOBBUFFET, 50, 0, TRUE, 0, OT_ID_CUSTOM_MON, traits);
            SetMonData(mon, MON_DATA_UNIQUE_MOVE_1, &first);
            SetMonData(mon, MON_DATA_UNIQUE_MOVE_2, &second);
            Moves(MOVE_DRAIN_PUNCH, MOVE_SPIKES);
        }
        OPPONENT(SPECIES_GASTLY) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_DRAIN_PUNCH); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(opponent);
        MESSAGE("It's super effective!");
    } THEN {
        EXPECT_EQ(GetMonMoveType(first, &PLAYER_PARTY[0]), TYPE_GHOST);
        EXPECT_EQ(GetMonMoveType(second, &PLAYER_PARTY[0]), TYPE_FIRE);
    }
}

SINGLE_BATTLE_TEST("Prismatic visual trial: particles, backgrounds and flashes")
{
    u16 move, type;
    bool8 particlesOnly = FALSE;
    PARAMETRIZE { move = MOVE_SHADOW_BALL; type = TYPE_GROUND; particlesOnly = TRUE; }
    PARAMETRIZE { move = MOVE_SHADOW_BALL; type = TYPE_GROUND; }
    PARAMETRIZE { move = MOVE_SURF; type = TYPE_GHOST; particlesOnly = TRUE; }
    PARAMETRIZE { move = MOVE_SURF; type = TYPE_GHOST; }
    PARAMETRIZE { move = MOVE_ICE_BEAM; type = TYPE_GROUND; particlesOnly = TRUE; }
    PARAMETRIZE { move = MOVE_ICE_BEAM; type = TYPE_GROUND; }
    PARAMETRIZE { move = MOVE_DRAIN_PUNCH; type = TYPE_GHOST; }
    PARAMETRIZE { move = MOVE_DRAIN_PUNCH; type = TYPE_GROUND; }
    PARAMETRIZE { move = MOVE_MILK_DRINK; type = TYPE_GHOST; }
    PARAMETRIZE { move = MOVE_MILK_DRINK; type = TYPE_GROUND; }
    PARAMETRIZE { move = MOVE_MAGICAL_LEAF; type = TYPE_GHOST; }
    PARAMETRIZE { move = MOVE_SCARY_FACE; type = TYPE_GROUND; }
    u32 traits = OTID_FLAG_CUSTOM_MON | OTID_FLAG_DYNAMIC_CUSTOM_MON | (1u << 26)
        | (ABILITY_PASTURIZED << 15) | (1u << 14) | (TYPE_GROUND << 5) | TYPE_GHOST;
    u16 first = type == TYPE_GHOST ? move : MOVE_SPIKES;
    u16 second = type == TYPE_GROUND ? move : MOVE_SPIKES;
    GIVEN {
        gTestPrismaticParticlesOnly = particlesOnly;
        PLAYER(SPECIES_WOBBUFFET) {
            struct Pokemon *mon = gBattleTestRunnerState->data.currentMon;
            CreateMon(mon, SPECIES_WOBBUFFET, 50, 0, TRUE, 0, OT_ID_CUSTOM_MON, traits);
            SetMonData(mon, MON_DATA_UNIQUE_MOVE_1, &first);
            SetMonData(mon, MON_DATA_UNIQUE_MOVE_2, &second);
            HP(300); MaxHP(600); Speed(50); Moves(move);
        }
        OPPONENT(SPECIES_WOBBUFFET) { HP(300); MaxHP(600); Speed(100); Ability(ABILITY_SCRAPPY); Moves(move); }
    } WHEN {
        TURN {
            if (move == MOVE_MILK_DRINK) {
                MOVE(opponent, move, .target = opponent);
                MOVE(player, move, .target = player);
            } else {
                MOVE(opponent, move, .secondaryEffect = FALSE);
                MOVE(player, move, .secondaryEffect = FALSE);
            }
        }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, opponent);
        ANIMATION(ANIM_TYPE_MOVE, move, player);
    } THEN {
        gTestPrismaticParticlesOnly = FALSE;
        EXPECT_EQ(GetMonMoveType(move, &PLAYER_PARTY[0]), type);
    }
}
