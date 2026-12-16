#pragma once

/* Normalized projective least squares, h33 fixed at the tray centre.
   Partial pivoting rejects rank loss before division. */
static int file_tray_worker_status_x_fnVal_int_solve_x(double arg_tray_worker_equations_borrow_ptrArr9_double_eq_x[8][9]) {
    for (int local_tray_worker_index_own_val_int_col_x = 0; local_tray_worker_index_own_val_int_col_x < 8;
         local_tray_worker_index_own_val_int_col_x++) {
        int local_tray_worker_index_own_val_int_pivot_x = local_tray_worker_index_own_val_int_col_x;
        for (int local_tray_worker_index_own_val_int_row_x = local_tray_worker_index_own_val_int_col_x + 1;
             local_tray_worker_index_own_val_int_row_x < 8; local_tray_worker_index_own_val_int_row_x++)
            if (fabs(arg_tray_worker_equations_borrow_ptrArr9_double_eq_x[local_tray_worker_index_own_val_int_row_x]
                                                                         [local_tray_worker_index_own_val_int_col_x]) >
                fabs(arg_tray_worker_equations_borrow_ptrArr9_double_eq_x[local_tray_worker_index_own_val_int_pivot_x]
                                                                         [local_tray_worker_index_own_val_int_col_x]))
                local_tray_worker_index_own_val_int_pivot_x = local_tray_worker_index_own_val_int_row_x;
        double local_tray_worker_value_own_val_double_divisor_x =
            arg_tray_worker_equations_borrow_ptrArr9_double_eq_x[local_tray_worker_index_own_val_int_pivot_x]
                                                                [local_tray_worker_index_own_val_int_col_x];
        if (!(fabs(local_tray_worker_value_own_val_double_divisor_x) > 1e-12))
            return 0;
        for (int local_tray_worker_index_own_val_int_jx_x = local_tray_worker_index_own_val_int_col_x;
             local_tray_worker_index_own_val_int_jx_x < 9; local_tray_worker_index_own_val_int_jx_x++) {
            double local_tray_worker_value_own_val_double_tmp_x =
                arg_tray_worker_equations_borrow_ptrArr9_double_eq_x[local_tray_worker_index_own_val_int_pivot_x]
                                                                    [local_tray_worker_index_own_val_int_jx_x];
            arg_tray_worker_equations_borrow_ptrArr9_double_eq_x
                [local_tray_worker_index_own_val_int_pivot_x][local_tray_worker_index_own_val_int_jx_x] =
                    arg_tray_worker_equations_borrow_ptrArr9_double_eq_x[local_tray_worker_index_own_val_int_col_x]
                                                                        [local_tray_worker_index_own_val_int_jx_x];
            arg_tray_worker_equations_borrow_ptrArr9_double_eq_x[local_tray_worker_index_own_val_int_col_x]
                                                                [local_tray_worker_index_own_val_int_jx_x] =
                                                                    local_tray_worker_value_own_val_double_tmp_x /
                                                                    local_tray_worker_value_own_val_double_divisor_x;
        }
        for (int local_tray_worker_index_own_val_int_row_x = 0; local_tray_worker_index_own_val_int_row_x < 8;
             local_tray_worker_index_own_val_int_row_x++)
            if (local_tray_worker_index_own_val_int_row_x != local_tray_worker_index_own_val_int_col_x) {
                double local_tray_worker_value_own_val_double_factor_x =
                    arg_tray_worker_equations_borrow_ptrArr9_double_eq_x[local_tray_worker_index_own_val_int_row_x]
                                                                        [local_tray_worker_index_own_val_int_col_x];
                for (int local_tray_worker_index_own_val_int_jx_x = local_tray_worker_index_own_val_int_col_x;
                     local_tray_worker_index_own_val_int_jx_x < 9; local_tray_worker_index_own_val_int_jx_x++)
                    arg_tray_worker_equations_borrow_ptrArr9_double_eq_x[local_tray_worker_index_own_val_int_row_x]
                                                                        [local_tray_worker_index_own_val_int_jx_x] -=
                        local_tray_worker_value_own_val_double_factor_x *
                        arg_tray_worker_equations_borrow_ptrArr9_double_eq_x[local_tray_worker_index_own_val_int_col_x]
                                                                            [local_tray_worker_index_own_val_int_jx_x];
            }
    }
    return 1;
}
/* For an orientation-preserving 2x2 matrix A the polar rotation is
   proportional to (A00+A11, A10-A01). The measured finder
   basis is J times the sticker rotation, up to local perspective and sampling error. Divide
   out the tray Jacobian's rotation, keeping unit scale. */
