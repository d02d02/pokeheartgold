#include "speedup.h"

#include "constants/trainer_data.h"

#include "unk_02005D10.h"
#include "system.h"
#include "trainer_data.h"

SpeedUpState gSpeedUpState = { TRUE, SPEEDUP_REASON_ON, FALSE, FALSE, 0xFFFFFFFF };

BOOL SpeedUp_IsOn(u32 flag) {
    u32 mapId = FieldSystem_GetCurrentMapIdOrNone();
    u8 reason = SpeedUpRules_Decide(gSpeedUpState.enabled, flag, mapId, gSpeedUpState.scriptActive, gSpeedUpState.eventLock);
    if (flag == SPEEDUP_FPS) {
        gSpeedUpState.reason = reason;
        gSpeedUpState.mapId = mapId;
    }
    return reason == SPEEDUP_REASON_ON;
}

void SpeedUp_OnFrame(void) {
    if ((gSystem.heldKeys & PAD_BUTTON_R) && (gSystem.newKeys & PAD_BUTTON_SELECT)) {
        gSpeedUpState.enabled ^= 1;
        PlaySE(SEQ_SE_DP_SELECT);
    }
}

void SpeedUp_ScriptBegin(void) {
    gSpeedUpState.scriptActive = TRUE;
}

void SpeedUp_ScriptEnd(void) {
    gSpeedUpState.scriptActive = FALSE;
    gSpeedUpState.eventLock = FALSE;
}

void SpeedUp_LockEvent(void) {
    gSpeedUpState.eventLock = TRUE;
}

void SpeedUp_LockIfKeyTrainer(u32 trainerId) {
    if (trainerId != 0 && SpeedUpRules_IsKeyTrainerClass(TrainerData_GetAttr(trainerId, TRATTR_CLASS))) {
        gSpeedUpState.eventLock = TRUE;
    }
}
