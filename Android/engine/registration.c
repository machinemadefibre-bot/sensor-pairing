#include <math.h>

/* Per-reader scratch in doubles. Poses occupy two row-major matrices.
   A fit uses the prior matrix and at most four markers plus twenty-four
   physical slots, each (world x,y,r, observed u,v). Both operations
   overwrite the first matrix only on success. No pointer escapes. */
static double wrk_own_observationBuffer[149];

double *registration_wrk_get_observation_bor(void) {
    return wrk_own_observationBuffer;
}

static int wrk_validate_matrix(const double *bor_matrix) {
    for (int positionIndex_elem = 0; positionIndex_elem < 9; positionIndex_elem++)
        if (!isfinite(bor_matrix[positionIndex_elem]))
            return 0;
    return 1;
}

/* Raw NV21 pixels. Both poses must belong to one sensor stream.
   K R(to) R(from)^T K^-1, with no display rotation or mirroring. */
int registration_wrk_compose_rotation(double width_px, double height_px, double focalLength_px) {
    double own_matrix[9] = {0};
    double centerHorizontal_px = width_px * .5, centerVertical_px = height_px * .5;
    for (int positionIndex_elem = 0; positionIndex_elem < 3; positionIndex_elem++) {
        double *bor_row = own_matrix + 3 * positionIndex_elem;
        for (int columnIndex_elem = 0; columnIndex_elem < 3; columnIndex_elem++)
            for (int componentIndex_elem = 0; componentIndex_elem < 3; componentIndex_elem++)
                bor_row[columnIndex_elem] +=
                    wrk_own_observationBuffer[9 + 3 * positionIndex_elem + componentIndex_elem] *
                    wrk_own_observationBuffer[3 * columnIndex_elem + componentIndex_elem];
        bor_row[0] /= focalLength_px;
        bor_row[1] /= focalLength_px;
        bor_row[2] -= bor_row[0] * centerHorizontal_px + bor_row[1] * centerVertical_px;
    }
    for (int positionIndex_elem = 0; positionIndex_elem < 3; positionIndex_elem++) {
        own_matrix[positionIndex_elem] = focalLength_px * own_matrix[positionIndex_elem] +
                                         centerHorizontal_px * own_matrix[6 + positionIndex_elem];
        own_matrix[3 + positionIndex_elem] = focalLength_px * own_matrix[3 + positionIndex_elem] +
                                             centerVertical_px * own_matrix[6 + positionIndex_elem];
    }
    if (!wrk_validate_matrix(own_matrix))
        return 0;
    for (int positionIndex_elem = 0; positionIndex_elem < 9; positionIndex_elem++)
        wrk_own_observationBuffer[positionIndex_elem] = own_matrix[positionIndex_elem];
    return 1;
}

typedef struct {
    double previousHorizontal_px, previousVertical_px, currentHorizontal_px, currentVertical_px, radius_px;
} observationPoint;
typedef struct {
    double scaledCosine, scaledSine, horizontalShift_px, verticalShift_px, scale;
} similarityTransform;

static double wrk_project_point(const double *bor_matrix, double horizontal_mm, double vertical_mm) {
    return bor_matrix[0] * horizontal_mm + bor_matrix[1] * vertical_mm + bor_matrix[2];
}

static observationPoint wrk_prepare_point_px(const double *bor_matrix, const double *bor_correspondence) {
    double horizontal_mm = bor_correspondence[0], edgeHorizontal_mm = horizontal_mm + bor_correspondence[2],
           vertical_mm = bor_correspondence[1];
    double depth = wrk_project_point(bor_matrix + 6, horizontal_mm, vertical_mm),
           edgeDepth = wrk_project_point(bor_matrix + 6, edgeHorizontal_mm, vertical_mm);
    observationPoint observation_px = {wrk_project_point(bor_matrix, horizontal_mm, vertical_mm) / depth,
                                       wrk_project_point(bor_matrix + 3, horizontal_mm, vertical_mm) / depth,
                                       bor_correspondence[3], bor_correspondence[4], 0};
    observation_px.radius_px =
        hypot(observation_px.previousHorizontal_px -
                  wrk_project_point(bor_matrix, edgeHorizontal_mm, vertical_mm) / edgeDepth,
              observation_px.previousVertical_px -
                  wrk_project_point(bor_matrix + 3, edgeHorizontal_mm, vertical_mm) / edgeDepth);
    return observation_px;
}