static Point file_tray_worker_rotation_own_arr4_Point_turns_x[4];
static int file_tray_worker_status_x_fnVal_int_alignMarker_x(int arg_tray_worker_index_own_val_int_which_x) {
    const Point *local_tray_worker_input_borrow_ptrConst_Point_measured_px =
        file_tray_worker_geometry_own_arr4x7_Point_observedLandmarks_px[arg_tray_worker_index_own_val_int_which_x];
    Point local_tray_worker_axis_own_val_Point_u_px = minus(local_tray_worker_input_borrow_ptrConst_Point_measured_px[5],
                                                            local_tray_worker_input_borrow_ptrConst_Point_measured_px[4]),
          local_tray_worker_axis_own_val_Point_v_px = minus(local_tray_worker_input_borrow_ptrConst_Point_measured_px[6],
                                                            local_tray_worker_input_borrow_ptrConst_Point_measured_px[4]);
    if (!(cross(local_tray_worker_axis_own_val_Point_u_px, local_tray_worker_axis_own_val_Point_v_px) > 0))
        return 0;
    Point local_tray_worker_axis_own_val_Point_basis_px = {
        local_tray_worker_axis_own_val_Point_u_px.x + local_tray_worker_axis_own_val_Point_v_px.y,
        local_tray_worker_axis_own_val_Point_u_px.y - local_tray_worker_axis_own_val_Point_v_px.x};
    Point local_tray_worker_position_own_val_Point_mid_px =
        map(metric[arg_tray_worker_index_own_val_int_which_x].x, metric[arg_tray_worker_index_own_val_int_which_x].y);
    Point local_tray_worker_axis_own_val_Point_jac_px = {
        project[0][0] - local_tray_worker_position_own_val_Point_mid_px.x * project[2][0] + project[1][1] -
            local_tray_worker_position_own_val_Point_mid_px.y * project[2][1],
        project[1][0] - local_tray_worker_position_own_val_Point_mid_px.y * project[2][0] - project[0][1] +
            local_tray_worker_position_own_val_Point_mid_px.x * project[2][1]};
    Point local_tray_worker_axis_own_val_Point_orientation_x = {
        local_tray_worker_axis_own_val_Point_basis_px.x * local_tray_worker_axis_own_val_Point_jac_px.x +
            local_tray_worker_axis_own_val_Point_basis_px.y * local_tray_worker_axis_own_val_Point_jac_px.y,
        cross(local_tray_worker_axis_own_val_Point_jac_px, local_tray_worker_axis_own_val_Point_basis_px)};
    double local_tray_worker_scale_own_val_double_norm_x =
        hypot(local_tray_worker_axis_own_val_Point_orientation_x.x, local_tray_worker_axis_own_val_Point_orientation_x.y);
    if (!(local_tray_worker_scale_own_val_double_norm_x > 0 && isfinite(local_tray_worker_scale_own_val_double_norm_x)))
        return 0;
    file_tray_worker_rotation_own_arr4_Point_turns_x[arg_tray_worker_index_own_val_int_which_x] =
        (Point){local_tray_worker_axis_own_val_Point_orientation_x.x / local_tray_worker_scale_own_val_double_norm_x,
                local_tray_worker_axis_own_val_Point_orientation_x.y / local_tray_worker_scale_own_val_double_norm_x};
    return 1;
}

