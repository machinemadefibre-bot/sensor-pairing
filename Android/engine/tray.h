#pragma once

/* Normalized projective least squares, h33 fixed at the tray centre.
   Partial pivoting rejects rank loss before division. */
static int int_tray_wrk_solve_equation_x_x_int_x(double prm_tray_wrk_bor_dbl_ptrArr9_equation_equationSystem_x[8][9]) {
    for (int loc_tray_wrk_x_int_val_idx_column_elem = 0; loc_tray_wrk_x_int_val_idx_column_elem < 8;
         loc_tray_wrk_x_int_val_idx_column_elem++) {
        int loc_tray_wrk_x_int_val_idx_pivot_elem = loc_tray_wrk_x_int_val_idx_column_elem;
        for (int loc_tray_wrk_x_int_val_idx_row_elem = loc_tray_wrk_x_int_val_idx_column_elem + 1;
             loc_tray_wrk_x_int_val_idx_row_elem < 8; loc_tray_wrk_x_int_val_idx_row_elem++)
            if (fabs(prm_tray_wrk_bor_dbl_ptrArr9_equation_equationSystem_x[loc_tray_wrk_x_int_val_idx_row_elem]
                                                                         [loc_tray_wrk_x_int_val_idx_column_elem]) >
                fabs(prm_tray_wrk_bor_dbl_ptrArr9_equation_equationSystem_x[loc_tray_wrk_x_int_val_idx_pivot_elem]
                                                                         [loc_tray_wrk_x_int_val_idx_column_elem]))
                loc_tray_wrk_x_int_val_idx_pivot_elem = loc_tray_wrk_x_int_val_idx_row_elem;
        double loc_tray_wrk_x_dbl_val_value_divisor_x =
            prm_tray_wrk_bor_dbl_ptrArr9_equation_equationSystem_x[loc_tray_wrk_x_int_val_idx_pivot_elem]
                                                                [loc_tray_wrk_x_int_val_idx_column_elem];
        if (!(fabs(loc_tray_wrk_x_dbl_val_value_divisor_x) > 1e-12))
            return 0;
        for (int loc_tray_wrk_x_int_val_idx_columnIndex_elem = loc_tray_wrk_x_int_val_idx_column_elem;
             loc_tray_wrk_x_int_val_idx_columnIndex_elem < 9; loc_tray_wrk_x_int_val_idx_columnIndex_elem++) {
            double loc_tray_wrk_x_dbl_val_value_temporary_x =
                prm_tray_wrk_bor_dbl_ptrArr9_equation_equationSystem_x[loc_tray_wrk_x_int_val_idx_pivot_elem]
                                                                    [loc_tray_wrk_x_int_val_idx_columnIndex_elem];
            prm_tray_wrk_bor_dbl_ptrArr9_equation_equationSystem_x
                [loc_tray_wrk_x_int_val_idx_pivot_elem][loc_tray_wrk_x_int_val_idx_columnIndex_elem] =
                    prm_tray_wrk_bor_dbl_ptrArr9_equation_equationSystem_x[loc_tray_wrk_x_int_val_idx_column_elem]
                                                                        [loc_tray_wrk_x_int_val_idx_columnIndex_elem];
            prm_tray_wrk_bor_dbl_ptrArr9_equation_equationSystem_x[loc_tray_wrk_x_int_val_idx_column_elem]
                                                                [loc_tray_wrk_x_int_val_idx_columnIndex_elem] =
                                                                    loc_tray_wrk_x_dbl_val_value_temporary_x /
                                                                    loc_tray_wrk_x_dbl_val_value_divisor_x;
        }
        for (int loc_tray_wrk_x_int_val_idx_row_elem = 0; loc_tray_wrk_x_int_val_idx_row_elem < 8;
             loc_tray_wrk_x_int_val_idx_row_elem++)
            if (loc_tray_wrk_x_int_val_idx_row_elem != loc_tray_wrk_x_int_val_idx_column_elem) {
                double loc_tray_wrk_x_dbl_val_value_factor_x =
                    prm_tray_wrk_bor_dbl_ptrArr9_equation_equationSystem_x[loc_tray_wrk_x_int_val_idx_row_elem]
                                                                        [loc_tray_wrk_x_int_val_idx_column_elem];
                for (int loc_tray_wrk_x_int_val_idx_columnIndex_elem = loc_tray_wrk_x_int_val_idx_column_elem;
                     loc_tray_wrk_x_int_val_idx_columnIndex_elem < 9; loc_tray_wrk_x_int_val_idx_columnIndex_elem++)
                    prm_tray_wrk_bor_dbl_ptrArr9_equation_equationSystem_x[loc_tray_wrk_x_int_val_idx_row_elem]
                                                                        [loc_tray_wrk_x_int_val_idx_columnIndex_elem] -=
                        loc_tray_wrk_x_dbl_val_value_factor_x *
                        prm_tray_wrk_bor_dbl_ptrArr9_equation_equationSystem_x[loc_tray_wrk_x_int_val_idx_column_elem]
                                                                            [loc_tray_wrk_x_int_val_idx_columnIndex_elem];
            }
    }
    return 1;
}
/* For an orientation-preserving 2x2 matrix A the polar rotation is
   proportional to (A00+A11, A10-A01). The measured finder
   basis is J times the sticker rotation, up to local perspective and sampling error. Divide
   out the tray Jacobian's rotation, keeping unit scale. */
