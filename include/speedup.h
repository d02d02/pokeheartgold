#ifndef POKEHEARTGOLD_SPEEDUP_H
#define POKEHEARTGOLD_SPEEDUP_H
// Runtime speed-up (re-implementation of the StormSilver speed-up xdelta, with control).
// Toggle in game: hold R + press SELECT. Normal speed during key events: see speedup_rules.c
// and recomp/docs/specs/001-speedup-events.md.
#include "global.h"

#include "speedup_rules.h"

// Exported for tests (read by RAM probe via the xMAP symbol). Layout is part of the test contract.
typedef struct SpeedUpState {
    u8 enabled; // player preference (R + SELECT)
    u8 reason; // SPEEDUP_REASON_* of the last per-frame SPEEDUP_FPS decision (0 = sped up)
    u8 scriptActive; // a field script environment is running
    u8 eventLock; // key battle started from a script; cleared when that script ends
    u32 mapId; // map seen by the last decision (0xFFFFFFFF = no field)
} SpeedUpState;

extern SpeedUpState gSpeedUpState;

BOOL SpeedUp_IsOn(u32 flag);
void SpeedUp_OnFrame(void);
void SpeedUp_ScriptBegin(void); // src/script_manager.c
void SpeedUp_ScriptEnd(void);
void SpeedUp_LockEvent(void); // scripted wild battles (src/scrcmd_c.c)
void SpeedUp_LockIfKeyTrainer(u32 trainerId); // src/encounter.c
u32 FieldSystem_GetCurrentMapIdOrNone(void); // src/field_system.c; 0xFFFFFFFF if no field
#endif
