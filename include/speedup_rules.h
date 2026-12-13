#ifndef POKEHEARTGOLD_SPEEDUP_RULES_H
#define POKEHEARTGOLD_SPEEDUP_RULES_H
// Pure decision rules for the speed-up (spec: recomp/docs/specs/001-speedup-events.md).
// No game state access here: compiled both into the ROM and into host unit tests.
#ifdef SPEEDUP_HOST_TEST
#include <stdint.h>
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int BOOL;
#define TRUE 1
#define FALSE 0
#else
#include "global.h"
#endif

#define SPEEDUP_FPS   (1 << 0) // game logic every vblank (2x) instead of every other vblank
#define SPEEDUP_TEXT  (1 << 1) // text box prints at once
#define SPEEDUP_GAUGE (1 << 2) // HP bars (battle, party menu) jump to the target value
#define SPEEDUP_DEFAULT_FLAGS (SPEEDUP_FPS | SPEEDUP_TEXT | SPEEDUP_GAUGE)

// Why a decision came out the way it did (exported in gSpeedUpState.reason for tests).
#define SPEEDUP_REASON_ON       0 // sped up
#define SPEEDUP_REASON_USER_OFF 1 // player switched it off (R + SELECT)
#define SPEEDUP_REASON_FLAG_OFF 2 // this effect is not in the default flags
#define SPEEDUP_REASON_EVENT    3 // key battle (scripted wild battle or key trainer) until its script ends
#define SPEEDUP_REASON_SCENE    4 // a script is running on a story/legendary map

u8 SpeedUpRules_Decide(BOOL enabled, u32 flag, u32 mapId, BOOL scriptActive, BOOL eventLock);
BOOL SpeedUpRules_IsSceneMap(u32 mapId);
BOOL SpeedUpRules_IsKeyTrainerClass(u32 trainerClass);

#endif
