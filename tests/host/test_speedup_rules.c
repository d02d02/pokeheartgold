#define SPEEDUP_HOST_TEST 1
#include <stdio.h>
#include "speedup_rules.h"
#include "constants/maps.h"
#include "constants/trainer_class.h"

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)

int main(void) {
    u32 F = SPEEDUP_FPS;
    // user off wins over everything
    CHECK(SpeedUpRules_Decide(FALSE, F, 0, FALSE, FALSE) == SPEEDUP_REASON_USER_OFF);
    CHECK(SpeedUpRules_Decide(FALSE, F, MAP_BELL_TOWER_ROOF, TRUE, TRUE) == SPEEDUP_REASON_USER_OFF);
    // flag not in defaults
    CHECK(SpeedUpRules_Decide(TRUE, 1u << 20, 0, FALSE, FALSE) == SPEEDUP_REASON_FLAG_OFF);
    // event lock beats scene
    CHECK(SpeedUpRules_Decide(TRUE, F, 0, FALSE, TRUE) == SPEEDUP_REASON_EVENT);
    CHECK(SpeedUpRules_Decide(TRUE, F, MAP_BELL_TOWER_ROOF, TRUE, TRUE) == SPEEDUP_REASON_EVENT);
    // scene map: script slow, walking fast
    CHECK(SpeedUpRules_Decide(TRUE, F, MAP_BELL_TOWER_ROOF, TRUE, FALSE) == SPEEDUP_REASON_SCENE);
    CHECK(SpeedUpRules_Decide(TRUE, F, MAP_BELL_TOWER_ROOF, FALSE, FALSE) == SPEEDUP_REASON_ON);
    // normal map with script: fast
    CHECK(SpeedUpRules_Decide(TRUE, F, 0, TRUE, FALSE) == SPEEDUP_REASON_ON);
    // all default flags handled
    CHECK(SpeedUpRules_Decide(TRUE, SPEEDUP_TEXT, 0, FALSE, FALSE) == SPEEDUP_REASON_ON);
    CHECK(SpeedUpRules_Decide(TRUE, SPEEDUP_GAUGE, 0, FALSE, FALSE) == SPEEDUP_REASON_ON);
    // lists
    CHECK(SpeedUpRules_IsSceneMap(MAP_LAKE_OF_RAGE));
    CHECK(SpeedUpRules_IsSceneMap(MAP_POKEMON_LEAGUE_HALL_OF_FAME));
    CHECK(!SpeedUpRules_IsSceneMap(0xFFFF));
    CHECK(SpeedUpRules_IsKeyTrainerClass(TRAINERCLASS_LEADER_FALKNER));
    CHECK(SpeedUpRules_IsKeyTrainerClass(TRAINERCLASS_CHAMPION));
    CHECK(SpeedUpRules_IsKeyTrainerClass(TRAINERCLASS_PKMN_TRAINER_RED));
    CHECK(!SpeedUpRules_IsKeyTrainerClass(0));
    CHECK(!SpeedUpRules_IsKeyTrainerClass(255));
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
