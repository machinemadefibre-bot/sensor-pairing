#include <math.h>
#include <string.h>

/* Per-instance staging area in doubles. The caller owns and round-trips
   the first 149 opaque doubles per session. Only changed (index 3) is
   set at creation for a first pass. Entries 0..24 are physical slots,
   25..28 are corner bits. Each stored row is status, multiplicity, x,y,r.
   Matrix at 149, 29 observation rows at 158. Each 12-double row has
   kind,multiplicity,x,y,r,guide,reserved,differentFromOld,
   reserved[4]. Outputs replace kind with payload change (-1 erase, 1
   replace), multiplicity with visibility (1 projected, 2 real), xyz
   with displayed point, guide flag and reserved with
   guide endpoints. Only the caller holds the actual payload strings. */
static double wrk_own_sessionBuffer[506];

double *liveTray_wrk_get_session_bor(void) {
    return wrk_own_sessionBuffer;
}

/* Session[0] records a registered tray, [1] a break in visual continuity.
   After a break the caller supplies only re-decoded device matches from
   a successful geometric fit. The tray coordinates survive a lost view. */
int liveTray_wrk_begin_frame(int localization, int isTracked, unsigned scannedMask_bit,
                             unsigned matchedMask_bit, int isCabinetMismatch) {
    int isVisible = (scannedMask_bit & matchedMask_bit) != 0;
    if (localization == -1) {
        wrk_own_sessionBuffer[1] = !isVisible;
        return 0;
    }
    if (localization == 1 && !isCabinetMismatch) {
        if (isTracked && (!wrk_own_sessionBuffer[0] || !isVisible)) {
            wrk_own_sessionBuffer[1] = 1;
            return -1;
        }
        wrk_own_sessionBuffer[1] = 0;
        return 1;
    }
    memset(wrk_own_sessionBuffer, 0, 3 * sizeof(double));
    memset(wrk_own_sessionBuffer + 4, 0, 145 * sizeof(double));
    if (localization == 1)
        return -2;
    return isTracked ? -1 : 1;
}

static int wrk_project_point(const double *bor_matrix, double sourceHorizontal, double sourceVertical,
                             double sourceRadius, double *bor_position) {
    double depth = bor_matrix[6] * sourceHorizontal + bor_matrix[7] * sourceVertical + bor_matrix[8];
    double projectedHorizontal =
        (bor_matrix[0] * sourceHorizontal + bor_matrix[1] * sourceVertical + bor_matrix[2]) / depth;
    double projectedVertical =
        (bor_matrix[3] * sourceHorizontal + bor_matrix[4] * sourceVertical + bor_matrix[5]) / depth;
    double projectedRadius = fabs(sourceRadius / (depth + bor_matrix[6] * sourceRadius)) *
                             hypot(bor_matrix[0] - projectedHorizontal * bor_matrix[6],
                                   bor_matrix[3] - projectedVertical * bor_matrix[6]);
    if (!isfinite(projectedHorizontal + projectedVertical + projectedRadius) || !(projectedRadius > 0))
        return 0;
    bor_position[0] = projectedHorizontal;
    bor_position[1] = projectedVertical;
    bor_position[2] = projectedRadius;
    return 1;
}

static void wrk_invert_matrix(const double *bor_matrix, double *bor_inverse) {
    for (int positionIndex_elem = 0; positionIndex_elem < 3; positionIndex_elem++)
        for (int columnIndex_elem = 0; columnIndex_elem < 3; columnIndex_elem++) {
            int firstRowIndex_elem = 3 * ((columnIndex_elem + 1) % 3),
                secondRowIndex_elem = 3 * ((columnIndex_elem + 2) % 3),
                firstColumnIndex_elem = (positionIndex_elem + 1) % 3,
                secondColumnIndex_elem = (positionIndex_elem + 2) % 3;
            bor_inverse[3 * positionIndex_elem + columnIndex_elem] =
                bor_matrix[firstRowIndex_elem + firstColumnIndex_elem] *
                    bor_matrix[secondRowIndex_elem + secondColumnIndex_elem] -
                bor_matrix[firstRowIndex_elem + secondColumnIndex_elem] *
                    bor_matrix[secondRowIndex_elem + firstColumnIndex_elem];
        }
}

/* The only irreversible state within a tray is multiple==1 (conflict).
   A measured replacement beats a guess. Tracked readings never move
   a previously established world coordinate. */
static int wrk_merge_observation(double *bor_slot, const double *bor_observation, int isMeasured,
                                 int isTracked) {
    if (bor_slot[1] == 1)
        return 0;
    if (bor_observation[1] == 1 || (bor_slot[0] == 1 && bor_observation[0] == 1 && bor_observation[7])) {
        bor_slot[0] = 2;
        bor_slot[1] = 1;
        return -1;
    }
    if (bor_slot[0] == 1 && (!isMeasured || isTracked))
        return 0;
    bor_slot[0] = isMeasured ? 1 : 2;
    bor_slot[1] = bor_observation[1];
    if (isMeasured)
        memcpy(bor_slot + 2, bor_observation + 8, 3 * sizeof(double));
    return bor_observation[0] == 1 ? 1 : -1;
}