static Point file_tray_worker_position_own_fnVal_Point_reference_mm(int arg_tray_worker_index_own_val_int_refMark_x,
                                                                    int arg_tray_worker_index_own_val_int_refIx_x) {
    static const int local_tray_worker_geometry_own_arr7_int_octant_x[] = {0, 1, 2, 3, 0, 1, 3};
    int local_tray_worker_index_own_val_int_side_x =
        local_tray_worker_geometry_own_arr7_int_octant_x[arg_tray_worker_index_own_val_int_refIx_x];
    double local_tray_worker_position_own_val_double_half_mm =
        arg_tray_worker_index_own_val_int_refIx_x < 4
            ? 10.0
            : 10.0 * (file_tray_worker_size_own_arr4_int_modules_x[arg_tray_worker_index_own_val_int_refMark_x] - 7) /
                  file_tray_worker_size_own_arr4_int_modules_x[arg_tray_worker_index_own_val_int_refMark_x];
    Point local_tray_worker_vector_own_val_Point_axis_x =
        file_tray_worker_rotation_own_arr4_Point_turns_x[arg_tray_worker_index_own_val_int_refMark_x];
    double local_tray_worker_length_own_val_double_dx_mm =
        (local_tray_worker_index_own_val_int_side_x == 1 || local_tray_worker_index_own_val_int_side_x == 2)
            ? local_tray_worker_position_own_val_double_half_mm
            : -local_tray_worker_position_own_val_double_half_mm;
    double local_tray_worker_length_own_val_double_dy_mm = local_tray_worker_index_own_val_int_side_x < 2
                                                               ? -local_tray_worker_position_own_val_double_half_mm
                                                               : local_tray_worker_position_own_val_double_half_mm;
    return shifted(metric[arg_tray_worker_index_own_val_int_refMark_x], local_tray_worker_vector_own_val_Point_axis_x,
                   (Point){-local_tray_worker_vector_own_val_Point_axis_x.y, local_tray_worker_vector_own_val_Point_axis_x.x},
                   local_tray_worker_length_own_val_double_dx_mm, local_tray_worker_length_own_val_double_dy_mm);
}
static double file_tray_worker_residual_own_fnVal_double_errorRatio_x(int arg_tray_worker_index_own_val_int_refMark_x,
                                                                      int arg_tray_worker_index_own_val_int_refIx_x,
                                                                      Point arg_tray_worker_position_own_val_Point_refTarget_mm) {
    Point local_tray_worker_position_own_val_Point_fit_px =
        map(arg_tray_worker_position_own_val_Point_refTarget_mm.x, arg_tray_worker_position_own_val_Point_refTarget_mm.y);
    Point local_tray_worker_position_own_val_Point_diff_px =
        minus(local_tray_worker_position_own_val_Point_fit_px,
              file_tray_worker_geometry_own_arr4x7_Point_observedLandmarks_px[arg_tray_worker_index_own_val_int_refMark_x]
                                                                             [arg_tray_worker_index_own_val_int_refIx_x]);
    /* One pixel of quantisation plus roughly one module. */
    double local_tray_worker_position_own_val_double_tolerance_px =
        1 + sqrt(8.) * markers_seen[arg_tray_worker_index_own_val_int_refMark_x].radius /
                file_tray_worker_size_own_arr4_int_modules_x[arg_tray_worker_index_own_val_int_refMark_x];
    return hypot(local_tray_worker_position_own_val_Point_diff_px.x, local_tray_worker_position_own_val_Point_diff_px.y) /
           local_tray_worker_position_own_val_double_tolerance_px;
}
static int file_tray_worker_status_x_fnVal_int_fitTray_x(void) {
    Point local_tray_worker_position_own_val_Point_origin_mm = {(metric[0].x + metric[2].x) * 0.5,
                                                                (metric[0].y + metric[2].y) * 0.5};
    double local_tray_worker_position_own_val_double_extent_mm =
        hypot(local_tray_worker_position_own_val_Point_origin_mm.x - metric[0].x,
              local_tray_worker_position_own_val_Point_origin_mm.y - metric[0].y);
    double local_tray_worker_position_own_val_double_span_px = fmax(width, height);
    if (!(local_tray_worker_position_own_val_double_extent_mm > 0) || !calibrate())
        return 0;
    for (int local_tray_worker_index_own_val_int_passId_x = 0; local_tray_worker_index_own_val_int_passId_x < 4;
         local_tray_worker_index_own_val_int_passId_x++) {
        for (int local_tray_worker_index_own_val_int_mark_x = 0; local_tray_worker_index_own_val_int_mark_x < 4;
             local_tray_worker_index_own_val_int_mark_x++) {
            file_tray_worker_rotation_own_arr4_Point_turns_x[local_tray_worker_index_own_val_int_mark_x] = (Point){1, 0};
            if ((count & corner_flag(local_tray_worker_index_own_val_int_mark_x)) &&
                !file_tray_worker_status_x_fnVal_int_alignMarker_x(local_tray_worker_index_own_val_int_mark_x))
                return 0;
        }
        double local_tray_worker_system_own_arr8x9_double_systemFit_x[8][9] = {{0}};
        for (int local_tray_worker_index_own_val_int_mark_x = 0; local_tray_worker_index_own_val_int_mark_x < 4;
             local_tray_worker_index_own_val_int_mark_x++)
            if (count & corner_flag(local_tray_worker_index_own_val_int_mark_x)) {
                for (int local_tray_worker_index_own_val_int_ix_x = 0; local_tray_worker_index_own_val_int_ix_x < 7;
                     local_tray_worker_index_own_val_int_ix_x++) {
                    Point local_tray_worker_position_own_val_Point_target_mm =
                        file_tray_worker_position_own_fnVal_Point_reference_mm(local_tray_worker_index_own_val_int_mark_x,
                                                                               local_tray_worker_index_own_val_int_ix_x);
                    Point local_tray_worker_position_own_val_Point_item_px =
                        file_tray_worker_geometry_own_arr4x7_Point_observedLandmarks_px[local_tray_worker_index_own_val_int_mark_x]
                                                                                       [local_tray_worker_index_own_val_int_ix_x];
                    double local_tray_worker_value_own_val_double_uNorm_x = (local_tray_worker_position_own_val_Point_target_mm.x -
                                                                             local_tray_worker_position_own_val_Point_origin_mm.x) /
                                                                            local_tray_worker_position_own_val_double_extent_mm,
                           local_tray_worker_value_own_val_double_vNorm_x = (local_tray_worker_position_own_val_Point_target_mm.y -
                                                                             local_tray_worker_position_own_val_Point_origin_mm.y) /
                                                                            local_tray_worker_position_own_val_double_extent_mm;
                    double local_tray_worker_value_own_val_double_xNorm_x =
                               (local_tray_worker_position_own_val_Point_item_px.x - width * .5) /
                               local_tray_worker_position_own_val_double_span_px,
                           local_tray_worker_value_own_val_double_yNorm_x =
                               (local_tray_worker_position_own_val_Point_item_px.y - height * .5) /
                               local_tray_worker_position_own_val_double_span_px;
                    double local_tray_worker_rows_own_arr2x9_double_rowsNorm_x[2][9] = {
                        {local_tray_worker_value_own_val_double_uNorm_x, local_tray_worker_value_own_val_double_vNorm_x, 1, 0, 0, 0,
                         -local_tray_worker_value_own_val_double_xNorm_x * local_tray_worker_value_own_val_double_uNorm_x,
                         -local_tray_worker_value_own_val_double_xNorm_x * local_tray_worker_value_own_val_double_vNorm_x,
                         local_tray_worker_value_own_val_double_xNorm_x},
                        {0, 0, 0, local_tray_worker_value_own_val_double_uNorm_x, local_tray_worker_value_own_val_double_vNorm_x, 1,
                         -local_tray_worker_value_own_val_double_yNorm_x * local_tray_worker_value_own_val_double_uNorm_x,
                         -local_tray_worker_value_own_val_double_yNorm_x * local_tray_worker_value_own_val_double_vNorm_x,
                         local_tray_worker_value_own_val_double_yNorm_x}};
                    /* The decoded grid corners share a fitted warp. Give the
                       independent finder measurements more weight. */
                    double local_tray_worker_value_own_val_double_weight_x = local_tray_worker_index_own_val_int_ix_x < 4 ? 1 : 4;
                    if (local_tray_worker_index_own_val_int_passId_x) {
                        double local_tray_worker_value_own_val_double_residual_x =
                            file_tray_worker_residual_own_fnVal_double_errorRatio_x(
                                local_tray_worker_index_own_val_int_mark_x, local_tray_worker_index_own_val_int_ix_x,
                                local_tray_worker_position_own_val_Point_target_mm);
                        if (local_tray_worker_value_own_val_double_residual_x >= 2)
                            continue;
                        local_tray_worker_value_own_val_double_weight_x /=
                            1 + local_tray_worker_value_own_val_double_residual_x *
                                    local_tray_worker_value_own_val_double_residual_x * 4;
                    }
                    for (int local_tray_worker_index_own_val_int_row_x = 0; local_tray_worker_index_own_val_int_row_x < 8;
                         local_tray_worker_index_own_val_int_row_x++)
                        for (int local_tray_worker_index_own_val_int_col_x = 0; local_tray_worker_index_own_val_int_col_x < 9;
                             local_tray_worker_index_own_val_int_col_x++)
                            local_tray_worker_system_own_arr8x9_double_systemFit_x[local_tray_worker_index_own_val_int_row_x]
                                                                                  [local_tray_worker_index_own_val_int_col_x] +=
                                local_tray_worker_value_own_val_double_weight_x *
                                (local_tray_worker_rows_own_arr2x9_double_rowsNorm_x[0][local_tray_worker_index_own_val_int_row_x] *
                                     local_tray_worker_rows_own_arr2x9_double_rowsNorm_x
                                         [0][local_tray_worker_index_own_val_int_col_x] +
                                 local_tray_worker_rows_own_arr2x9_double_rowsNorm_x[1][local_tray_worker_index_own_val_int_row_x] *
                                     local_tray_worker_rows_own_arr2x9_double_rowsNorm_x
                                         [1][local_tray_worker_index_own_val_int_col_x]);
                }
            }
        if (!file_tray_worker_status_x_fnVal_int_solve_x(local_tray_worker_system_own_arr8x9_double_systemFit_x))
            return 0;
        project[2][0] =
            local_tray_worker_system_own_arr8x9_double_systemFit_x[6][8] / local_tray_worker_position_own_val_double_extent_mm;
        project[2][1] =
            local_tray_worker_system_own_arr8x9_double_systemFit_x[7][8] / local_tray_worker_position_own_val_double_extent_mm;
        project[2][2] = 1 - project[2][0] * local_tray_worker_position_own_val_Point_origin_mm.x -
                        project[2][1] * local_tray_worker_position_own_val_Point_origin_mm.y;
        for (int local_tray_worker_index_own_val_int_row_x = 0; local_tray_worker_index_own_val_int_row_x < 2;
             local_tray_worker_index_own_val_int_row_x++) {
            double local_tray_worker_position_own_val_double_mid_px =
                (local_tray_worker_index_own_val_int_row_x ? height : width) * .5;
            double *local_tray_worker_axis_borrow_ptr_double_axis_x = project[local_tray_worker_index_own_val_int_row_x];
            local_tray_worker_axis_borrow_ptr_double_axis_x[0] =
                local_tray_worker_system_own_arr8x9_double_systemFit_x[3 * local_tray_worker_index_own_val_int_row_x][8] *
                local_tray_worker_position_own_val_double_span_px / local_tray_worker_position_own_val_double_extent_mm;
            local_tray_worker_axis_borrow_ptr_double_axis_x[1] =
                local_tray_worker_system_own_arr8x9_double_systemFit_x[3 * local_tray_worker_index_own_val_int_row_x + 1][8] *
                local_tray_worker_position_own_val_double_span_px / local_tray_worker_position_own_val_double_extent_mm;
            local_tray_worker_axis_borrow_ptr_double_axis_x[2] =
                local_tray_worker_system_own_arr8x9_double_systemFit_x[3 * local_tray_worker_index_own_val_int_row_x + 2][8] *
                    local_tray_worker_position_own_val_double_span_px -
                local_tray_worker_axis_borrow_ptr_double_axis_x[0] * local_tray_worker_position_own_val_Point_origin_mm.x -
                local_tray_worker_axis_borrow_ptr_double_axis_x[1] * local_tray_worker_position_own_val_Point_origin_mm.y;
            for (int local_tray_worker_index_own_val_int_col_x = 0; local_tray_worker_index_own_val_int_col_x < 3;
                 local_tray_worker_index_own_val_int_col_x++)
                local_tray_worker_axis_borrow_ptr_double_axis_x[local_tray_worker_index_own_val_int_col_x] +=
                    local_tray_worker_position_own_val_double_mid_px * project[2][local_tray_worker_index_own_val_int_col_x];
        }
    }
    /* Require local evidence at EACH decoded identity. Never remove a
       whole marker or synthesize a detection at the predicted position. */
    Point local_tray_worker_projection_own_arr4_Point_projected_px[4];
    for (int local_tray_worker_index_own_val_int_mark_x = 0; local_tray_worker_index_own_val_int_mark_x < 4;
         local_tray_worker_index_own_val_int_mark_x++) {
        Point local_tray_worker_position_own_val_Point_target_mm = metric[local_tray_worker_index_own_val_int_mark_x];
        if (!(affine(project[2], local_tray_worker_position_own_val_Point_target_mm.x,
                     local_tray_worker_position_own_val_Point_target_mm.y) > 0))
            return 0;
        local_tray_worker_projection_own_arr4_Point_projected_px[local_tray_worker_index_own_val_int_mark_x] =
            map(local_tray_worker_position_own_val_Point_target_mm.x, local_tray_worker_position_own_val_Point_target_mm.y);
        if (!(count & corner_flag(local_tray_worker_index_own_val_int_mark_x)))
            continue;
        int local_tray_worker_size_own_val_int_hits_x = 0;
        for (int local_tray_worker_index_own_val_int_ix_x = 0; local_tray_worker_index_own_val_int_ix_x < 7;
             local_tray_worker_index_own_val_int_ix_x++)
            local_tray_worker_size_own_val_int_hits_x +=
                file_tray_worker_residual_own_fnVal_double_errorRatio_x(
                    local_tray_worker_index_own_val_int_mark_x, local_tray_worker_index_own_val_int_ix_x,
                    file_tray_worker_position_own_fnVal_Point_reference_mm(local_tray_worker_index_own_val_int_mark_x,
                                                                           local_tray_worker_index_own_val_int_ix_x)) < 2;
        if (local_tray_worker_size_own_val_int_hits_x < 5)
            return 0;
    }
    Matrix local_tray_worker_basis_own_val_Matrix_orientation_x;
    return square_to(local_tray_worker_projection_own_arr4_Point_projected_px,
                     local_tray_worker_basis_own_val_Matrix_orientation_x);
}

