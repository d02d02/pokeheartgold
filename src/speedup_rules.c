#include "speedup_rules.h"

#include "constants/maps.h"
#include "constants/trainer_class.h"

// Maps where any running script (cutscene, dialogue, legendary event) plays at normal speed.
// Walking on these maps stays fast. Key battles anywhere are covered by the event lock instead.
static const u16 sSceneMaps[] = {
    MAP_NEW_BARK_ELMS_LAB_1F, // intro, starter
    MAP_ECRUTEAK_DANCE_THEATER, // Kimono Girls
    MAP_BURNED_TOWER_B1F, // legendary beasts awaken
    MAP_BELL_TOWER_ROOF, // Ho-Oh
    MAP_WHIRL_ISLANDS_B3F_LUGIA_CAVE, // Lugia
    MAP_LAKE_OF_RAGE, // red Gyarados
    MAP_GOLDENROD_RADIO_TOWER_5F, // Rocket takeover climax
    MAP_TEAM_ROCKET_HEADQUARTERS_B3F,
    MAP_ILEX_FOREST, // Celebi shrine (Drayano: Celebi battle)
    MAP_DRAGONS_DEN_SHRINE,
    MAP_POKEMON_LEAGUE_WILL_ROOM,
    MAP_POKEMON_LEAGUE_KOGA_ROOM,
    MAP_POKEMON_LEAGUE_BRUNO_ROOM,
    MAP_POKEMON_LEAGUE_KAREN_ROOM,
    MAP_POKEMON_LEAGUE_LANCE_ROOM, // Champion
    MAP_POKEMON_LEAGUE_HALL_OF_FAME,
    MAP_EMBEDDED_TOWER_GROUDON_ROOM,
    MAP_EMBEDDED_TOWER_KYOGRE_ROOM,
    MAP_EMBEDDED_TOWER_RAYQUAZA_ROOM,
    MAP_SINJOH_RUINS_MYSTRI_STAGE, // Arceus (Drayano: + lake trio, Dialga, Palkia, Giratina)
    MAP_RUINS_OF_ALPH_UNDERGROUND_HALL_SINJOH_EVENT,
    MAP_RUINS_OF_ALPH_HALL_ENTRANCE_SINJOH_EVENT,
    MAP_RUINS_OF_ALPH_UNDERGROUND_HALL_SINJOH_EVENT_2,
    MAP_CERULEAN_CAVE_B1F, // Mewtwo
    MAP_SEAFOAM_ISLANDS_B4F, // Articuno
    MAP_MOUNT_SILVER_CAVE_MOLTRES_CHAMBER, // Drayano: Regigigas
    MAP_MOUNT_SILVER_CAVE_SUMMIT, // Red
};

// Opponents whose battles play at normal speed (gyms, league, rival, Red, Rocket bosses, Kimono Girls).
static const u8 sKeyTrainerClasses[] = {
    TRAINERCLASS_RIVAL,
    TRAINERCLASS_KIMONO_GIRL,
    TRAINERCLASS_LEADER_FALKNER,
    TRAINERCLASS_LEADER_BUGSY,
    TRAINERCLASS_LEADER_WHITNEY,
    TRAINERCLASS_LEADER_MORTY,
    TRAINERCLASS_LEADER_PRYCE,
    TRAINERCLASS_LEADER_JASMINE,
    TRAINERCLASS_LEADER_CHUCK,
    TRAINERCLASS_LEADER_CLAIR,
    TRAINERCLASS_LEADER_BROCK,
    TRAINERCLASS_LEADER_MISTY,
    TRAINERCLASS_LEADER_LT_SURGE,
    TRAINERCLASS_LEADER_ERIKA,
    TRAINERCLASS_LEADER_JANINE,
    TRAINERCLASS_LEADER_SABRINA,
    TRAINERCLASS_LEADER_BLAINE,
    TRAINERCLASS_LEADER_BLUE,
    TRAINERCLASS_ELITE_FOUR_WILL,
    TRAINERCLASS_ELITE_FOUR_KOGA,
    TRAINERCLASS_ELITE_FOUR_BRUNO,
    TRAINERCLASS_ELITE_FOUR_KAREN,
    TRAINERCLASS_CHAMPION,
    TRAINERCLASS_PKMN_TRAINER_LANCE,
    TRAINERCLASS_PKMN_TRAINER_RED,
    TRAINERCLASS_EXECUTIVE_ARIANA,
    TRAINERCLASS_EXECUTIVE_ARCHER,
    TRAINERCLASS_EXECUTIVE_PROTON,
    TRAINERCLASS_EXECUTIVE_PETREL,
    TRAINERCLASS_ROCKET_BOSS,
};

#define NELEMS_(a) (sizeof(a) / sizeof((a)[0]))

BOOL SpeedUpRules_IsSceneMap(u32 mapId) {
    u32 i;
    for (i = 0; i < NELEMS_(sSceneMaps); i++) {
        if (sSceneMaps[i] == mapId) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL SpeedUpRules_IsKeyTrainerClass(u32 trainerClass) {
    u32 i;
    for (i = 0; i < NELEMS_(sKeyTrainerClasses); i++) {
        if (sKeyTrainerClasses[i] == trainerClass) {
            return TRUE;
        }
    }
    return FALSE;
}

u8 SpeedUpRules_Decide(BOOL enabled, u32 flag, u32 mapId, BOOL scriptActive, BOOL eventLock) {
    if (!enabled) {
        return SPEEDUP_REASON_USER_OFF;
    }
    if (!(SPEEDUP_DEFAULT_FLAGS & flag)) {
        return SPEEDUP_REASON_FLAG_OFF;
    }
    if (eventLock) {
        return SPEEDUP_REASON_EVENT;
    }
    if (scriptActive && SpeedUpRules_IsSceneMap(mapId)) {
        return SPEEDUP_REASON_SCENE;
    }
    return SPEEDUP_REASON_ON;
}