static file_vision_any_x_recPoint_val_als_point_x int_tray_wrk_own_point_arr4_rotation_turnList_x[4];
static int int_tray_wrk_align_marker_x_x_int_x(int prm_tray_wrk_x_int_val_idx_which_elem) {
    const file_vision_any_x_recPoint_val_als_point_x *loc_tray_wrk_bor_point_ptrC_in_measured_px =
        int_tray_wrk_own_point_arr4Arr7_geometry_observedLandmarkList_px[prm_tray_wrk_x_int_val_idx_which_elem];
    file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_axis_horizontalAxis_px = int_vision_wrk_subtract_point_x_x_point_x(loc_tray_wrk_bor_point_ptrC_in_measured_px[5],
                                                            loc_tray_wrk_bor_point_ptrC_in_measured_px[4]),
          loc_tray_wrk_x_point_val_axis_verticalAxis_px = int_vision_wrk_subtract_point_x_x_point_x(loc_tray_wrk_bor_point_ptrC_in_measured_px[6],
                                                            loc_tray_wrk_bor_point_ptrC_in_measured_px[4]);
    if (!(int_vision_wrk_calculate_crossProduct_x_x_dbl_x(loc_tray_wrk_x_point_val_axis_horizontalAxis_px, loc_tray_wrk_x_point_val_axis_verticalAxis_px) > 0))
        return 0;
    file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_axis_basis_px = {
        loc_tray_wrk_x_point_val_axis_horizontalAxis_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x + loc_tray_wrk_x_point_val_axis_verticalAxis_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x,
        loc_tray_wrk_x_point_val_axis_horizontalAxis_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x - loc_tray_wrk_x_point_val_axis_verticalAxis_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x};
    file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_position_middle_px =
        int_vision_wrk_map_point_x_x_point_px(int_vision_wrk_own_point_arr4_stat_metricCorner_mm[prm_tray_wrk_x_int_val_idx_which_elem].fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x, int_vision_wrk_own_point_arr4_stat_metricCorner_mm[prm_tray_wrk_x_int_val_idx_which_elem].fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
    file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_axis_jacobianMatrix_px = {
        int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[0][0] - loc_tray_wrk_x_point_val_position_middle_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x * int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][0] + int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[1][1] -
            loc_tray_wrk_x_point_val_position_middle_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x * int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][1],
        int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[1][0] - loc_tray_wrk_x_point_val_position_middle_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x * int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][0] - int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[0][1] +
            loc_tray_wrk_x_point_val_position_middle_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x * int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][1]};
    file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_axis_orientation_x = {
        loc_tray_wrk_x_point_val_axis_basis_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x * loc_tray_wrk_x_point_val_axis_jacobianMatrix_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
            loc_tray_wrk_x_point_val_axis_basis_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x * loc_tray_wrk_x_point_val_axis_jacobianMatrix_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x,
        int_vision_wrk_calculate_crossProduct_x_x_dbl_x(loc_tray_wrk_x_point_val_axis_jacobianMatrix_px, loc_tray_wrk_x_point_val_axis_basis_px)};
    double loc_tray_wrk_x_dbl_val_scale_norm_x =
        hypot(loc_tray_wrk_x_point_val_axis_orientation_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x, loc_tray_wrk_x_point_val_axis_orientation_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
    if (!(loc_tray_wrk_x_dbl_val_scale_norm_x > 0 && isfinite(loc_tray_wrk_x_dbl_val_scale_norm_x)))
        return 0;
    int_tray_wrk_own_point_arr4_rotation_turnList_x[prm_tray_wrk_x_int_val_idx_which_elem] =
        (file_vision_any_x_recPoint_val_als_point_x){loc_tray_wrk_x_point_val_axis_orientation_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x / loc_tray_wrk_x_dbl_val_scale_norm_x,
                loc_tray_wrk_x_point_val_axis_orientation_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x / loc_tray_wrk_x_dbl_val_scale_norm_x};
    return 1;
}

