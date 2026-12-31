#ifndef recovery_isHeaderIncluded
#define recovery_isHeaderIncluded

/* Coordinate (0,0) is the centre of the first module. The axes are the
   measured module vectors, so rotation and unequal scales are retained. */
typedef struct {
    vision_point origin, horizontalAxis, verticalAxis;
} recovery_moduleGrid;

static vision_point recovery_wrk_get_finderCenter_px(const struct quirc_capstone *bor_finderPattern) {
    vision_point center_px = {0};
    for (int cornerIndex_elem = 0; cornerIndex_elem < 4; cornerIndex_elem++) {
        center_px.horizontalCoordinate += .25 * bor_finderPattern->corners[cornerIndex_elem].x;
        center_px.verticalCoordinate += .25 * bor_finderPattern->corners[cornerIndex_elem].y;
    }
    return center_px;
}
static inline vision_point recovery_wrk_move_gridPoint_px(vision_point point_px, vision_point horizontalAxis,
                                                          vision_point verticalAxis,
                                                          double horizontalCoordinate_module,
                                                          double verticalCoordinate_module) {
    return (vision_point){
        point_px.horizontalCoordinate + horizontalCoordinate_module * horizontalAxis.horizontalCoordinate +
            verticalCoordinate_module * verticalAxis.horizontalCoordinate,
        point_px.verticalCoordinate + horizontalCoordinate_module * horizontalAxis.verticalCoordinate +
            verticalCoordinate_module * verticalAxis.verticalCoordinate};
}
static recovery_moduleGrid recovery_wrk_create_moduleGrid(const vision_point bor_finderCenter_px[3],
                                                          int gridWidth_module) {
    double moduleScale = 1. / (gridWidth_module - 7);
    vision_point horizontalAxis = {
        (bor_finderCenter_px[2].horizontalCoordinate - bor_finderCenter_px[1].horizontalCoordinate) *
            moduleScale,
        (bor_finderCenter_px[2].verticalCoordinate - bor_finderCenter_px[1].verticalCoordinate) *
            moduleScale};
    vision_point verticalAxis = {
        (bor_finderCenter_px[0].horizontalCoordinate - bor_finderCenter_px[1].horizontalCoordinate) *
            moduleScale,
        (bor_finderCenter_px[0].verticalCoordinate - bor_finderCenter_px[1].verticalCoordinate) *
            moduleScale};
    return (recovery_moduleGrid){
        recovery_wrk_move_gridPoint_px(bor_finderCenter_px[1], horizontalAxis, verticalAxis, -3, -3),
        horizontalAxis, verticalAxis};
}
static inline int recovery_wrk_get_cellLuminance(const recovery_moduleGrid *bor_moduleGrid,
                                                 const uint8_t *bor_source_px,
                                                 double horizontalCoordinate_module,
                                                 double verticalCoordinate_module) {
    vision_point point_px = recovery_wrk_move_gridPoint_px(
        bor_moduleGrid->origin, bor_moduleGrid->horizontalAxis, bor_moduleGrid->verticalAxis,
        horizontalCoordinate_module, verticalCoordinate_module);
    return pixel_sample_grayscalePixel(bor_source_px, vision_wrk_decoderWidth_px, vision_wrk_decoderHeight_px,
                                       point_px.horizontalCoordinate, point_px.verticalCoordinate);
}
static inline int recovery_wrk_get_ringIndex(int horizontalCoordinate_module, int verticalCoordinate_module) {
    int horizontalDifference_module = abs(horizontalCoordinate_module - 3),
        verticalDifference_module = abs(verticalCoordinate_module - 3);
    return horizontalDifference_module > verticalDifference_module ? horizontalDifference_module
                                                                   : verticalDifference_module;
}
static inline int recovery_wrk_is_whiteFinderCell(int horizontalCoordinate_module,
                                                  int verticalCoordinate_module) {
    int ringIndex_elem = recovery_wrk_get_ringIndex(horizontalCoordinate_module, verticalCoordinate_module);
    return ringIndex_elem == 2 || ringIndex_elem == 4;
}

