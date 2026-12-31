/* The frame owns 90 doubles. Two row-major homographies map old
   sensor pixels to new ones and tray mm to old pixels. The last
   twenty-four triples hold unique visual anchors in tray_wrk_register_slotHint order.
   These coordinates select pixels only. They never become matches. */
double *motion_wrk_get_projection_bor(void) {
    return motion_wrk_own_projection;
}

static vision_point motion_wrk_project_point_px(const double *bor_matrix, vision_point position) {
    double depth = vision_wrk_apply_affineTransform(bor_matrix + 6, position.horizontalCoordinate,
                                                    position.verticalCoordinate);
    if (!(depth > 0))
        return (vision_point){NAN, NAN};
    return (vision_point){vision_wrk_apply_affineTransform(bor_matrix, position.horizontalCoordinate,
                                                           position.verticalCoordinate) /
                              depth,
                          vision_wrk_apply_affineTransform(bor_matrix + 3, position.horizontalCoordinate,
                                                           position.verticalCoordinate) /
                              depth};
}

static vision_point motion_wrk_predict_point_px(vision_point position, int isTray) {
    if (isTray)
        position = motion_wrk_project_point_px(motion_wrk_own_projection + 9, position);
    return motion_wrk_project_point_px(motion_wrk_own_projection, position);
}

/* Preserve all full-frame conflict checks. Rescue missing markers
   before the costlier full-frame retries. If still short of three
   corners, seek only registered identities not already observed. */
static void motion_wrk_search_region(void) {
    for (int referenceIndex_elem = -4;
         referenceIndex_elem < tray_wrk_referenceCount_elem &&
         __builtin_popcount(vision_wrk_cornerPresenceMask_bit) < 3 && !vision_wrk_fatalError;
         ++referenceIndex_elem) {
        vision_point center_mm;
        double radius_mm;
        if (referenceIndex_elem < 0) {
            if (vision_wrk_cornerPresenceMask_bit & binding_get_cornerBit_bit(-1 - referenceIndex_elem))
                continue;
            center_mm = vision_wrk_own_metricCorner_mm[-1 - referenceIndex_elem];
            radius_mm = tray_wrk_get_markerWidth_mm() / sqrt(8.);
        } else {
            if (tray_wrk_own_center_px[referenceIndex_elem].radius)
                continue;
            const double *bor_anchor_mm = motion_wrk_own_projection + 18 + 3 * referenceIndex_elem;
            center_mm = (vision_point){bor_anchor_mm[0], bor_anchor_mm[1]};
            radius_mm = bor_anchor_mm[2];
        }
        vision_point center_px = motion_wrk_predict_point_px(center_mm, 1);
        center_mm.horizontalCoordinate += radius_mm;
        vision_point edge_px = motion_wrk_predict_point_px(center_mm, 1);
        double reach_px = 3. * hypot(edge_px.horizontalCoordinate - center_px.horizontalCoordinate,
                                     edge_px.verticalCoordinate - center_px.verticalCoordinate);
        if (!(center_px.horizontalCoordinate >= 0 && center_px.horizontalCoordinate < vision_wrk_width_px &&
              center_px.verticalCoordinate >= 0 && center_px.verticalCoordinate < vision_wrk_height_px &&
              reach_px > 0 && isfinite(reach_px)))
            continue;
        tray_wrk_get_region(center_px, reach_px, 1.);
    }
}