static file_vision_any_x_recPoint_val_als_point_x int_tray_wrk_get_reference_x_x_point_mm(int prm_tray_wrk_x_int_val_idx_referenceMarker_elem,
                                                                    int prm_tray_wrk_x_int_val_idx_referenceIndex_elem) {
    static const int loc_tray_wrk_own_int_arr7C_geometry_octant_x[] = {0, 1, 2, 3, 0, 1, 3};
    int loc_tray_wrk_x_int_val_idx_side_elem =
        loc_tray_wrk_own_int_arr7C_geometry_octant_x[prm_tray_wrk_x_int_val_idx_referenceIndex_elem];
    double loc_tray_wrk_x_dbl_val_position_half_mm =
        prm_tray_wrk_x_int_val_idx_referenceIndex_elem < 4
            ? .5 * ext_tray_wrk_get_markerWidth_x_x_dbl_mm()
            : .5 * ext_tray_wrk_get_markerWidth_x_x_dbl_mm() * (int_tray_wrk_own_int_arr4_size_moduleCount_module[prm_tray_wrk_x_int_val_idx_referenceMarker_elem] - 7) /
                  int_tray_wrk_own_int_arr4_size_moduleCount_module[prm_tray_wrk_x_int_val_idx_referenceMarker_elem];
    file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_vector_axis_x =
        int_tray_wrk_own_point_arr4_rotation_turnList_x[prm_tray_wrk_x_int_val_idx_referenceMarker_elem];
    double loc_tray_wrk_x_dbl_val_len_horizontalDifference_mm =
        (loc_tray_wrk_x_int_val_idx_side_elem == 1 || loc_tray_wrk_x_int_val_idx_side_elem == 2)
            ? loc_tray_wrk_x_dbl_val_position_half_mm
            : -loc_tray_wrk_x_dbl_val_position_half_mm;
    double loc_tray_wrk_x_dbl_val_len_verticalDifference_mm = loc_tray_wrk_x_int_val_idx_side_elem < 2
                                                               ? -loc_tray_wrk_x_dbl_val_position_half_mm
                                                               : loc_tray_wrk_x_dbl_val_position_half_mm;
    return int_recovery_wrk_move_gridPoint_x_x_point_px(int_vision_wrk_own_point_arr4_stat_metricCorner_mm[prm_tray_wrk_x_int_val_idx_referenceMarker_elem], loc_tray_wrk_x_point_val_vector_axis_x,
                   (file_vision_any_x_recPoint_val_als_point_x){-loc_tray_wrk_x_point_val_vector_axis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x, loc_tray_wrk_x_point_val_vector_axis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x},
                   loc_tray_wrk_x_dbl_val_len_horizontalDifference_mm, loc_tray_wrk_x_dbl_val_len_verticalDifference_mm);
}
static double int_tray_wrk_calculate_errorRatio_x_x_dbl_x(int prm_tray_wrk_x_int_val_idx_referenceMarker_elem,
                                                                      int prm_tray_wrk_x_int_val_idx_referenceIndex_elem,
                                                                      file_vision_any_x_recPoint_val_als_point_x prm_tray_wrk_x_point_val_position_referenceTarget_mm) {
    file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_position_fit_px =
        int_vision_wrk_map_point_x_x_point_px(prm_tray_wrk_x_point_val_position_referenceTarget_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x, prm_tray_wrk_x_point_val_position_referenceTarget_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
    file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_position_difference_px =
        int_vision_wrk_subtract_point_x_x_point_x(loc_tray_wrk_x_point_val_position_fit_px,
              int_tray_wrk_own_point_arr4Arr7_geometry_observedLandmarkList_px[prm_tray_wrk_x_int_val_idx_referenceMarker_elem]
                                                                             [prm_tray_wrk_x_int_val_idx_referenceIndex_elem]);
    /* One pixel of quantisation plus roughly one module. */
    double loc_tray_wrk_x_dbl_val_position_tolerance_px =
        1 + sqrt(8.) * int_vision_wrk_own_detection_arr4_stat_observedMarkerList_x[prm_tray_wrk_x_int_val_idx_referenceMarker_elem].fld_vision_wrk_x_dbl_val_dim_radius_x /
                int_tray_wrk_own_int_arr4_size_moduleCount_module[prm_tray_wrk_x_int_val_idx_referenceMarker_elem];
    return hypot(loc_tray_wrk_x_point_val_position_difference_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x, loc_tray_wrk_x_point_val_position_difference_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x) /
           loc_tray_wrk_x_dbl_val_position_tolerance_px;
}
static int int_tray_wrk_fit_tray_x_x_int_x(void) {
    file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_position_origin_mm = {(int_vision_wrk_own_point_arr4_stat_metricCorner_mm[0].fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x + int_vision_wrk_own_point_arr4_stat_metricCorner_mm[2].fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x) * 0.5,
                                                                (int_vision_wrk_own_point_arr4_stat_metricCorner_mm[0].fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x + int_vision_wrk_own_point_arr4_stat_metricCorner_mm[2].fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x) * 0.5};
    double loc_tray_wrk_x_dbl_val_position_extent_mm =
        hypot(loc_tray_wrk_x_point_val_position_origin_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x - int_vision_wrk_own_point_arr4_stat_metricCorner_mm[0].fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
              loc_tray_wrk_x_point_val_position_origin_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x - int_vision_wrk_own_point_arr4_stat_metricCorner_mm[0].fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
    double loc_tray_wrk_x_dbl_val_position_span_px = fmax(int_vision_wrk_x_uint_val_dim_width_px, int_vision_wrk_x_uint_val_dim_height_px);
    if (!(loc_tray_wrk_x_dbl_val_position_extent_mm > 0) || !int_vision_wrk_calibrate_projection_x_x_int_x())
        return 0;
    for (int loc_tray_wrk_x_int_val_idx_passIdentifier_elem = 0; loc_tray_wrk_x_int_val_idx_passIdentifier_elem < 4;
         loc_tray_wrk_x_int_val_idx_passIdentifier_elem++) {
        for (int loc_tray_wrk_x_int_val_idx_mark_elem = 0; loc_tray_wrk_x_int_val_idx_mark_elem < 4;
             loc_tray_wrk_x_int_val_idx_mark_elem++) {
            int_tray_wrk_own_point_arr4_rotation_turnList_x[loc_tray_wrk_x_int_val_idx_mark_elem] = (file_vision_any_x_recPoint_val_als_point_x){1, 0};
            if ((int_vision_wrk_x_uint_val_mask_cornerPresence_bit & ext_binding_call_get_cornerBit_x_x_uint_bit(loc_tray_wrk_x_int_val_idx_mark_elem)) &&
                !int_tray_wrk_align_marker_x_x_int_x(loc_tray_wrk_x_int_val_idx_mark_elem))
                return 0;
        }
        double loc_tray_wrk_own_dbl_arr8Arr9_system_systemFit_x[8][9] = {{0}};
        for (int loc_tray_wrk_x_int_val_idx_mark_elem = 0; loc_tray_wrk_x_int_val_idx_mark_elem < 4;
             loc_tray_wrk_x_int_val_idx_mark_elem++)
            if (int_vision_wrk_x_uint_val_mask_cornerPresence_bit & ext_binding_call_get_cornerBit_x_x_uint_bit(loc_tray_wrk_x_int_val_idx_mark_elem)) {
                for (int loc_tray_wrk_x_int_val_idx_rowIndex_elem = 0; loc_tray_wrk_x_int_val_idx_rowIndex_elem < 7;
                     loc_tray_wrk_x_int_val_idx_rowIndex_elem++) {
                    file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_position_target_mm =
                        int_tray_wrk_get_reference_x_x_point_mm(loc_tray_wrk_x_int_val_idx_mark_elem,
                                                                               loc_tray_wrk_x_int_val_idx_rowIndex_elem);
                    file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_position_item_px =
                        int_tray_wrk_own_point_arr4Arr7_geometry_observedLandmarkList_px[loc_tray_wrk_x_int_val_idx_mark_elem]
                                                                                       [loc_tray_wrk_x_int_val_idx_rowIndex_elem];
                    double loc_tray_wrk_x_dbl_val_value_normalizedHorizontalCoordinate_x = (loc_tray_wrk_x_point_val_position_target_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
                                                                             loc_tray_wrk_x_point_val_position_origin_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x) /
                                                                            loc_tray_wrk_x_dbl_val_position_extent_mm,
                           loc_tray_wrk_x_dbl_val_value_normalizedVerticalCoordinate_x = (loc_tray_wrk_x_point_val_position_target_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x -
                                                                             loc_tray_wrk_x_point_val_position_origin_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x) /
                                                                            loc_tray_wrk_x_dbl_val_position_extent_mm;
                    double loc_tray_wrk_x_dbl_val_value_normalizedImageHorizontalCoordinate_x =
                               (loc_tray_wrk_x_point_val_position_item_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x - int_vision_wrk_x_uint_val_dim_width_px * .5) /
                               loc_tray_wrk_x_dbl_val_position_span_px,
                           loc_tray_wrk_x_dbl_val_value_normalizedImageVerticalCoordinate_x =
                               (loc_tray_wrk_x_point_val_position_item_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x - int_vision_wrk_x_uint_val_dim_height_px * .5) /
                               loc_tray_wrk_x_dbl_val_position_span_px;
                    double loc_tray_wrk_own_dbl_arr2Arr9_row_rowsNorm_x[2][9] = {
                        {loc_tray_wrk_x_dbl_val_value_normalizedHorizontalCoordinate_x, loc_tray_wrk_x_dbl_val_value_normalizedVerticalCoordinate_x, 1, 0, 0, 0,
                         -loc_tray_wrk_x_dbl_val_value_normalizedImageHorizontalCoordinate_x * loc_tray_wrk_x_dbl_val_value_normalizedHorizontalCoordinate_x,
                         -loc_tray_wrk_x_dbl_val_value_normalizedImageHorizontalCoordinate_x * loc_tray_wrk_x_dbl_val_value_normalizedVerticalCoordinate_x,
                         loc_tray_wrk_x_dbl_val_value_normalizedImageHorizontalCoordinate_x},
                        {0, 0, 0, loc_tray_wrk_x_dbl_val_value_normalizedHorizontalCoordinate_x, loc_tray_wrk_x_dbl_val_value_normalizedVerticalCoordinate_x, 1,
                         -loc_tray_wrk_x_dbl_val_value_normalizedImageVerticalCoordinate_x * loc_tray_wrk_x_dbl_val_value_normalizedHorizontalCoordinate_x,
                         -loc_tray_wrk_x_dbl_val_value_normalizedImageVerticalCoordinate_x * loc_tray_wrk_x_dbl_val_value_normalizedVerticalCoordinate_x,
                         loc_tray_wrk_x_dbl_val_value_normalizedImageVerticalCoordinate_x}};
                    /* The decoded grid corners share a fitted warp. Give the
                       independent finder measurements more weight. */
                    double loc_tray_wrk_x_dbl_val_value_weight_x = loc_tray_wrk_x_int_val_idx_rowIndex_elem < 4 ? 1 : 4;
                    if (loc_tray_wrk_x_int_val_idx_passIdentifier_elem) {
                        double loc_tray_wrk_x_dbl_val_value_residual_x =
                            int_tray_wrk_calculate_errorRatio_x_x_dbl_x(
                                loc_tray_wrk_x_int_val_idx_mark_elem, loc_tray_wrk_x_int_val_idx_rowIndex_elem,
                                loc_tray_wrk_x_point_val_position_target_mm);
                        if (loc_tray_wrk_x_dbl_val_value_residual_x >= 2)
                            continue;
                        loc_tray_wrk_x_dbl_val_value_weight_x /=
                            1 + loc_tray_wrk_x_dbl_val_value_residual_x *
                                    loc_tray_wrk_x_dbl_val_value_residual_x * 4;
                    }
                    for (int loc_tray_wrk_x_int_val_idx_row_elem = 0; loc_tray_wrk_x_int_val_idx_row_elem < 8;
                         loc_tray_wrk_x_int_val_idx_row_elem++)
                        for (int loc_tray_wrk_x_int_val_idx_column_elem = 0; loc_tray_wrk_x_int_val_idx_column_elem < 9;
                             loc_tray_wrk_x_int_val_idx_column_elem++)
                            loc_tray_wrk_own_dbl_arr8Arr9_system_systemFit_x[loc_tray_wrk_x_int_val_idx_row_elem]
                                                                                  [loc_tray_wrk_x_int_val_idx_column_elem] +=
                                loc_tray_wrk_x_dbl_val_value_weight_x *
                                (loc_tray_wrk_own_dbl_arr2Arr9_row_rowsNorm_x[0][loc_tray_wrk_x_int_val_idx_row_elem] *
                                     loc_tray_wrk_own_dbl_arr2Arr9_row_rowsNorm_x
                                         [0][loc_tray_wrk_x_int_val_idx_column_elem] +
                                 loc_tray_wrk_own_dbl_arr2Arr9_row_rowsNorm_x[1][loc_tray_wrk_x_int_val_idx_row_elem] *
                                     loc_tray_wrk_own_dbl_arr2Arr9_row_rowsNorm_x
                                         [1][loc_tray_wrk_x_int_val_idx_column_elem]);
                }
            }
        if (!int_tray_wrk_solve_equation_x_x_int_x(loc_tray_wrk_own_dbl_arr8Arr9_system_systemFit_x))
            return 0;
        int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][0] =
            loc_tray_wrk_own_dbl_arr8Arr9_system_systemFit_x[6][8] / loc_tray_wrk_x_dbl_val_position_extent_mm;
        int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][1] =
            loc_tray_wrk_own_dbl_arr8Arr9_system_systemFit_x[7][8] / loc_tray_wrk_x_dbl_val_position_extent_mm;
        int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][2] = 1 - int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][0] * loc_tray_wrk_x_point_val_position_origin_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
                        int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][1] * loc_tray_wrk_x_point_val_position_origin_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x;
        for (int loc_tray_wrk_x_int_val_idx_row_elem = 0; loc_tray_wrk_x_int_val_idx_row_elem < 2;
             loc_tray_wrk_x_int_val_idx_row_elem++) {
            double loc_tray_wrk_x_dbl_val_position_middle_px =
                (loc_tray_wrk_x_int_val_idx_row_elem ? int_vision_wrk_x_uint_val_dim_height_px : int_vision_wrk_x_uint_val_dim_width_px) * .5;
            double *loc_tray_wrk_bor_dbl_ptr_axis_axis_x = int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[loc_tray_wrk_x_int_val_idx_row_elem];
            loc_tray_wrk_bor_dbl_ptr_axis_axis_x[0] =
                loc_tray_wrk_own_dbl_arr8Arr9_system_systemFit_x[3 * loc_tray_wrk_x_int_val_idx_row_elem][8] *
                loc_tray_wrk_x_dbl_val_position_span_px / loc_tray_wrk_x_dbl_val_position_extent_mm;
            loc_tray_wrk_bor_dbl_ptr_axis_axis_x[1] =
                loc_tray_wrk_own_dbl_arr8Arr9_system_systemFit_x[3 * loc_tray_wrk_x_int_val_idx_row_elem + 1][8] *
                loc_tray_wrk_x_dbl_val_position_span_px / loc_tray_wrk_x_dbl_val_position_extent_mm;
            loc_tray_wrk_bor_dbl_ptr_axis_axis_x[2] =
                loc_tray_wrk_own_dbl_arr8Arr9_system_systemFit_x[3 * loc_tray_wrk_x_int_val_idx_row_elem + 2][8] *
                    loc_tray_wrk_x_dbl_val_position_span_px -
                loc_tray_wrk_bor_dbl_ptr_axis_axis_x[0] * loc_tray_wrk_x_point_val_position_origin_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
                loc_tray_wrk_bor_dbl_ptr_axis_axis_x[1] * loc_tray_wrk_x_point_val_position_origin_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x;
            for (int loc_tray_wrk_x_int_val_idx_column_elem = 0; loc_tray_wrk_x_int_val_idx_column_elem < 3;
                 loc_tray_wrk_x_int_val_idx_column_elem++)
                loc_tray_wrk_bor_dbl_ptr_axis_axis_x[loc_tray_wrk_x_int_val_idx_column_elem] +=
                    loc_tray_wrk_x_dbl_val_position_middle_px * int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][loc_tray_wrk_x_int_val_idx_column_elem];
        }
    }
    /* Require local evidence at EACH decoded identity. Never remove a
       whole marker or synthesize a detection at the predicted position. */
    file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_own_point_arr4_projection_projected_px[4];
    for (int loc_tray_wrk_x_int_val_idx_mark_elem = 0; loc_tray_wrk_x_int_val_idx_mark_elem < 4;
         loc_tray_wrk_x_int_val_idx_mark_elem++) {
        file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_position_target_mm = int_vision_wrk_own_point_arr4_stat_metricCorner_mm[loc_tray_wrk_x_int_val_idx_mark_elem];
        if (!(int_vision_wrk_apply_affineTransform_x_x_dbl_x(int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2], loc_tray_wrk_x_point_val_position_target_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
                     loc_tray_wrk_x_point_val_position_target_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x) > 0))
            return 0;
        loc_tray_wrk_own_point_arr4_projection_projected_px[loc_tray_wrk_x_int_val_idx_mark_elem] =
            int_vision_wrk_map_point_x_x_point_px(loc_tray_wrk_x_point_val_position_target_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x, loc_tray_wrk_x_point_val_position_target_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
        if (!(int_vision_wrk_x_uint_val_mask_cornerPresence_bit & ext_binding_call_get_cornerBit_x_x_uint_bit(loc_tray_wrk_x_int_val_idx_mark_elem)))
            continue;
        int loc_tray_wrk_x_int_val_size_hitCount_x = 0;
        for (int loc_tray_wrk_x_int_val_idx_rowIndex_elem = 0; loc_tray_wrk_x_int_val_idx_rowIndex_elem < 7;
             loc_tray_wrk_x_int_val_idx_rowIndex_elem++)
            loc_tray_wrk_x_int_val_size_hitCount_x +=
                int_tray_wrk_calculate_errorRatio_x_x_dbl_x(
                    loc_tray_wrk_x_int_val_idx_mark_elem, loc_tray_wrk_x_int_val_idx_rowIndex_elem,
                    int_tray_wrk_get_reference_x_x_point_mm(loc_tray_wrk_x_int_val_idx_mark_elem,
                                                                           loc_tray_wrk_x_int_val_idx_rowIndex_elem)) < 2;
        if (loc_tray_wrk_x_int_val_size_hitCount_x < 5)
            return 0;
    }
    file_vision_any_x_dbl_arr3Arr3_als_matrix_x loc_tray_wrk_x_matrix_val_basis_orientation_x;
    return int_vision_wrk_calculate_squareTransform_x_x_int_x(loc_tray_wrk_own_point_arr4_projection_projected_px,
                     loc_tray_wrk_x_matrix_val_basis_orientation_x);
}

