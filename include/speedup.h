#ifndef POKEHEARTGOLD_SPEEDUP_H
#define POKEHEARTGOLD_SPEEDUP_H
// Runtime speed-up (re-implementation of the StormSilver speed-up xdelta, with control).
// Toggle in game: hold R + press SELECT. Maps in sSpeedUpNormalMaps (src/main.c) keep normal speed.
#include "global.h"

#define SPEEDUP_FPS   (1 << 0) // game logic every vblank (2x) instead of every other vblank
#define SPEEDUP_TEXT  (1 << 1) // text box prints at once
#define SPEEDUP_GAUGE (1 << 2) // HP bars (battle, party menu) jump to the target value

BOOL SpeedUp_IsOn(u32 flag);
void SpeedUp_OnFrame(void);
u32 FieldSystem_GetCurrentMapIdOrNone(void); // src/field_system.c; 0xFFFFFFFF if no field
#endif