static similarityTransform wrk_fit_motion(const observationPoint *bor_observationList,
                                          unsigned selectedObservationMask_bit) {
    double previousHorizontalMean_px = 0, previousVerticalMean_px = 0, currentHorizontalMean_px = 0,
           currentVerticalMean_px = 0, dotProduct = 0, crossProduct = 0, squaredNorm = 0;
    int selectionCount_elem = 0;
    for (unsigned remainingObservationMask_bit = selectedObservationMask_bit; remainingObservationMask_bit;
         remainingObservationMask_bit &= remainingObservationMask_bit - 1) {
        const observationPoint *bor_observation =
            bor_observationList + __builtin_ctz(remainingObservationMask_bit);
        previousHorizontalMean_px += bor_observation->previousHorizontal_px;
        previousVerticalMean_px += bor_observation->previousVertical_px;
        currentHorizontalMean_px += bor_observation->currentHorizontal_px;
        currentVerticalMean_px += bor_observation->currentVertical_px;
        selectionCount_elem++;
    }
    previousHorizontalMean_px /= selectionCount_elem;
    previousVerticalMean_px /= selectionCount_elem;
    currentHorizontalMean_px /= selectionCount_elem;
    currentVerticalMean_px /= selectionCount_elem;
    for (unsigned remainingObservationMask_bit = selectedObservationMask_bit; remainingObservationMask_bit;
         remainingObservationMask_bit &= remainingObservationMask_bit - 1) {
        const observationPoint *bor_observation =
            bor_observationList + __builtin_ctz(remainingObservationMask_bit);
        double horizontalDifference_px = bor_observation->previousHorizontal_px - previousHorizontalMean_px,
               verticalDifference_px = bor_observation->previousVertical_px - previousVerticalMean_px;
        dotProduct +=
            horizontalDifference_px * (bor_observation->currentHorizontal_px - currentHorizontalMean_px) +
            verticalDifference_px * (bor_observation->currentVertical_px - currentVerticalMean_px);
        crossProduct +=
            horizontalDifference_px * (bor_observation->currentVertical_px - currentVerticalMean_px) -
            verticalDifference_px * (bor_observation->currentHorizontal_px - currentHorizontalMean_px);
        squaredNorm +=
            horizontalDifference_px * horizontalDifference_px + verticalDifference_px * verticalDifference_px;
    }
    double scaledCosine = dotProduct / squaredNorm, scaledSine = crossProduct / squaredNorm;
    return (similarityTransform){scaledCosine, scaledSine,
                                 currentHorizontalMean_px - scaledCosine * previousHorizontalMean_px +
                                     scaledSine * previousVerticalMean_px,
                                 currentVerticalMean_px - scaledSine * previousHorizontalMean_px -
                                     scaledCosine * previousVerticalMean_px,
                                 hypot(scaledCosine, scaledSine)};
}

static int wrk_matches_observation(similarityTransform motion, const observationPoint *bor_firstPoint) {
    return hypot(motion.scaledCosine * bor_firstPoint->previousHorizontal_px -
                     motion.scaledSine * bor_firstPoint->previousVertical_px + motion.horizontalShift_px -
                     bor_firstPoint->currentHorizontal_px,
                 motion.scaledSine * bor_firstPoint->previousHorizontal_px +
                     motion.scaledCosine * bor_firstPoint->previousVertical_px + motion.verticalShift_px -
                     bor_firstPoint->currentVertical_px) <= 1 + bor_firstPoint->radius_px * motion.scale;
}

/* Three non-collinear witnesses are necessary. Reversing a baseline has
   identical least-squares sums but its rounded strip test can differ. */
static int wrk_measure_stripSpan(const observationPoint *bor_observationList,
                                 unsigned selectedObservationMask_bit, const observationPoint *bor_firstPoint,
                                 const observationPoint *bor_secondPoint) {
    double horizontalDifference_px =
               bor_secondPoint->previousHorizontal_px - bor_firstPoint->previousHorizontal_px,
           verticalDifference_px = bor_secondPoint->previousVertical_px - bor_firstPoint->previousVertical_px,
           baseline_px = hypot(horizontalDifference_px, verticalDifference_px),
           radius_px = fmax(bor_firstPoint->radius_px, bor_secondPoint->radius_px);
    for (unsigned remainingObservationMask_bit = selectedObservationMask_bit; remainingObservationMask_bit;
         remainingObservationMask_bit &= remainingObservationMask_bit - 1) {
        const observationPoint *bor_observation =
            bor_observationList + __builtin_ctz(remainingObservationMask_bit);
        double stripArea = baseline_px * (bor_observation->radius_px + radius_px);
        if (fabs(horizontalDifference_px *
                     (bor_observation->previousVertical_px - bor_firstPoint->previousVertical_px) -
                 verticalDifference_px * (bor_observation->previousHorizontal_px -
                                          bor_firstPoint->previousHorizontal_px)) > stripArea ||
            fabs(horizontalDifference_px *
                     (bor_observation->previousVertical_px - bor_secondPoint->previousVertical_px) -
                 verticalDifference_px * (bor_observation->previousHorizontal_px -
                                          bor_secondPoint->previousHorizontal_px)) > stripArea)
            return 1;
    }
    return 0;
}