/* Kind 1 is a decoded symbol, 2 a multiple, 3 a temporary crop,
   4 a measured corner. Resolve a tray change before merging any row.
   Result 1 prompts a swap, 2 enables review, 3 completes the frame. */
unsigned liveTray_wrk_project_frame_bit(void) {
    double *bor_projection = wrk_own_sessionBuffer + 149, own_inverse[9];
    wrk_invert_matrix(bor_projection, own_inverse);
    unsigned candidateMask_bit = 0;
    for (int positionIndex_elem = 0; positionIndex_elem < 29; positionIndex_elem++) {
        double *bor_observation = wrk_own_sessionBuffer + 158 + 12 * positionIndex_elem;
        double *bor_slot = wrk_own_sessionBuffer + 4 + 5 * positionIndex_elem;
        if (bor_observation[0] == 1 || bor_observation[0] == 4) {
            if (!wrk_project_point(own_inverse, bor_observation[2], bor_observation[3], bor_observation[4],
                                   bor_observation + 8))
                bor_observation[0] = 0;
            else if (positionIndex_elem < 25)
                candidateMask_bit |= 1u << positionIndex_elem;
        } else if (bor_observation[0] == 3 && wrk_own_sessionBuffer[3] && !bor_slot[0]) {
            double own_edge_mm[3];
            if (wrk_project_point(own_inverse, bor_observation[2], bor_observation[3], bor_observation[4],
                                  bor_observation + 8) &&
                wrk_project_point(own_inverse, bor_observation[2] + bor_observation[4], bor_observation[3],
                                  bor_observation[4], own_edge_mm)) {
                bor_observation[10] = own_edge_mm[0];
                bor_observation[11] = own_edge_mm[1];
                bor_observation[5] = 1;
            }
        }
    }
    return candidateMask_bit;
}

int liveTray_wrk_merge_frame(unsigned targetMask_bit, unsigned optionalMask_bit, unsigned acceptedMask_bit,
                             unsigned replacementMask_bit, int isTracked, int width_px, int height_px) {
    double *bor_projection = wrk_own_sessionBuffer + 149;
    int isTrayChanged = (acceptedMask_bit & replacementMask_bit) != 0;
    if (!wrk_own_sessionBuffer[3] && isTrayChanged) {
        memset(wrk_own_sessionBuffer + 4, 0, 125 * sizeof(double));
        wrk_own_sessionBuffer[3] = 1;
    } else
        isTrayChanged = 0;
    int isComplete = 1;
    unsigned mergedMask_bit = 0;
    for (int positionIndex_elem = 0; positionIndex_elem < 29; positionIndex_elem++) {
        unsigned slotMask_bit = 1u << positionIndex_elem;
        if (!(targetMask_bit & slotMask_bit))
            continue;
        double *bor_observation = wrk_own_sessionBuffer + 158 + 12 * positionIndex_elem,
               *bor_slot = wrk_own_sessionBuffer + 4 + 5 * positionIndex_elem;
        int isMeasured =
            bor_observation[0] == 4 || (bor_observation[0] == 1 && (acceptedMask_bit & slotMask_bit));
        int payloadChange = isTrayChanged && positionIndex_elem < 25 ? -1 : 0;
        if (bor_observation[0] == 1 || bor_observation[0] == 2 || bor_observation[0] == 4)
            payloadChange = wrk_merge_observation(bor_slot, bor_observation, isMeasured,
                                                  isTracked && positionIndex_elem < 25);
        bor_observation[5] = bor_observation[0] == 3 && bor_observation[5];
        bor_observation[0] = payloadChange;
        bor_observation[1] = 0;
        if (bor_slot[0] == 1) {
            mergedMask_bit |= slotMask_bit;
            if (isMeasured)
                bor_observation[1] = 2;
            else if (wrk_project_point(bor_projection, bor_slot[2], bor_slot[3], bor_slot[4],
                                       bor_observation + 2) &&
                     bor_observation[2] >= 0 && bor_observation[3] >= 0 && bor_observation[2] < width_px &&
                     bor_observation[3] < height_px)
                bor_observation[1] = 1;
        } else if (positionIndex_elem < 25 && (!(optionalMask_bit & slotMask_bit) || bor_slot[0]))
            isComplete = 0;
    }
    wrk_own_sessionBuffer[0] = 1;
    wrk_own_sessionBuffer[2] = mergedMask_bit;
    return !wrk_own_sessionBuffer[3] ? 1 : isComplete ? 3 : 2;
}