/* Only the regular QR function patterns determine the fit. The three
   finders include their inward separator. Versions >=2 have an alignment
   pattern centred at (n-7,n-7), even if other alignment patterns exist. */
static int recovery_wrk_calculate_fitScore(const recovery_moduleGrid *bor_grid, const uint8_t *bor_source_px,
                                           int gridWidth_module) {
    int score = 0;
    for (int verticalCoordinate_module = 0; verticalCoordinate_module < 8; verticalCoordinate_module++)
        for (int horizontalCoordinate_module = 0; horizontalCoordinate_module < 8;
             horizontalCoordinate_module++) {
            int sum = recovery_wrk_get_cellLuminance(bor_grid, bor_source_px, horizontalCoordinate_module,
                                                     verticalCoordinate_module) +
                      recovery_wrk_get_cellLuminance(bor_grid, bor_source_px,
                                                     gridWidth_module - 1 - horizontalCoordinate_module,
                                                     verticalCoordinate_module) +
                      recovery_wrk_get_cellLuminance(bor_grid, bor_source_px, horizontalCoordinate_module,
                                                     gridWidth_module - 1 - verticalCoordinate_module);
            score += recovery_wrk_is_whiteFinderCell(horizontalCoordinate_module, verticalCoordinate_module)
                         ? sum
                         : -sum;
        }
    for (int positionIndex_elem = 8; positionIndex_elem < gridWidth_module - 8; positionIndex_elem++)
        score += (positionIndex_elem & 1 ? 1 : -1) *
                 (recovery_wrk_get_cellLuminance(bor_grid, bor_source_px, 6, positionIndex_elem) +
                  recovery_wrk_get_cellLuminance(bor_grid, bor_source_px, positionIndex_elem, 6));
    if (gridWidth_module > 21)
        for (int verticalCoordinate_module = 0; verticalCoordinate_module < 5; verticalCoordinate_module++)
            for (int horizontalCoordinate_module = 0; horizontalCoordinate_module < 5;
                 horizontalCoordinate_module++)
                score += (recovery_wrk_get_ringIndex(horizontalCoordinate_module + 1,
                                                     verticalCoordinate_module + 1) == 1
                              ? 1
                              : -1) *
                         recovery_wrk_get_cellLuminance(bor_grid, bor_source_px,
                                                        gridWidth_module - 9 + horizontalCoordinate_module,
                                                        gridWidth_module - 9 + verticalCoordinate_module);
    return score;
}
static recovery_moduleGrid recovery_wrk_refine_moduleGrid(vision_point bor_finderCenter_px[3],
                                                          int gridWidth_module,
                                                          const uint8_t *bor_source_px) {
    recovery_moduleGrid grid = recovery_wrk_create_moduleGrid(bor_finderCenter_px, gridWidth_module);
    int best = recovery_wrk_calculate_fitScore(&grid, bor_source_px, gridWidth_module);
    /* Search inside one module in decreasing steps. Each accepted
       displacement improves agreement with the fixed patterns. */
    for (double step = .5; step >= 1. / 32; step *= .5) {
        for (int finderIndex_elem = 0; finderIndex_elem < 3; finderIndex_elem++) {
            vision_point start = bor_finderCenter_px[finderIndex_elem], next = start;
            recovery_moduleGrid previousGrid = grid;
            for (int verticalCoordinate_module = -1; verticalCoordinate_module <= 1;
                 verticalCoordinate_module++)
                for (int horizontalCoordinate_module = -1; horizontalCoordinate_module <= 1;
                     horizontalCoordinate_module++) {
                    if (!horizontalCoordinate_module && !verticalCoordinate_module)
                        continue;
                    bor_finderCenter_px[finderIndex_elem] = recovery_wrk_move_gridPoint_px(
                        start, previousGrid.horizontalAxis, previousGrid.verticalAxis,
                        step * horizontalCoordinate_module, step * verticalCoordinate_module);
                    recovery_moduleGrid candidate =
                        recovery_wrk_create_moduleGrid(bor_finderCenter_px, gridWidth_module);
                    int score = recovery_wrk_calculate_fitScore(&candidate, bor_source_px, gridWidth_module);
                    if (score > best) {
                        best = score;
                        grid = candidate;
                        next = bor_finderCenter_px[finderIndex_elem];
                    }
                }
            bor_finderCenter_px[finderIndex_elem] = next;
        }
    }
    return grid;
}

