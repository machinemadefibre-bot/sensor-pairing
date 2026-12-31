#pragma once

/* Normalized projective least squares, h33 fixed at the tray centre.
   Partial pivoting rejects rank loss before division. */
static int tray_wrk_solve_equation(double bor_equationSystem[8][9]) {
    for (int columnIndex_elem = 0; columnIndex_elem < 8; columnIndex_elem++) {
        int pivotIndex_elem = columnIndex_elem;
        for (int rowIndex_elem = columnIndex_elem + 1; rowIndex_elem < 8; rowIndex_elem++)
            if (fabs(bor_equationSystem[rowIndex_elem][columnIndex_elem]) >
                fabs(bor_equationSystem[pivotIndex_elem][columnIndex_elem]))
                pivotIndex_elem = rowIndex_elem;
        double divisor = bor_equationSystem[pivotIndex_elem][columnIndex_elem];
        if (!(fabs(divisor) > 1e-12))
            return 0;
        for (int coefficientIndex_elem = columnIndex_elem; coefficientIndex_elem < 9;
             coefficientIndex_elem++) {
            double temporary = bor_equationSystem[pivotIndex_elem][coefficientIndex_elem];
            bor_equationSystem[pivotIndex_elem][coefficientIndex_elem] =
                bor_equationSystem[columnIndex_elem][coefficientIndex_elem];
            bor_equationSystem[columnIndex_elem][coefficientIndex_elem] = temporary / divisor;
        }
        for (int rowIndex_elem = 0; rowIndex_elem < 8; rowIndex_elem++)
            if (rowIndex_elem != columnIndex_elem) {
                double factor = bor_equationSystem[rowIndex_elem][columnIndex_elem];
                for (int coefficientIndex_elem = columnIndex_elem; coefficientIndex_elem < 9;
                     coefficientIndex_elem++)
                    bor_equationSystem[rowIndex_elem][coefficientIndex_elem] -=
                        factor * bor_equationSystem[columnIndex_elem][coefficientIndex_elem];
            }
    }
    return 1;
}
/* For an orientation-preserving 2x2 matrix A the polar rotation is
   proportional to (A00+A11, A10-A01). The measured finder
   basis is J times the sticker rotation, up to local perspective and sampling error. Divide
   out the tray Jacobian's rotation, keeping unit scale. */
static vision_point tray_wrk_own_turnList[4];
static int tray_wrk_align_marker(int markerIndex_elem) {
    const vision_point *bor_measured_px = tray_wrk_own_observedLandmarkList_px[markerIndex_elem];
    vision_point horizontalAxis_px = vision_wrk_subtract_point(bor_measured_px[5], bor_measured_px[4]),
                 verticalAxis_px = vision_wrk_subtract_point(bor_measured_px[6], bor_measured_px[4]);
    if (!(vision_wrk_calculate_crossProduct(horizontalAxis_px, verticalAxis_px) > 0))
        return 0;
    vision_point basis_px = {horizontalAxis_px.horizontalCoordinate + verticalAxis_px.verticalCoordinate,
                             horizontalAxis_px.verticalCoordinate - verticalAxis_px.horizontalCoordinate};
    vision_point middle_px =
        vision_wrk_map_point_px(vision_wrk_own_metricCorner_mm[markerIndex_elem].horizontalCoordinate,
                                vision_wrk_own_metricCorner_mm[markerIndex_elem].verticalCoordinate);
    vision_point jacobianMatrix_px = {vision_wrk_projectionMatrix[0][0] -
                                          middle_px.horizontalCoordinate * vision_wrk_projectionMatrix[2][0] +
                                          vision_wrk_projectionMatrix[1][1] -
                                          middle_px.verticalCoordinate * vision_wrk_projectionMatrix[2][1],
                                      vision_wrk_projectionMatrix[1][0] -
                                          middle_px.verticalCoordinate * vision_wrk_projectionMatrix[2][0] -
                                          vision_wrk_projectionMatrix[0][1] +
                                          middle_px.horizontalCoordinate * vision_wrk_projectionMatrix[2][1]};
    vision_point orientation = {basis_px.horizontalCoordinate * jacobianMatrix_px.horizontalCoordinate +
                                    basis_px.verticalCoordinate * jacobianMatrix_px.verticalCoordinate,
                                vision_wrk_calculate_crossProduct(jacobianMatrix_px, basis_px)};
    double norm = hypot(orientation.horizontalCoordinate, orientation.verticalCoordinate);
    if (!(norm > 0 && isfinite(norm)))
        return 0;
    tray_wrk_own_turnList[markerIndex_elem] =
        (vision_point){orientation.horizontalCoordinate / norm, orientation.verticalCoordinate / norm};
    return 1;
}