static void int_tray_wrk_get_region_x_x_void_x(file_vision_any_x_recPoint_val_als_point_x prm_tray_wrk_x_point_val_center_estimate_px,
                                                       double prm_tray_wrk_x_dbl_val_size_radius_px,
                                                       double prm_tray_wrk_x_dbl_val_density_step_x) {
    double loc_tray_wrk_x_dbl_val_position_cropLeft_px =
               fmax(0, floor(prm_tray_wrk_x_point_val_center_estimate_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x - prm_tray_wrk_x_dbl_val_size_radius_px)),
           loc_tray_wrk_x_dbl_val_position_cropTop_px =
               fmax(0, floor(prm_tray_wrk_x_point_val_center_estimate_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x - prm_tray_wrk_x_dbl_val_size_radius_px));
    double loc_tray_wrk_x_dbl_val_position_right_px = fmin(
               int_vision_wrk_x_uint_val_dim_width_px, ceil(prm_tray_wrk_x_point_val_center_estimate_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x + prm_tray_wrk_x_dbl_val_size_radius_px)),
           loc_tray_wrk_x_dbl_val_position_bottom_px = fmin(
               int_vision_wrk_x_uint_val_dim_height_px, ceil(prm_tray_wrk_x_point_val_center_estimate_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x + prm_tray_wrk_x_dbl_val_size_radius_px));
    if (!(loc_tray_wrk_x_dbl_val_position_right_px - loc_tray_wrk_x_dbl_val_position_cropLeft_px >= 2 &&
          loc_tray_wrk_x_dbl_val_position_bottom_px - loc_tray_wrk_x_dbl_val_position_cropTop_px >= 2))
        return;
    double loc_tray_wrk_x_dbl_val_scale_cropScale_x =
        fmax(prm_tray_wrk_x_dbl_val_density_step_x,
             fmax(loc_tray_wrk_x_dbl_val_position_right_px - loc_tray_wrk_x_dbl_val_position_cropLeft_px,
                  loc_tray_wrk_x_dbl_val_position_bottom_px - loc_tray_wrk_x_dbl_val_position_cropTop_px) /
                 file_binding_any_x_int_val_cnst_maximumSamplingSide_px);
    int loc_tray_wrk_x_int_val_size_columnCount_px =
            (int)((loc_tray_wrk_x_dbl_val_position_right_px - loc_tray_wrk_x_dbl_val_position_cropLeft_px) /
                  loc_tray_wrk_x_dbl_val_scale_cropScale_x),
        loc_tray_wrk_x_int_val_size_lineCount_px =
            (int)((loc_tray_wrk_x_dbl_val_position_bottom_px - loc_tray_wrk_x_dbl_val_position_cropTop_px) /
                  loc_tray_wrk_x_dbl_val_scale_cropScale_x);
    uint8_t *loc_tray_wrk_bor_u8_ptr_region_crop_x =
        int_vision_wrk_prepare_imageBuffer_x_bor_u8Ptr_px(loc_tray_wrk_x_int_val_size_columnCount_px, loc_tray_wrk_x_int_val_size_lineCount_px, 1);
    if (!loc_tray_wrk_bor_u8_ptr_region_crop_x) {
        int_vision_wrk_x_int_val_err_fatalError_x = -3;
        return;
    }
    int_vision_wrk_extract_region_x_x_void_x(loc_tray_wrk_bor_u8_ptr_region_crop_x, (unsigned)loc_tray_wrk_x_dbl_val_position_cropLeft_px,
            (unsigned)loc_tray_wrk_x_dbl_val_position_cropTop_px, loc_tray_wrk_x_dbl_val_scale_cropScale_x);
    int_vision_wrk_scan_marker_x_x_void_x(
        loc_tray_wrk_bor_u8_ptr_region_crop_x, file_pixel_any_x_int_val_cnst_original_x, (unsigned)loc_tray_wrk_x_dbl_val_position_cropLeft_px,
        (unsigned)loc_tray_wrk_x_dbl_val_position_cropTop_px, loc_tray_wrk_x_dbl_val_scale_cropScale_x);
    if (int_vision_wrk_x_int_val_err_fatalError_x)
        return;
    int_vision_wrk_extract_region_x_x_void_x(int_vision_wrk_own_u8_ptr_stat_work_px, (unsigned)loc_tray_wrk_x_dbl_val_position_cropLeft_px,
            (unsigned)loc_tray_wrk_x_dbl_val_position_cropTop_px, loc_tray_wrk_x_dbl_val_scale_cropScale_x);
    int_vision_wrk_scan_marker_x_x_void_x(quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x, NULL, NULL), file_pixel_any_x_int_val_cnst_local_x, (unsigned)loc_tray_wrk_x_dbl_val_position_cropLeft_px,
                 (unsigned)loc_tray_wrk_x_dbl_val_position_cropTop_px,
                 loc_tray_wrk_x_dbl_val_scale_cropScale_x);
}