/* Do not promote a geometric hypothesis unless the image supports every
   part of all three finders: dark centre, white ring and dark rim. */
static int recovery_wrk_has_finderPattern(const int *bor_levelMap, int gridWidth_module,
                                          int startHorizontalCoordinate_module,
                                          int startVerticalCoordinate_module, double threshold) {
    int own_vote[3] = {0};
    for (int verticalCoordinate_module = 0; verticalCoordinate_module < 7; verticalCoordinate_module++)
        for (int horizontalCoordinate_module = 0; horizontalCoordinate_module < 7;
             horizontalCoordinate_module++) {
            int ringIndex_elem =
                recovery_wrk_get_ringIndex(horizontalCoordinate_module, verticalCoordinate_module);
            int isDark =
                bor_levelMap[(startVerticalCoordinate_module + verticalCoordinate_module) * gridWidth_module +
                             startHorizontalCoordinate_module + horizontalCoordinate_module] < threshold;
            own_vote[ringIndex_elem < 2 ? 0 : ringIndex_elem - 1] += isDark == (ringIndex_elem != 2) ? 1 : -1;
        }
    return own_vote[0] > 0 && own_vote[1] > 0 && own_vote[2] > 0;
}
static int recovery_wrk_recover_code(vision_point bor_finderCenter_px[3], int gridWidth_module,
                                     const uint8_t *bor_source_px, struct quirc_code *bor_encodedSymbol,
                                     struct quirc_data *bor_decodedData) {
    recovery_moduleGrid grid =
        recovery_wrk_refine_moduleGrid(bor_finderCenter_px, gridWidth_module, bor_source_px);
    int own_levelMap[QUIRC_MAX_GRID_SIZE * QUIRC_MAX_GRID_SIZE];
    int own_contrast[QUIRC_MAX_GRID_SIZE * QUIRC_MAX_GRID_SIZE];
    /* Sample the central patch at the same offsets as the quirc fit.
       Square the sum to approximate linear light. The common divisor
       cancels during thresholding. 12*(9*255)^2 fits in a signed int. */
    for (int verticalCoordinate_module = 0; verticalCoordinate_module < gridWidth_module;
         verticalCoordinate_module++)
        for (int horizontalCoordinate_module = 0; horizontalCoordinate_module < gridWidth_module;
             horizontalCoordinate_module++) {
            int sum = 0;
            for (int secondIndex_elem = -1; secondIndex_elem <= 1; secondIndex_elem++)
                for (int positionIndex_elem = -1; positionIndex_elem <= 1; positionIndex_elem++)
                    sum += recovery_wrk_get_cellLuminance(
                        &grid, bor_source_px, horizontalCoordinate_module + positionIndex_elem * .2,
                        verticalCoordinate_module + secondIndex_elem * .2);
            own_levelMap[verticalCoordinate_module * gridWidth_module + horizontalCoordinate_module] =
                sum * sum;
        }
    /* Unsharp masking in module units, with replicated outer edges. */
    for (int verticalCoordinate_module = 0; verticalCoordinate_module < gridWidth_module;
         verticalCoordinate_module++)
        for (int horizontalCoordinate_module = 0; horizontalCoordinate_module < gridWidth_module;
             horizontalCoordinate_module++) {
            int positionIndex_elem =
                verticalCoordinate_module * gridWidth_module + horizontalCoordinate_module;
            int sum =
                own_levelMap[horizontalCoordinate_module ? positionIndex_elem - 1 : positionIndex_elem] +
                own_levelMap[horizontalCoordinate_module + 1 < gridWidth_module ? positionIndex_elem + 1
                                                                                : positionIndex_elem] +
                own_levelMap[verticalCoordinate_module ? positionIndex_elem - gridWidth_module
                                                       : positionIndex_elem] +
                own_levelMap[verticalCoordinate_module + 1 < gridWidth_module
                                 ? positionIndex_elem + gridWidth_module
                                 : positionIndex_elem];
            own_contrast[positionIndex_elem] = 12 * own_levelMap[positionIndex_elem] - 2 * sum;
        }
    double own_colorList[2] = {0};
    for (int verticalCoordinate_module = 0; verticalCoordinate_module < 8; verticalCoordinate_module++)
        for (int horizontalCoordinate_module = 0; horizontalCoordinate_module < 8;
             horizontalCoordinate_module++)
            own_colorList[recovery_wrk_is_whiteFinderCell(horizontalCoordinate_module,
                                                          verticalCoordinate_module)] +=
                own_contrast[verticalCoordinate_module * gridWidth_module + horizontalCoordinate_module] +
                own_contrast[verticalCoordinate_module * gridWidth_module + gridWidth_module - 1 -
                             horizontalCoordinate_module] +
                own_contrast[(gridWidth_module - 1 - verticalCoordinate_module) * gridWidth_module +
                             horizontalCoordinate_module];
    /* Each 8x8 finder and separator contains 33 dark and 31 white cells. */
    double black = own_colorList[0] / 99, white = own_colorList[1] / 93;
    double threshold = .5 * (black + white);
    if (white <= black || !recovery_wrk_has_finderPattern(own_contrast, gridWidth_module, 0, 0, threshold) ||
        !recovery_wrk_has_finderPattern(own_contrast, gridWidth_module, gridWidth_module - 7, 0, threshold) ||
        !recovery_wrk_has_finderPattern(own_contrast, gridWidth_module, 0, gridWidth_module - 7, threshold))
        return 0;

    memset(bor_encodedSymbol, 0, sizeof *bor_encodedSymbol);
    bor_encodedSymbol->size = gridWidth_module;
    for (int positionIndex_elem = 0; positionIndex_elem < gridWidth_module * gridWidth_module;
         positionIndex_elem++)
        bor_encodedSymbol->cell_bitmap[positionIndex_elem >> 3] |=
            (own_contrast[positionIndex_elem] < threshold) << (positionIndex_elem & 7);
    if (!vision_wrk_decode_moduleGrid(bor_encodedSymbol, bor_decodedData))
        return 0;
    for (int secondIndex_elem = 0; secondIndex_elem < 4; secondIndex_elem++) {
        vision_point corner_px = recovery_wrk_move_gridPoint_px(
            grid.origin, grid.horizontalAxis, grid.verticalAxis,
            ((secondIndex_elem == 1 || secondIndex_elem == 2) ? gridWidth_module : 0) - .5,
            (secondIndex_elem >= 2 ? gridWidth_module : 0) - .5);
        bor_encodedSymbol->corners[secondIndex_elem] = (struct quirc_point){
            lround(corner_px.horizontalCoordinate), lround(corner_px.verticalCoordinate)};
    }
    return 1;
}

