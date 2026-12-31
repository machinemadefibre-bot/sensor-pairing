#include <assert.h>
#include "../../engine/live.c"

/* One inductive transition. Any payload and world coordinates may be
   present. The input booleans select valid prior and incoming states. */
void proofLiveTray_validate_transition(_Bool isLocked, _Bool hasGap, _Bool isTracked, _Bool hasMismatch,
                                       int frame, unsigned scannedMask_bit, unsigned matchMask_bit,
                                       _Bool isPriorAccepted, _Bool hasPriorConflict, _Bool hasMultipleCode,
                                       _Bool hasDisagreement, _Bool isAccepted) {
    double *bor_session = liveTray_wrk_get_session_bor();
    bor_session[0] = isLocked;
    bor_session[1] = hasGap;
    bor_session[2] = scannedMask_bit;
    bor_session[4] = isPriorAccepted;
    int frameGate = liveTray_wrk_begin_frame(frame, isTracked, scannedMask_bit, matchMask_bit, hasMismatch);
    if (frameGate == 1 && isTracked) {
        assert(isLocked);
        assert(!hasMismatch);
        assert(frame == 1);
        assert(scannedMask_bit & matchMask_bit);
    }
    if (frame == -1) {
        assert(frameGate == 0);
        assert(bor_session[0] == isLocked);
        assert(bor_session[1] == !(scannedMask_bit & matchMask_bit));
        assert(bor_session[2] == scannedMask_bit);
        assert(bor_session[4] == isPriorAccepted);
    }
    if (frame == 1 && hasMismatch) {
        assert(frameGate == -2);
        assert(bor_session[2] == 0);
        assert(bor_session[4] == 0);
    }
    double own_slot[5] = {0};
    double own_observationRow[12] = {0};
    own_slot[0] = isPriorAccepted ? 1 : 2;
    own_slot[1] = hasPriorConflict;
    own_observationRow[0] = hasMultipleCode ? 2 : 1;
    own_observationRow[1] = hasMultipleCode;
    own_observationRow[7] = hasDisagreement;
    int mergeDecision = wrk_merge_observation(own_slot, own_observationRow, isAccepted, isTracked);
    if (hasPriorConflict || hasMultipleCode || (isPriorAccepted && hasDisagreement)) {
        assert(own_slot[1] == 1);
        assert(mergeDecision <= 0);
    }
    if (isPriorAccepted && isTracked)
        assert(mergeDecision <= 0);
}