static vision_point tray_wrk_get_reference_mm(int referenceMarkerIndex_elem, int referenceIndex_elem) {
    static const int own_octant[] = {0, 1, 2, 3, 0, 1, 3};
    int sideIndex_elem = own_octant[referenceIndex_elem];
    double half_mm = referenceIndex_elem < 4
                         ? .5 * tray_wrk_get_markerWidth_mm()
                         : .5 * tray_wrk_get_markerWidth_mm() *
                               (tray_wrk_own_moduleCount_module[referenceMarkerIndex_elem] - 7) /
                               tray_wrk_own_moduleCount_module[referenceMarkerIndex_elem];
    vision_point axis = tray_wrk_own_turnList[referenceMarkerIndex_elem];
    double horizontalDifference_mm = (sideIndex_elem == 1 || sideIndex_elem == 2) ? half_mm : -half_mm;
    double verticalDifference_mm = sideIndex_elem < 2 ? -half_mm : half_mm;
    return recovery_wrk_move_gridPoint_px(vision_wrk_own_metricCorner_mm[referenceMarkerIndex_elem], axis,
                                          (vision_point){-axis.verticalCoordinate, axis.horizontalCoordinate},
                                          horizontalDifference_mm, verticalDifference_mm);
}
static double tray_wrk_calculate_errorRatio(int referenceMarkerIndex_elem, int referenceIndex_elem,
                                            vision_point referenceTarget_mm) {
    vision_point fit_px = vision_wrk_map_point_px(referenceTarget_mm.horizontalCoordinate,
                                                  referenceTarget_mm.verticalCoordinate);
    vision_point difference_px = vision_wrk_subtract_point(
        fit_px, tray_wrk_own_observedLandmarkList_px[referenceMarkerIndex_elem][referenceIndex_elem]);
    /* One pixel of quantisation plus roughly one module. */
    double tolerance_px = 1 + sqrt(8.) * vision_wrk_own_observedMarkerList[referenceMarkerIndex_elem].radius /
                                  tray_wrk_own_moduleCount_module[referenceMarkerIndex_elem];
    return hypot(difference_px.horizontalCoordinate, difference_px.verticalCoordinate) / tolerance_px;
}
static int tray_wrk_fit_tray(void) {
    vision_point origin_mm = {(vision_wrk_own_metricCorner_mm[0].horizontalCoordinate +
                               vision_wrk_own_metricCorner_mm[2].horizontalCoordinate) *
                                  0.5,
                              (vision_wrk_own_metricCorner_mm[0].verticalCoordinate +
                               vision_wrk_own_metricCorner_mm[2].verticalCoordinate) *
                                  0.5};
    double extent_mm =
        hypot(origin_mm.horizontalCoordinate - vision_wrk_own_metricCorner_mm[0].horizontalCoordinate,
              origin_mm.verticalCoordinate - vision_wrk_own_metricCorner_mm[0].verticalCoordinate);
    double span_px = fmax(vision_wrk_width_px, vision_wrk_height_px);
    if (!(extent_mm > 0) || !vision_wrk_calibrate_projection())
        return 0;
    for (int passIdentifier_elem = 0; passIdentifier_elem < 4; passIdentifier_elem++) {
        for (int markIndex_elem = 0; markIndex_elem < 4; markIndex_elem++) {
            tray_wrk_own_turnList[markIndex_elem] = (vision_point){1, 0};
            if ((vision_wrk_cornerPresenceMask_bit & binding_get_cornerBit_bit(markIndex_elem)) &&
                !tray_wrk_align_marker(markIndex_elem))
                return 0;
        }
        double own_systemFit[8][9] = {{0}};
        for (int markIndex_elem = 0; markIndex_elem < 4; markIndex_elem++)
            if (vision_wrk_cornerPresenceMask_bit & binding_get_cornerBit_bit(markIndex_elem)) {
                for (int referencePointIndex_elem = 0; referencePointIndex_elem < 7;
                     referencePointIndex_elem++) {
                    vision_point target_mm =
                        tray_wrk_get_reference_mm(markIndex_elem, referencePointIndex_elem);
                    vision_point item_px =
                        tray_wrk_own_observedLandmarkList_px[markIndex_elem][referencePointIndex_elem];
                    double normalizedHorizontalCoordinate =
                               (target_mm.horizontalCoordinate - origin_mm.horizontalCoordinate) / extent_mm,
                           normalizedVerticalCoordinate =
                               (target_mm.verticalCoordinate - origin_mm.verticalCoordinate) / extent_mm;
                    double normalizedImageHorizontalCoordinate =
                               (item_px.horizontalCoordinate - vision_wrk_width_px * .5) / span_px,
                           normalizedImageVerticalCoordinate =
                               (item_px.verticalCoordinate - vision_wrk_height_px * .5) / span_px;
                    double own_rowNorm[2][9] = {
                        {normalizedHorizontalCoordinate, normalizedVerticalCoordinate, 1, 0, 0, 0,
                         -normalizedImageHorizontalCoordinate * normalizedHorizontalCoordinate,
                         -normalizedImageHorizontalCoordinate * normalizedVerticalCoordinate,
                         normalizedImageHorizontalCoordinate},
                        {0, 0, 0, normalizedHorizontalCoordinate, normalizedVerticalCoordinate, 1,
                         -normalizedImageVerticalCoordinate * normalizedHorizontalCoordinate,
                         -normalizedImageVerticalCoordinate * normalizedVerticalCoordinate,
                         normalizedImageVerticalCoordinate}};
                    /* The decoded grid corners share a fitted warp. Give the
                       independent finder measurements more weight. */
                    double weight = referencePointIndex_elem < 4 ? 1 : 4;
                    if (passIdentifier_elem) {
                        double residual = tray_wrk_calculate_errorRatio(markIndex_elem,
                                                                        referencePointIndex_elem, target_mm);
                        if (residual >= 2)
                            continue;
                        weight /= 1 + residual * residual * 4;
                    }
                    for (int rowIndex_elem = 0; rowIndex_elem < 8; rowIndex_elem++)
                        for (int columnIndex_elem = 0; columnIndex_elem < 9; columnIndex_elem++)
                            own_systemFit[rowIndex_elem][columnIndex_elem] +=
                                weight * (own_rowNorm[0][rowIndex_elem] * own_rowNorm[0][columnIndex_elem] +
                                          own_rowNorm[1][rowIndex_elem] * own_rowNorm[1][columnIndex_elem]);
                }
            }
        if (!tray_wrk_solve_equation(own_systemFit))
            return 0;
        vision_wrk_projectionMatrix[2][0] = own_systemFit[6][8] / extent_mm;
        vision_wrk_projectionMatrix[2][1] = own_systemFit[7][8] / extent_mm;
        vision_wrk_projectionMatrix[2][2] =
            1 - vision_wrk_projectionMatrix[2][0] * origin_mm.horizontalCoordinate -
            vision_wrk_projectionMatrix[2][1] * origin_mm.verticalCoordinate;
        for (int rowIndex_elem = 0; rowIndex_elem < 2; rowIndex_elem++) {
            double middle_px = (rowIndex_elem ? vision_wrk_height_px : vision_wrk_width_px) * .5;
            double *bor_axis = vision_wrk_projectionMatrix[rowIndex_elem];
            bor_axis[0] = own_systemFit[3 * rowIndex_elem][8] * span_px / extent_mm;
            bor_axis[1] = own_systemFit[3 * rowIndex_elem + 1][8] * span_px / extent_mm;
            bor_axis[2] = own_systemFit[3 * rowIndex_elem + 2][8] * span_px -
                          bor_axis[0] * origin_mm.horizontalCoordinate -
                          bor_axis[1] * origin_mm.verticalCoordinate;
            for (int columnIndex_elem = 0; columnIndex_elem < 3; columnIndex_elem++)
                bor_axis[columnIndex_elem] += middle_px * vision_wrk_projectionMatrix[2][columnIndex_elem];
        }
    }
    /* Require local evidence at EACH decoded identity. Never remove a
       whole marker or synthesize a detection at the predicted position. */
    vision_point own_projected_px[4];
    for (int markIndex_elem = 0; markIndex_elem < 4; markIndex_elem++) {
        vision_point target_mm = vision_wrk_own_metricCorner_mm[markIndex_elem];
        if (!(vision_wrk_apply_affineTransform(vision_wrk_projectionMatrix[2], target_mm.horizontalCoordinate,
                                               target_mm.verticalCoordinate) > 0))
            return 0;
        own_projected_px[markIndex_elem] =
            vision_wrk_map_point_px(target_mm.horizontalCoordinate, target_mm.verticalCoordinate);
        if (!(vision_wrk_cornerPresenceMask_bit & binding_get_cornerBit_bit(markIndex_elem)))
            continue;
        int hitCount = 0;
        for (int referencePointIndex_elem = 0; referencePointIndex_elem < 7; referencePointIndex_elem++)
            hitCount += tray_wrk_calculate_errorRatio(
                            markIndex_elem, referencePointIndex_elem,
                            tray_wrk_get_reference_mm(markIndex_elem, referencePointIndex_elem)) < 2;
        if (hitCount < 5)
            return 0;
    }
    vision_matrix orientation;
    return vision_wrk_calculate_squareTransform(own_projected_px, orientation);
}