static void file_tray_worker_search_x_fn_void_region_x(Point arg_tray_worker_center_own_val_Point_estimate_px,
                                                       double arg_tray_worker_size_own_val_double_radius_px,
                                                       double arg_tray_worker_density_own_val_double_step_x) {
    double local_tray_worker_position_own_val_double_cropLeft_px =
               fmax(0, floor(arg_tray_worker_center_own_val_Point_estimate_px.x - arg_tray_worker_size_own_val_double_radius_px)),
           local_tray_worker_position_own_val_double_cropTop_px =
               fmax(0, floor(arg_tray_worker_center_own_val_Point_estimate_px.y - arg_tray_worker_size_own_val_double_radius_px));
    double local_tray_worker_position_own_val_double_right_px = fmin(
               width, ceil(arg_tray_worker_center_own_val_Point_estimate_px.x + arg_tray_worker_size_own_val_double_radius_px)),
           local_tray_worker_position_own_val_double_bottom_px = fmin(
               height, ceil(arg_tray_worker_center_own_val_Point_estimate_px.y + arg_tray_worker_size_own_val_double_radius_px));
    if (!(local_tray_worker_position_own_val_double_right_px - local_tray_worker_position_own_val_double_cropLeft_px >= 2 &&
          local_tray_worker_position_own_val_double_bottom_px - local_tray_worker_position_own_val_double_cropTop_px >= 2))
        return;
    double local_tray_worker_scale_own_val_double_cropScale_x =
        fmax(arg_tray_worker_density_own_val_double_step_x,
             fmax(local_tray_worker_position_own_val_double_right_px - local_tray_worker_position_own_val_double_cropLeft_px,
                  local_tray_worker_position_own_val_double_bottom_px - local_tray_worker_position_own_val_double_cropTop_px) /
                 MAX_SAMPLING_SIDE);
    int local_tray_worker_size_own_val_int_cols_px =
            (int)((local_tray_worker_position_own_val_double_right_px - local_tray_worker_position_own_val_double_cropLeft_px) /
                  local_tray_worker_scale_own_val_double_cropScale_x),
        local_tray_worker_size_own_val_int_lines_px =
            (int)((local_tray_worker_position_own_val_double_bottom_px - local_tray_worker_position_own_val_double_cropTop_px) /
                  local_tray_worker_scale_own_val_double_cropScale_x);
    uint8_t *local_tray_worker_region_borrow_ptr_u8_crop_x =
        prepare(local_tray_worker_size_own_val_int_cols_px, local_tray_worker_size_own_val_int_lines_px, 1);
    if (!local_tray_worker_region_borrow_ptr_u8_crop_x) {
        fatal = -3;
        return;
    }
    extract(local_tray_worker_region_borrow_ptr_u8_crop_x, (unsigned)local_tray_worker_position_own_val_double_cropLeft_px,
            (unsigned)local_tray_worker_position_own_val_double_cropTop_px, local_tray_worker_scale_own_val_double_cropScale_x);
    scan_markers(
        local_tray_worker_region_borrow_ptr_u8_crop_x, ORIGINAL, (unsigned)local_tray_worker_position_own_val_double_cropLeft_px,
        (unsigned)local_tray_worker_position_own_val_double_cropTop_px, local_tray_worker_scale_own_val_double_cropScale_x);
    if (fatal)
        return;
    extract(work, (unsigned)local_tray_worker_position_own_val_double_cropLeft_px,
            (unsigned)local_tray_worker_position_own_val_double_cropTop_px, local_tray_worker_scale_own_val_double_cropScale_x);
    scan_markers(quirc_begin(qr, NULL, NULL), LOCAL, (unsigned)local_tray_worker_position_own_val_double_cropLeft_px,
                 (unsigned)local_tray_worker_position_own_val_double_cropTop_px,
                 local_tray_worker_scale_own_val_double_cropScale_x);
}

