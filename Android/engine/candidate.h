/* A proposal is always separate from decoded observations. It carries
   no payload and cannot establish a slot, marker or calibration. */
static vision_detection candidate_wrk_proposal_px;
static int candidate_wrk_supportCount_elem;
const vision_detection *candidate_wrk_get_detection_bor(void) {
    return candidate_wrk_supportCount_elem >= 2 ? &candidate_wrk_proposal_px : NULL;
}

static void candidate_wrk_clear_state(void) {
    candidate_wrk_supportCount_elem = 0;
}

/* Solve H*(x,y,1) = z*(u,v,1) for a measured sensor point. The usual
   physical ray test runs on this result, never on the proposal centre. */
static vision_point candidate_wrk_unproject_point_mm(vision_point source_px) {
    vision_point horizontal = {vision_wrk_projectionMatrix[0][0] -
                                   source_px.horizontalCoordinate * vision_wrk_projectionMatrix[2][0],
                               vision_wrk_projectionMatrix[1][0] -
                                   source_px.verticalCoordinate * vision_wrk_projectionMatrix[2][0]};
    vision_point vertical = {vision_wrk_projectionMatrix[0][1] -
                                 source_px.horizontalCoordinate * vision_wrk_projectionMatrix[2][1],
                             vision_wrk_projectionMatrix[1][1] -
                                 source_px.verticalCoordinate * vision_wrk_projectionMatrix[2][1]};
    vision_point offset = {source_px.horizontalCoordinate * vision_wrk_projectionMatrix[2][2] -
                               vision_wrk_projectionMatrix[0][2],
                           source_px.verticalCoordinate * vision_wrk_projectionMatrix[2][2] -
                               vision_wrk_projectionMatrix[1][2]};
    double determinant = vision_wrk_calculate_crossProduct(horizontal, vertical);
    if (!determinant)
        return (vision_point){NAN, NAN};
    return (vision_point){vision_wrk_calculate_crossProduct(offset, vertical) / determinant,
                          vision_wrk_calculate_crossProduct(horizontal, offset) / determinant};
}

/* Work with undecoded finder centres, including incomplete QR grids.
   A lone finder guides a retry only. A decoded identity always wins.
   The diagonal between BL and TR locates the centre of a complete grid. */
static void candidate_wrk_collect_candidate(const recovery_finder *bor_finder_px,
                                            const uint8_t *bor_assigned_elem, double scale, double phase_px,
                                            double halfWidth, double halfHeight) {
    for (int firstIndex_elem = 0; firstIndex_elem < vision_wrk_own_decoder->num_capstones;
         firstIndex_elem++) {
        if (bor_assigned_elem[firstIndex_elem])
            continue;
        vision_point center_px = bor_finder_px[firstIndex_elem].center_px;
        double radius_px = bor_finder_px[firstIndex_elem].width_px;
        int supportCount_elem = 1;
        int gridIndex_elem = vision_wrk_own_decoder->capstones[firstIndex_elem].qr_grid;
        if (gridIndex_elem >= 0 && vision_wrk_own_decoder->grids[gridIndex_elem].grid_size >= 21) {
            const struct quirc_grid *bor_grid = vision_wrk_own_decoder->grids + gridIndex_elem;
            vision_point first_px =
                recovery_wrk_get_finderCenter_px(&vision_wrk_own_decoder->capstones[bor_grid->caps[0]]);
            vision_point second_px =
                recovery_wrk_get_finderCenter_px(&vision_wrk_own_decoder->capstones[bor_grid->caps[2]]);
            center_px = (vision_point){(first_px.horizontalCoordinate + second_px.horizontalCoordinate) * .5,
                                       (first_px.verticalCoordinate + second_px.verticalCoordinate) * .5};
            radius_px = .25 *
                        hypot(first_px.horizontalCoordinate - second_px.horizontalCoordinate,
                              first_px.verticalCoordinate - second_px.verticalCoordinate) *
                        bor_grid->grid_size / (bor_grid->grid_size - 7);
            supportCount_elem = 3;
        } else {
            for (int secondIndex_elem = 0; secondIndex_elem < firstIndex_elem; secondIndex_elem++) {
                if (bor_assigned_elem[secondIndex_elem])
                    continue;
                double width_px = bor_finder_px[secondIndex_elem].width_px;
                if (fabs(radius_px - width_px) > .2 * fmax(radius_px, width_px))
                    continue;
                vision_point second_px = bor_finder_px[secondIndex_elem].center_px;
                double diagonal_px = hypot(center_px.horizontalCoordinate - second_px.horizontalCoordinate,
                                           center_px.verticalCoordinate - second_px.verticalCoordinate);
                if (diagonal_px < .8 * (width_px + radius_px) ||
                    diagonal_px > (width_px + radius_px) * (QUIRC_MAX_GRID_SIZE - 7) * sqrt(.5) / 7)
                    continue;
                center_px =
                    (vision_point){(center_px.horizontalCoordinate + second_px.horizontalCoordinate) * .5,
                                   (center_px.verticalCoordinate + second_px.verticalCoordinate) * .5};
                radius_px = .25 * (diagonal_px + (width_px + radius_px) * .5) * sqrt(2.);
                supportCount_elem = 2;
                break;
            }
        }
        if (supportCount_elem <= candidate_wrk_supportCount_elem)
            continue;
        radius_px *= scale;
        if (tray_wrk_isCloseUp) {
            center_px.horizontalCoordinate *= scale;
            center_px.verticalCoordinate *= scale;
        } else {
            vision_point offset_mm = {
                (center_px.horizontalCoordinate + phase_px - vision_wrk_decoderWidth_px * .5) * scale,
                (center_px.verticalCoordinate + phase_px - vision_wrk_decoderHeight_px * .5) * scale};
            if (!volume_wrk_is_uniquePoint(offset_mm, halfWidth, halfHeight))
                continue;
            vision_point center_mm = {volume_wrk_origin_mm.horizontalCoordinate +
                                          offset_mm.horizontalCoordinate,
                                      volume_wrk_origin_mm.verticalCoordinate + offset_mm.verticalCoordinate};
            center_px = vision_wrk_map_point_px(center_mm.horizontalCoordinate, center_mm.verticalCoordinate);
            vision_point right_px = vision_wrk_map_point_px(center_mm.horizontalCoordinate + radius_px,
                                                            center_mm.verticalCoordinate);
            vision_point down_px = vision_wrk_map_point_px(center_mm.horizontalCoordinate,
                                                           center_mm.verticalCoordinate + radius_px);
            radius_px = fmax(hypot(right_px.horizontalCoordinate - center_px.horizontalCoordinate,
                                   right_px.verticalCoordinate - center_px.verticalCoordinate),
                             hypot(down_px.horizontalCoordinate - center_px.horizontalCoordinate,
                                   down_px.verticalCoordinate - center_px.verticalCoordinate));
        }
        if (!(center_px.horizontalCoordinate >= vision_wrk_sourceHorizontalCoordinate_px &&
              center_px.verticalCoordinate >= vision_wrk_sourceVerticalCoordinate_px &&
              center_px.horizontalCoordinate - vision_wrk_sourceHorizontalCoordinate_px <
                  vision_wrk_width_px &&
              center_px.verticalCoordinate - vision_wrk_sourceVerticalCoordinate_px < vision_wrk_height_px &&
              isfinite(radius_px) && radius_px > 0))
            continue;
        candidate_wrk_proposal_px =
            (vision_detection){center_px.horizontalCoordinate, center_px.verticalCoordinate, radius_px};
        candidate_wrk_supportCount_elem = supportCount_elem;
    }
}