static void tray_wrk_get_region(vision_point estimate_px, double radius_px, double step) {
    double cropLeft_px = fmax(0, floor(estimate_px.horizontalCoordinate - radius_px)),
           cropTop_px = fmax(0, floor(estimate_px.verticalCoordinate - radius_px));
    double right_px = fmin(vision_wrk_width_px, ceil(estimate_px.horizontalCoordinate + radius_px)),
           bottom_px = fmin(vision_wrk_height_px, ceil(estimate_px.verticalCoordinate + radius_px));
    if (!(right_px - cropLeft_px >= 2 && bottom_px - cropTop_px >= 2))
        return;
    double cropScale =
        fmax(step, fmax(right_px - cropLeft_px, bottom_px - cropTop_px) / binding_maximumSamplingSide_px);
    int columnCount_px = (int)((right_px - cropLeft_px) / cropScale),
        lineCount_px = (int)((bottom_px - cropTop_px) / cropScale);
    uint8_t *bor_crop = vision_wrk_prepare_imageBuffer_bor_px(columnCount_px, lineCount_px, 1);
    if (!bor_crop) {
        vision_wrk_fatalError = -3;
        return;
    }
    vision_wrk_extract_region(bor_crop, (unsigned)cropLeft_px, (unsigned)cropTop_px, cropScale);
    vision_wrk_scan_marker(bor_crop, pixel_original, (unsigned)cropLeft_px, (unsigned)cropTop_px, cropScale);
    if (vision_wrk_fatalError)
        return;
    vision_wrk_extract_region(vision_wrk_own_workBuffer_px, (unsigned)cropLeft_px, (unsigned)cropTop_px,
                              cropScale);
    vision_wrk_scan_marker(quirc_begin(vision_wrk_own_decoder, NULL, NULL), pixel_localThreshold,
                           (unsigned)cropLeft_px, (unsigned)cropTop_px, cropScale);
}