/* Perspective estimates from individual softened finder rims may diverge.
   In a rectified area, build QR proposals from comparable finder widths
   and centre spacing. Reuse quirc's 20% neighbour tolerance. */
typedef struct {
    vision_point center_px;
    double width_px;
} recovery_finder;
static recovery_finder recovery_wrk_measure_finder_px(const struct quirc_capstone *bor_finderPattern) {
    double perimeter = 0;
    for (int positionIndex_elem = 0; positionIndex_elem < 4; positionIndex_elem++) {
        struct quirc_point firstCorner = bor_finderPattern->corners[positionIndex_elem],
                           secondCorner = bor_finderPattern->corners[(positionIndex_elem + 1) % 4];
        perimeter += hypot(secondCorner.x - firstCorner.x, secondCorner.y - firstCorner.y);
    }
    return (recovery_finder){recovery_wrk_get_finderCenter_px(bor_finderPattern), perimeter * .25 + 1};
}
/* A threshold changes finder proposals, but grayscale recovery depends
   only on the ordered BL/TL/TR centres, module count and unchanged work
   image. A new crop, scale or polarity gets a fresh list. */
typedef struct {
    unsigned rejectedGridCount_elem;
    int own_gridWidthList_module[QUIRC_MAX_CAPSTONES];
    vision_point own_centerList_px[QUIRC_MAX_CAPSTONES][3];
} recovery_rejectedGridList;