/* Every marker must agree. A tie between distinct largest majorities
   invalidates the estimate. A unanimous set can never acquire such a tie. */
int registration_wrk_continue_tray(int observationCount_elem, unsigned markerMask_bit) {
    if (observationCount_elem < 3 || observationCount_elem > 28)
        return 0;
    observationPoint own_observationList_px[28];
    for (int positionIndex_elem = 0; positionIndex_elem < observationCount_elem; positionIndex_elem++)
        own_observationList_px[positionIndex_elem] = wrk_prepare_point_px(
            wrk_own_observationBuffer, wrk_own_observationBuffer + 9 + 5 * positionIndex_elem);
    unsigned bestMask_bit = 0;
    int bestCount_elem = 0, isAmbiguous = 0;
    for (int positionIndex_elem = 0;
         positionIndex_elem < observationCount_elem && bestCount_elem < observationCount_elem;
         positionIndex_elem++)
        for (int columnIndex_elem = positionIndex_elem + 1;
             columnIndex_elem < observationCount_elem && bestCount_elem < observationCount_elem;
             columnIndex_elem++) {
            similarityTransform motion =
                wrk_fit_motion(own_observationList_px, (1u << positionIndex_elem) | (1u << columnIndex_elem));
            unsigned supportMask_bit = 0;
            for (int componentIndex_elem = 0; componentIndex_elem < observationCount_elem;
                 componentIndex_elem++)
                if (wrk_matches_observation(motion, own_observationList_px + componentIndex_elem))
                    supportMask_bit |= 1u << componentIndex_elem;
            int consensusCount_elem = __builtin_popcount(supportMask_bit);
            if (consensusCount_elem < 3 || consensusCount_elem < bestCount_elem ||
                consensusCount_elem * 2 <= observationCount_elem || (markerMask_bit & ~supportMask_bit))
                continue;
            if (!wrk_measure_stripSpan(own_observationList_px, supportMask_bit,
                                       own_observationList_px + positionIndex_elem,
                                       own_observationList_px + columnIndex_elem))
                continue;
            if (consensusCount_elem > bestCount_elem) {
                bestMask_bit = supportMask_bit;
                bestCount_elem = consensusCount_elem;
                isAmbiguous = 0;
            } else if (supportMask_bit != bestMask_bit)
                isAmbiguous = 1;
        }
    if (!bestMask_bit || isAmbiguous)
        return 0;
    similarityTransform refinedMotion = wrk_fit_motion(own_observationList_px, bestMask_bit);
    for (unsigned remainingObservationMask_bit = bestMask_bit; remainingObservationMask_bit;
         remainingObservationMask_bit &= remainingObservationMask_bit - 1)
        if (!wrk_matches_observation(refinedMotion,
                                     own_observationList_px + __builtin_ctz(remainingObservationMask_bit)))
            return 0;
    double own_matrix[9];
    for (int columnIndex_elem = 0; columnIndex_elem < 3; columnIndex_elem++) {
        own_matrix[columnIndex_elem] =
            refinedMotion.scaledCosine * wrk_own_observationBuffer[columnIndex_elem] -
            refinedMotion.scaledSine * wrk_own_observationBuffer[columnIndex_elem + 3] +
            refinedMotion.horizontalShift_px * wrk_own_observationBuffer[columnIndex_elem + 6];
        own_matrix[columnIndex_elem + 3] =
            refinedMotion.scaledSine * wrk_own_observationBuffer[columnIndex_elem] +
            refinedMotion.scaledCosine * wrk_own_observationBuffer[columnIndex_elem + 3] +
            refinedMotion.verticalShift_px * wrk_own_observationBuffer[columnIndex_elem + 6];
        own_matrix[columnIndex_elem + 6] = wrk_own_observationBuffer[columnIndex_elem + 6];
    }
    if (!wrk_validate_matrix(own_matrix))
        return 0;
    for (int positionIndex_elem = 0; positionIndex_elem < 9; positionIndex_elem++)
        wrk_own_observationBuffer[positionIndex_elem] = own_matrix[positionIndex_elem];
    return 1;
}