/* The three finders on the nearest decoded symbol give two local axes.
   Extrapolation only selects a search window. No point from this estimate
   is used by the actual homography or by the viewfinder. */
static void int_tray_wrk_search_neighbor_x_x_void_x(void) {
    for (int loc_tray_wrk_x_int_val_idx_missing_elem = 0; loc_tray_wrk_x_int_val_idx_missing_elem < 4 && !int_vision_wrk_x_int_val_err_fatalError_x;
         loc_tray_wrk_x_int_val_idx_missing_elem++) {
        if (int_vision_wrk_x_uint_val_mask_cornerPresence_bit & ext_binding_call_get_cornerBit_x_x_uint_bit(loc_tray_wrk_x_int_val_idx_missing_elem))
            continue;
        double loc_tray_wrk_x_dbl_val_distance_best_mm = INFINITY;
        int loc_tray_wrk_x_int_val_idx_nearestIdentifier_elem = -1;
        for (int loc_tray_wrk_x_int_val_idx_marker_elem = 0; loc_tray_wrk_x_int_val_idx_marker_elem < 4;
             loc_tray_wrk_x_int_val_idx_marker_elem++)
            if (int_vision_wrk_x_uint_val_mask_cornerPresence_bit & ext_binding_call_get_cornerBit_x_x_uint_bit(loc_tray_wrk_x_int_val_idx_marker_elem)) {
                file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_vector_delta_mm = int_vision_wrk_subtract_point_x_x_point_x(int_vision_wrk_own_point_arr4_stat_metricCorner_mm[loc_tray_wrk_x_int_val_idx_missing_elem],
                                                                              int_vision_wrk_own_point_arr4_stat_metricCorner_mm[loc_tray_wrk_x_int_val_idx_marker_elem]);
                double loc_tray_wrk_x_dbl_val_distance_distance_mm =
                    hypot(loc_tray_wrk_x_point_val_vector_delta_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x, loc_tray_wrk_x_point_val_vector_delta_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
                if (loc_tray_wrk_x_dbl_val_distance_distance_mm < loc_tray_wrk_x_dbl_val_distance_best_mm) {
                    loc_tray_wrk_x_int_val_idx_nearestIdentifier_elem = loc_tray_wrk_x_int_val_idx_marker_elem;
                    loc_tray_wrk_x_dbl_val_distance_best_mm = loc_tray_wrk_x_dbl_val_distance_distance_mm;
                }
            }
        if (loc_tray_wrk_x_int_val_idx_nearestIdentifier_elem < 0)
            continue;
        const file_vision_any_x_recPoint_val_als_point_x *loc_tray_wrk_bor_point_ptrC_landmark_landmark_px =
            int_tray_wrk_own_point_arr4Arr7_geometry_observedLandmarkList_px[loc_tray_wrk_x_int_val_idx_nearestIdentifier_elem];
        file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_vector_horizontal_px =
                  int_vision_wrk_subtract_point_x_x_point_x(loc_tray_wrk_bor_point_ptrC_landmark_landmark_px[5],
                        loc_tray_wrk_bor_point_ptrC_landmark_landmark_px[4]),
              loc_tray_wrk_x_point_val_vector_vertical_px =
                  int_vision_wrk_subtract_point_x_x_point_x(loc_tray_wrk_bor_point_ptrC_landmark_landmark_px[6],
                        loc_tray_wrk_bor_point_ptrC_landmark_landmark_px[4]);
        file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_vector_physical_mm =
            int_vision_wrk_subtract_point_x_x_point_x(int_vision_wrk_own_point_arr4_stat_metricCorner_mm[loc_tray_wrk_x_int_val_idx_missing_elem], int_vision_wrk_own_point_arr4_stat_metricCorner_mm[loc_tray_wrk_x_int_val_idx_nearestIdentifier_elem]);
        double loc_tray_wrk_x_dbl_val_distance_span_mm =
            ext_tray_wrk_get_markerWidth_x_x_dbl_mm() * (int_tray_wrk_own_int_arr4_size_moduleCount_module[loc_tray_wrk_x_int_val_idx_nearestIdentifier_elem] - 7) /
            int_tray_wrk_own_int_arr4_size_moduleCount_module[loc_tray_wrk_x_int_val_idx_nearestIdentifier_elem];
        file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_vector_estimated_px =
            int_recovery_wrk_move_gridPoint_x_x_point_px(int_vision_wrk_own_point_arr4_stat_corner_px[loc_tray_wrk_x_int_val_idx_nearestIdentifier_elem], loc_tray_wrk_x_point_val_vector_horizontal_px,
                    loc_tray_wrk_x_point_val_vector_vertical_px,
                    loc_tray_wrk_x_point_val_vector_physical_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x / loc_tray_wrk_x_dbl_val_distance_span_mm,
                    loc_tray_wrk_x_point_val_vector_physical_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x / loc_tray_wrk_x_dbl_val_distance_span_mm);
        double loc_tray_wrk_x_dbl_val_distance_pitch_px =
            sqrt(8.) * int_vision_wrk_own_detection_arr4_stat_observedMarkerList_x[loc_tray_wrk_x_int_val_idx_nearestIdentifier_elem].fld_vision_wrk_x_dbl_val_dim_radius_x /
            int_tray_wrk_own_int_arr4_size_moduleCount_module[loc_tray_wrk_x_int_val_idx_nearestIdentifier_elem];
        double loc_tray_wrk_x_dbl_val_distance_reach_px =
            (loc_tray_wrk_x_dbl_val_distance_best_mm * .2 + ext_tray_wrk_get_markerWidth_x_x_dbl_mm()) * loc_tray_wrk_x_dbl_val_distance_pitch_px *
            int_tray_wrk_own_int_arr4_size_moduleCount_module[loc_tray_wrk_x_int_val_idx_nearestIdentifier_elem] / ext_tray_wrk_get_markerWidth_x_x_dbl_mm();
        int_tray_wrk_get_region_x_x_void_x(loc_tray_wrk_x_point_val_vector_estimated_px,
                                                   loc_tray_wrk_x_dbl_val_distance_reach_px,
                                                   fmax(.5, loc_tray_wrk_x_dbl_val_distance_pitch_px / 5.));
    }
}
static void int_tray_wrk_revisit_landmark_x_x_void_x(int prm_tray_wrk_x_int_val_idx_cropMark_elem) {
    file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_position_target_mm = int_vision_wrk_own_point_arr4_stat_metricCorner_mm[prm_tray_wrk_x_int_val_idx_cropMark_elem],
          loc_tray_wrk_x_point_val_position_estimate_px =
              int_vision_wrk_map_point_x_x_point_px(loc_tray_wrk_x_point_val_position_target_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x, loc_tray_wrk_x_point_val_position_target_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
    double loc_tray_wrk_x_dbl_val_position_radius_px = 0;
    for (int loc_tray_wrk_x_int_val_idx_rowIndex_elem = 0; loc_tray_wrk_x_int_val_idx_rowIndex_elem < 4;
         loc_tray_wrk_x_int_val_idx_rowIndex_elem++) {
        file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_position_item_mm = int_tray_wrk_get_reference_x_x_point_mm(
            prm_tray_wrk_x_int_val_idx_cropMark_elem, loc_tray_wrk_x_int_val_idx_rowIndex_elem);
        file_vision_any_x_recPoint_val_als_point_x loc_tray_wrk_x_point_val_position_difference_px =
            int_vision_wrk_subtract_point_x_x_point_x(int_vision_wrk_map_point_x_x_point_px(loc_tray_wrk_x_point_val_position_item_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x, loc_tray_wrk_x_point_val_position_item_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x),
                  loc_tray_wrk_x_point_val_position_estimate_px);
        loc_tray_wrk_x_dbl_val_position_radius_px =
            fmax(loc_tray_wrk_x_dbl_val_position_radius_px,
                 hypot(loc_tray_wrk_x_point_val_position_difference_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x, loc_tray_wrk_x_point_val_position_difference_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x));
    }
    loc_tray_wrk_x_dbl_val_position_radius_px *= 3;
    int_tray_wrk_get_region_x_x_void_x(loc_tray_wrk_x_point_val_position_estimate_px,
                                               loc_tray_wrk_x_dbl_val_position_radius_px, 1.);
    if (!int_vision_wrk_x_int_val_err_fatalError_x && int_vision_wrk_x_uint_val_mask_cornerPresence_bit != 15)
        int_tray_wrk_get_region_x_x_void_x(loc_tray_wrk_x_point_val_position_estimate_px,
                                                   loc_tray_wrk_x_dbl_val_position_radius_px, .5);
}

static int int_tray_wrk_calibrate_tray_x_x_int_x(void) {
    if (!*int_tray_wrk_own_char_arr8897_identity_door_byte &&
        (int_vision_wrk_x_uint_val_mask_cornerPresence_bit == 15 ||
         (!int_tray_wrk_x_int_val_cnt_faceSlot_elem && strncmp(int_vision_wrk_own_char_arr4Arr8897_stat_markerList_byte[0],"MOLD|12P_V1|",12))))
        return int_vision_wrk_x_uint_val_mask_cornerPresence_bit == 15 ? int_vision_wrk_calibrate_projection_x_x_int_x() : -1;
    if (__builtin_popcount(int_vision_wrk_x_uint_val_mask_cornerPresence_bit) < 3)
        return -1;
    if (!int_tray_wrk_fit_tray_x_x_int_x())
        return 0;
    if (int_vision_wrk_x_uint_val_mask_cornerPresence_bit != 15) {
        int_tray_wrk_revisit_landmark_x_x_void_x(__builtin_ctz(15u ^ int_vision_wrk_x_uint_val_mask_cornerPresence_bit));
        if (int_vision_wrk_x_uint_val_mask_cornerPresence_bit == 15 && !int_vision_wrk_x_int_val_err_fatalError_x)
            return int_tray_wrk_fit_tray_x_x_int_x();
    }
    return 1;
}