static int
recovery_wrk_match_finderPattern(const recovery_finder *bor_finderList, uint8_t *bor_usedFinderList,
                                 recovery_rejectedGridList *bor_failureList, int firstFinderIndex_elem,
                                 int secondFinderIndex_elem, struct quirc_code *bor_encodedSymbol,
                                 struct quirc_data *bor_decodedData, struct quirc_grid *bor_matchedGrid) {
    if (fabs(bor_finderList[firstFinderIndex_elem].width_px -
             bor_finderList[secondFinderIndex_elem].width_px) >
        .2 * fmax(bor_finderList[firstFinderIndex_elem].width_px,
                  bor_finderList[secondFinderIndex_elem].width_px))
        return 0;
    vision_point firstCenter_px = bor_finderList[firstFinderIndex_elem].center_px,
                 secondCenter_px = bor_finderList[secondFinderIndex_elem].center_px;
    vision_point segment_px = {secondCenter_px.horizontalCoordinate - firstCenter_px.horizontalCoordinate,
                               secondCenter_px.verticalCoordinate - firstCenter_px.verticalCoordinate},
                 normal_px = {-segment_px.verticalCoordinate, segment_px.horizontalCoordinate};
    double span_px = hypot(segment_px.horizontalCoordinate, segment_px.verticalCoordinate),
           widthSum_px = bor_finderList[firstFinderIndex_elem].width_px +
                         bor_finderList[secondFinderIndex_elem].width_px;
    /* The observed segment may be a diagonal or either leg. Each
       proposal must independently recover the third finder in gray. */
    vision_point own_proposedCenterList_px[] = {
        {(firstCenter_px.horizontalCoordinate + secondCenter_px.horizontalCoordinate -
          normal_px.horizontalCoordinate) *
             .5,
         (firstCenter_px.verticalCoordinate + secondCenter_px.verticalCoordinate -
          normal_px.verticalCoordinate) *
             .5},
        {firstCenter_px.horizontalCoordinate + normal_px.horizontalCoordinate,
         firstCenter_px.verticalCoordinate + normal_px.verticalCoordinate},
        {firstCenter_px.horizontalCoordinate - normal_px.horizontalCoordinate,
         firstCenter_px.verticalCoordinate - normal_px.verticalCoordinate}};
    for (int proposalIndex_elem = 0; proposalIndex_elem < 3; proposalIndex_elem++) {
        vision_point thirdCenter_px = own_proposedCenterList_px[proposalIndex_elem];
        if (!(thirdCenter_px.horizontalCoordinate >= 0 && thirdCenter_px.verticalCoordinate >= 0 &&
              thirdCenter_px.horizontalCoordinate < vision_wrk_decoderWidth_px &&
              thirdCenter_px.verticalCoordinate < vision_wrk_decoderHeight_px))
            continue;
        double armLength_px = proposalIndex_elem ? span_px : span_px * sqrt(.5);
        double estimatedGridWidth_module = 7 + 14 * armLength_px / widthSum_px;
        int gridWidth_module = 17 + 4 * (int)round((estimatedGridWidth_module - 17) * .25);
        if (gridWidth_module < 21 || gridWidth_module > QUIRC_MAX_GRID_SIZE)
            continue;
        double closestDistance_px = .2 * armLength_px;
        int thirdFinderIndex_elem = -1;
        for (int candidateFinderIndex_elem = 0;
             candidateFinderIndex_elem < vision_wrk_own_decoder->num_capstones; candidateFinderIndex_elem++) {
            if (candidateFinderIndex_elem == firstFinderIndex_elem ||
                candidateFinderIndex_elem == secondFinderIndex_elem ||
                bor_usedFinderList[candidateFinderIndex_elem])
                continue;
            double distance_px =
                hypot(thirdCenter_px.horizontalCoordinate -
                          bor_finderList[candidateFinderIndex_elem].center_px.horizontalCoordinate,
                      thirdCenter_px.verticalCoordinate -
                          bor_finderList[candidateFinderIndex_elem].center_px.verticalCoordinate);
            if (distance_px < closestDistance_px) {
                closestDistance_px = distance_px;
                thirdFinderIndex_elem = candidateFinderIndex_elem;
            }
        }
        if (bor_matchedGrid && thirdFinderIndex_elem < 0)
            continue;
        if (thirdFinderIndex_elem >= 0)
            thirdCenter_px = bor_finderList[thirdFinderIndex_elem].center_px;
        /* Use the same BL, TL, TR order for fitting and reporting. The
           third centre may be estimated only when decoding a device. */
        const vision_point own_centerList_px[3] = {firstCenter_px, secondCenter_px, thirdCenter_px};
        const int own_finderIndex_elem[3] = {firstFinderIndex_elem, secondFinderIndex_elem,
                                             thirdFinderIndex_elem};
        static const unsigned own_roleList[3][3] = {{0, 2, 1}, {2, 0, 1}, {1, 0, 2}};
        const unsigned *bor_order = own_roleList[proposalIndex_elem];
        vision_point own_pointList_px[3];
        for (int pointOrderIndex_elem = 0; pointOrderIndex_elem < 3; pointOrderIndex_elem++)
            own_pointList_px[pointOrderIndex_elem] = own_centerList_px[bor_order[pointOrderIndex_elem]];
        unsigned failureIndex_elem = 0;
        if (bor_failureList) {
            for (; failureIndex_elem < bor_failureList->rejectedGridCount_elem; failureIndex_elem++)
                if (bor_failureList->own_gridWidthList_module[failureIndex_elem] == gridWidth_module &&
                    !memcmp(bor_failureList->own_centerList_px[failureIndex_elem], own_pointList_px,
                            sizeof own_pointList_px))
                    break;
            if (failureIndex_elem < bor_failureList->rejectedGridCount_elem)
                continue;
            /* Refinement moves the centres. Save the originals, but
               commit them only on failure. Overflow just disables writes. */
            if (failureIndex_elem < QUIRC_MAX_CAPSTONES) {
                bor_failureList->own_gridWidthList_module[failureIndex_elem] = gridWidth_module;
                memcpy(bor_failureList->own_centerList_px[failureIndex_elem], own_pointList_px,
                       sizeof own_pointList_px);
            }
        }
        recovery_moduleGrid initial = recovery_wrk_create_moduleGrid(own_pointList_px, gridWidth_module);
        if (recovery_wrk_calculate_fitScore(&initial, vision_wrk_own_workBuffer_px, gridWidth_module) <= 0 ||
            !recovery_wrk_recover_code(own_pointList_px, gridWidth_module, vision_wrk_own_workBuffer_px,
                                       bor_encodedSymbol, bor_decodedData)) {
            if (bor_failureList && failureIndex_elem < QUIRC_MAX_CAPSTONES)
                bor_failureList->rejectedGridCount_elem++;
            continue;
        }
        if (bor_matchedGrid) {
            for (int finderOrderIndex_elem = 0; finderOrderIndex_elem < 3; finderOrderIndex_elem++)
                bor_matchedGrid->caps[finderOrderIndex_elem] =
                    own_finderIndex_elem[bor_order[finderOrderIndex_elem]];
            bor_matchedGrid->grid_size = gridWidth_module;
        }
        bor_usedFinderList[firstFinderIndex_elem] = bor_usedFinderList[secondFinderIndex_elem] = 1;
        if (thirdFinderIndex_elem >= 0)
            bor_usedFinderList[thirdFinderIndex_elem] = 1;
        return 1;
    }
    return 0;
}

#endif