/* The three finders on the nearest decoded symbol give two local axes.
   Extrapolation only selects a search window. No point from this estimate
   is used by the actual homography or by the viewfinder. */
static void file_tray_worker_search_x_fn_void_searchNeighbours_x(void) {
    for (int local_tray_worker_index_own_val_int_missing_x = 0; local_tray_worker_index_own_val_int_missing_x < 4 && !fatal;
         local_tray_worker_index_own_val_int_missing_x++) {
        if (count & corner_flag(local_tray_worker_index_own_val_int_missing_x))
            continue;
        double local_tray_worker_distance_own_val_double_best_mm = INFINITY;
        int local_tray_worker_index_own_val_int_nearId_x = -1;
        for (int local_tray_worker_index_own_val_int_marker_x = 0; local_tray_worker_index_own_val_int_marker_x < 4;
             local_tray_worker_index_own_val_int_marker_x++)
            if (count & corner_flag(local_tray_worker_index_own_val_int_marker_x)) {
                Point local_tray_worker_vector_own_val_Point_delta_mm = minus(metric[local_tray_worker_index_own_val_int_missing_x],
                                                                              metric[local_tray_worker_index_own_val_int_marker_x]);
                double local_tray_worker_distance_own_val_double_distance_mm =
                    hypot(local_tray_worker_vector_own_val_Point_delta_mm.x, local_tray_worker_vector_own_val_Point_delta_mm.y);
                if (local_tray_worker_distance_own_val_double_distance_mm < local_tray_worker_distance_own_val_double_best_mm) {
                    local_tray_worker_index_own_val_int_nearId_x = local_tray_worker_index_own_val_int_marker_x;
                    local_tray_worker_distance_own_val_double_best_mm = local_tray_worker_distance_own_val_double_distance_mm;
                }
            }
        if (local_tray_worker_index_own_val_int_nearId_x < 0)
            continue;
        const Point *local_tray_worker_landmarks_borrow_ptrConst_Point_land_px =
            file_tray_worker_geometry_own_arr4x7_Point_observedLandmarks_px[local_tray_worker_index_own_val_int_nearId_x];
        Point local_tray_worker_vector_own_val_Point_horizontal_px =
                  minus(local_tray_worker_landmarks_borrow_ptrConst_Point_land_px[5],
                        local_tray_worker_landmarks_borrow_ptrConst_Point_land_px[4]),
              local_tray_worker_vector_own_val_Point_vertical_px =
                  minus(local_tray_worker_landmarks_borrow_ptrConst_Point_land_px[6],
                        local_tray_worker_landmarks_borrow_ptrConst_Point_land_px[4]);
        Point local_tray_worker_vector_own_val_Point_physical_mm =
            minus(metric[local_tray_worker_index_own_val_int_missing_x], metric[local_tray_worker_index_own_val_int_nearId_x]);
        double local_tray_worker_distance_own_val_double_span_mm =
            20. * (file_tray_worker_size_own_arr4_int_modules_x[local_tray_worker_index_own_val_int_nearId_x] - 7) /
            file_tray_worker_size_own_arr4_int_modules_x[local_tray_worker_index_own_val_int_nearId_x];
        Point local_tray_worker_vector_own_val_Point_estimated_px =
            shifted(corner[local_tray_worker_index_own_val_int_nearId_x], local_tray_worker_vector_own_val_Point_horizontal_px,
                    local_tray_worker_vector_own_val_Point_vertical_px,
                    local_tray_worker_vector_own_val_Point_physical_mm.x / local_tray_worker_distance_own_val_double_span_mm,
                    local_tray_worker_vector_own_val_Point_physical_mm.y / local_tray_worker_distance_own_val_double_span_mm);
        double local_tray_worker_distance_own_val_double_pitch_px =
            sqrt(8.) * markers_seen[local_tray_worker_index_own_val_int_nearId_x].radius /
            file_tray_worker_size_own_arr4_int_modules_x[local_tray_worker_index_own_val_int_nearId_x];
        double local_tray_worker_distance_own_val_double_reach_px =
            (local_tray_worker_distance_own_val_double_best_mm * .2 + 20.) * local_tray_worker_distance_own_val_double_pitch_px *
            file_tray_worker_size_own_arr4_int_modules_x[local_tray_worker_index_own_val_int_nearId_x] / 20.;
        file_tray_worker_search_x_fn_void_region_x(local_tray_worker_vector_own_val_Point_estimated_px,
                                                   local_tray_worker_distance_own_val_double_reach_px,
                                                   fmax(.5, local_tray_worker_distance_own_val_double_pitch_px / 5.));
    }
}
static void file_tray_worker_refine_x_fn_void_revisit_x(int arg_tray_worker_index_own_val_int_cropMark_x) {
    Point local_tray_worker_position_own_val_Point_target_mm = metric[arg_tray_worker_index_own_val_int_cropMark_x],
          local_tray_worker_position_own_val_Point_estimate_px =
              map(local_tray_worker_position_own_val_Point_target_mm.x, local_tray_worker_position_own_val_Point_target_mm.y);
    double local_tray_worker_position_own_val_double_radius_px = 0;
    for (int local_tray_worker_index_own_val_int_ix_x = 0; local_tray_worker_index_own_val_int_ix_x < 4;
         local_tray_worker_index_own_val_int_ix_x++) {
        Point local_tray_worker_position_own_val_Point_item_mm = file_tray_worker_position_own_fnVal_Point_reference_mm(
            arg_tray_worker_index_own_val_int_cropMark_x, local_tray_worker_index_own_val_int_ix_x);
        Point local_tray_worker_position_own_val_Point_diff_px =
            minus(map(local_tray_worker_position_own_val_Point_item_mm.x, local_tray_worker_position_own_val_Point_item_mm.y),
                  local_tray_worker_position_own_val_Point_estimate_px);
        local_tray_worker_position_own_val_double_radius_px =
            fmax(local_tray_worker_position_own_val_double_radius_px,
                 hypot(local_tray_worker_position_own_val_Point_diff_px.x, local_tray_worker_position_own_val_Point_diff_px.y));
    }
    local_tray_worker_position_own_val_double_radius_px *= 3;
    file_tray_worker_search_x_fn_void_region_x(local_tray_worker_position_own_val_Point_estimate_px,
                                               local_tray_worker_position_own_val_double_radius_px, 1.);
    if (!fatal && count != 15)
        file_tray_worker_search_x_fn_void_region_x(local_tray_worker_position_own_val_Point_estimate_px,
                                                   local_tray_worker_position_own_val_double_radius_px, .5);
}

static int file_tray_worker_status_x_fnVal_int_calibrateTray_x(void) {
    if (!*file_tray_worker_identity_own_arr_char_door_x)
        return count == 15 ? calibrate() : -1;
    if (__builtin_popcount(count) < 3)
        return -1;
    if (!file_tray_worker_status_x_fnVal_int_fitTray_x())
        return 0;
    if (count != 15) {
        file_tray_worker_refine_x_fn_void_revisit_x(__builtin_ctz(15u ^ count));
        if (count == 15 && !fatal)
            return file_tray_worker_status_x_fnVal_int_fitTray_x();
    }
    return 1;
}