/* The three finders on the nearest decoded symbol give two local axes.
   Extrapolation only selects a search window. No point from this estimate
   is used by the actual homography or by the viewfinder. */
static void tray_wrk_search_neighbor(void) {
    for (int missingIndex_elem = 0; missingIndex_elem < 4 && !vision_wrk_fatalError; missingIndex_elem++) {
        if (vision_wrk_cornerPresenceMask_bit & binding_get_cornerBit_bit(missingIndex_elem))
            continue;
        double best_mm = INFINITY;
        int nearestIdentifier_elem = -1;
        for (int markerIndex_elem = 0; markerIndex_elem < 4; markerIndex_elem++)
            if (vision_wrk_cornerPresenceMask_bit & binding_get_cornerBit_bit(markerIndex_elem)) {
                vision_point delta_mm =
                    vision_wrk_subtract_point(vision_wrk_own_metricCorner_mm[missingIndex_elem],
                                              vision_wrk_own_metricCorner_mm[markerIndex_elem]);
                double distance_mm = hypot(delta_mm.horizontalCoordinate, delta_mm.verticalCoordinate);
                if (distance_mm < best_mm) {
                    nearestIdentifier_elem = markerIndex_elem;
                    best_mm = distance_mm;
                }
            }
        if (nearestIdentifier_elem < 0)
            continue;
        const vision_point *bor_landmark_px = tray_wrk_own_observedLandmarkList_px[nearestIdentifier_elem];
        vision_point horizontal_px = vision_wrk_subtract_point(bor_landmark_px[5], bor_landmark_px[4]),
                     vertical_px = vision_wrk_subtract_point(bor_landmark_px[6], bor_landmark_px[4]);
        vision_point physical_mm =
            vision_wrk_subtract_point(vision_wrk_own_metricCorner_mm[missingIndex_elem],
                                      vision_wrk_own_metricCorner_mm[nearestIdentifier_elem]);
        double span_mm = tray_wrk_get_markerWidth_mm() *
                         (tray_wrk_own_moduleCount_module[nearestIdentifier_elem] - 7) /
                         tray_wrk_own_moduleCount_module[nearestIdentifier_elem];
        vision_point estimated_px = recovery_wrk_move_gridPoint_px(
            vision_wrk_own_corner_px[nearestIdentifier_elem], horizontal_px, vertical_px,
            physical_mm.horizontalCoordinate / span_mm, physical_mm.verticalCoordinate / span_mm);
        double pitch_px = sqrt(8.) * vision_wrk_own_observedMarkerList[nearestIdentifier_elem].radius /
                          tray_wrk_own_moduleCount_module[nearestIdentifier_elem];
        double reach_px = (best_mm * .2 + tray_wrk_get_markerWidth_mm()) * pitch_px *
                          tray_wrk_own_moduleCount_module[nearestIdentifier_elem] /
                          tray_wrk_get_markerWidth_mm();
        tray_wrk_get_region(estimated_px, reach_px, fmax(.5, pitch_px / 5.));
    }
}
static void tray_wrk_revisit_landmark(int cropMarkIndex_elem) {
    vision_point target_mm = vision_wrk_own_metricCorner_mm[cropMarkIndex_elem],
                 estimate_px =
                     vision_wrk_map_point_px(target_mm.horizontalCoordinate, target_mm.verticalCoordinate);
    double radius_px = 0;
    for (int referencePointIndex_elem = 0; referencePointIndex_elem < 4; referencePointIndex_elem++) {
        vision_point item_mm = tray_wrk_get_reference_mm(cropMarkIndex_elem, referencePointIndex_elem);
        vision_point difference_px = vision_wrk_subtract_point(
            vision_wrk_map_point_px(item_mm.horizontalCoordinate, item_mm.verticalCoordinate), estimate_px);
        radius_px =
            fmax(radius_px, hypot(difference_px.horizontalCoordinate, difference_px.verticalCoordinate));
    }
    radius_px *= 3;
    tray_wrk_get_region(estimate_px, radius_px, 1.);
    if (!vision_wrk_fatalError && vision_wrk_cornerPresenceMask_bit != 15)
        tray_wrk_get_region(estimate_px, radius_px, .5);
}

static int tray_wrk_calibrate_tray(void) {
    if (!*tray_wrk_own_doorIdentifier_byte &&
        (vision_wrk_cornerPresenceMask_bit == 15 ||
         (!tray_wrk_faceSlotCount_elem && strncmp(vision_wrk_own_markerList_byte[0], "MOLD|12P_V1|", 12))))
        return vision_wrk_cornerPresenceMask_bit == 15 ? vision_wrk_calibrate_projection() : -1;
    if (__builtin_popcount(vision_wrk_cornerPresenceMask_bit) < 3)
        return -1;
    if (!tray_wrk_fit_tray())
        return 0;
    if (vision_wrk_cornerPresenceMask_bit != 15) {
        tray_wrk_revisit_landmark(__builtin_ctz(15u ^ vision_wrk_cornerPresenceMask_bit));
        if (vision_wrk_cornerPresenceMask_bit == 15 && !vision_wrk_fatalError)
            return tray_wrk_fit_tray();
    }
    return 1;
}
