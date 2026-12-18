#pragma once

/* Normalized projective least squares, h33 fixed at the tray centre.
   Partial pivoting rejects rank loss before division. */
static int internal_tray_workerThread_x_int_function_state_solve_x(double parameter_tray_workerThread_borrowed_double_ptrArray9_equations_eq_x[8][9]) {
    for (int local_tray_workerThread_owned_int_value_index_col_x = 0; local_tray_workerThread_owned_int_value_index_col_x < 8;
         local_tray_workerThread_owned_int_value_index_col_x++) {
        int local_tray_workerThread_owned_int_value_index_pivot_x = local_tray_workerThread_owned_int_value_index_col_x;
        for (int local_tray_workerThread_owned_int_value_index_row_x = local_tray_workerThread_owned_int_value_index_col_x + 1;
             local_tray_workerThread_owned_int_value_index_row_x < 8; local_tray_workerThread_owned_int_value_index_row_x++)
            if (fabs(parameter_tray_workerThread_borrowed_double_ptrArray9_equations_eq_x[local_tray_workerThread_owned_int_value_index_row_x]
                                                                         [local_tray_workerThread_owned_int_value_index_col_x]) >
                fabs(parameter_tray_workerThread_borrowed_double_ptrArray9_equations_eq_x[local_tray_workerThread_owned_int_value_index_pivot_x]
                                                                         [local_tray_workerThread_owned_int_value_index_col_x]))
                local_tray_workerThread_owned_int_value_index_pivot_x = local_tray_workerThread_owned_int_value_index_row_x;
        double local_tray_workerThread_owned_double_value_value_divisor_x =
            parameter_tray_workerThread_borrowed_double_ptrArray9_equations_eq_x[local_tray_workerThread_owned_int_value_index_pivot_x]
                                                                [local_tray_workerThread_owned_int_value_index_col_x];
        if (!(fabs(local_tray_workerThread_owned_double_value_value_divisor_x) > 1e-12))
            return 0;
        for (int local_tray_workerThread_owned_int_value_index_jx_x = local_tray_workerThread_owned_int_value_index_col_x;
             local_tray_workerThread_owned_int_value_index_jx_x < 9; local_tray_workerThread_owned_int_value_index_jx_x++) {
            double local_tray_workerThread_owned_double_value_value_tmp_x =
                parameter_tray_workerThread_borrowed_double_ptrArray9_equations_eq_x[local_tray_workerThread_owned_int_value_index_pivot_x]
                                                                    [local_tray_workerThread_owned_int_value_index_jx_x];
            parameter_tray_workerThread_borrowed_double_ptrArray9_equations_eq_x
                [local_tray_workerThread_owned_int_value_index_pivot_x][local_tray_workerThread_owned_int_value_index_jx_x] =
                    parameter_tray_workerThread_borrowed_double_ptrArray9_equations_eq_x[local_tray_workerThread_owned_int_value_index_col_x]
                                                                        [local_tray_workerThread_owned_int_value_index_jx_x];
            parameter_tray_workerThread_borrowed_double_ptrArray9_equations_eq_x[local_tray_workerThread_owned_int_value_index_col_x]
                                                                [local_tray_workerThread_owned_int_value_index_jx_x] =
                                                                    local_tray_workerThread_owned_double_value_value_tmp_x /
                                                                    local_tray_workerThread_owned_double_value_value_divisor_x;
        }
        for (int local_tray_workerThread_owned_int_value_index_row_x = 0; local_tray_workerThread_owned_int_value_index_row_x < 8;
             local_tray_workerThread_owned_int_value_index_row_x++)
            if (local_tray_workerThread_owned_int_value_index_row_x != local_tray_workerThread_owned_int_value_index_col_x) {
                double local_tray_workerThread_owned_double_value_value_factor_x =
                    parameter_tray_workerThread_borrowed_double_ptrArray9_equations_eq_x[local_tray_workerThread_owned_int_value_index_row_x]
                                                                        [local_tray_workerThread_owned_int_value_index_col_x];
                for (int local_tray_workerThread_owned_int_value_index_jx_x = local_tray_workerThread_owned_int_value_index_col_x;
                     local_tray_workerThread_owned_int_value_index_jx_x < 9; local_tray_workerThread_owned_int_value_index_jx_x++)
                    parameter_tray_workerThread_borrowed_double_ptrArray9_equations_eq_x[local_tray_workerThread_owned_int_value_index_row_x]
                                                                        [local_tray_workerThread_owned_int_value_index_jx_x] -=
                        local_tray_workerThread_owned_double_value_value_factor_x *
                        parameter_tray_workerThread_borrowed_double_ptrArray9_equations_eq_x[local_tray_workerThread_owned_int_value_index_col_x]
                                                                            [local_tray_workerThread_owned_int_value_index_jx_x];
            }
    }
    return 1;
}
/* For an orientation-preserving 2x2 matrix A the polar rotation is
   proportional to (A00+A11, A10-A01). The measured finder
   basis is J times the sticker rotation, up to local perspective and sampling error. Divide
   out the tray Jacobian's rotation, keeping unit scale. */
static Point internal_tray_workerThread_owned_structPoint_array4_rotation_turns_x[4];
static int internal_tray_workerThread_x_int_function_state_alignMarker_x(int parameter_tray_workerThread_owned_int_value_index_which_x) {
    const Point *local_tray_workerThread_borrowed_structPoint_ptrConst_input_measured_px =
        internal_tray_workerThread_owned_structPoint_array4x7_geometry_observedLandmarks_px[parameter_tray_workerThread_owned_int_value_index_which_x];
    Point local_tray_workerThread_owned_structPoint_value_axis_u_px = minus(local_tray_workerThread_borrowed_structPoint_ptrConst_input_measured_px[5],
                                                            local_tray_workerThread_borrowed_structPoint_ptrConst_input_measured_px[4]),
          local_tray_workerThread_owned_structPoint_value_axis_v_px = minus(local_tray_workerThread_borrowed_structPoint_ptrConst_input_measured_px[6],
                                                            local_tray_workerThread_borrowed_structPoint_ptrConst_input_measured_px[4]);
    if (!(cross(local_tray_workerThread_owned_structPoint_value_axis_u_px, local_tray_workerThread_owned_structPoint_value_axis_v_px) > 0))
        return 0;
    Point local_tray_workerThread_owned_structPoint_value_axis_basis_px = {
        local_tray_workerThread_owned_structPoint_value_axis_u_px.x + local_tray_workerThread_owned_structPoint_value_axis_v_px.y,
        local_tray_workerThread_owned_structPoint_value_axis_u_px.y - local_tray_workerThread_owned_structPoint_value_axis_v_px.x};
    Point local_tray_workerThread_owned_structPoint_value_position_mid_px =
        map(metric[parameter_tray_workerThread_owned_int_value_index_which_x].x, metric[parameter_tray_workerThread_owned_int_value_index_which_x].y);
    Point local_tray_workerThread_owned_structPoint_value_axis_jac_px = {
        project[0][0] - local_tray_workerThread_owned_structPoint_value_position_mid_px.x * project[2][0] + project[1][1] -
            local_tray_workerThread_owned_structPoint_value_position_mid_px.y * project[2][1],
        project[1][0] - local_tray_workerThread_owned_structPoint_value_position_mid_px.y * project[2][0] - project[0][1] +
            local_tray_workerThread_owned_structPoint_value_position_mid_px.x * project[2][1]};
    Point local_tray_workerThread_owned_structPoint_value_axis_orientation_x = {
        local_tray_workerThread_owned_structPoint_value_axis_basis_px.x * local_tray_workerThread_owned_structPoint_value_axis_jac_px.x +
            local_tray_workerThread_owned_structPoint_value_axis_basis_px.y * local_tray_workerThread_owned_structPoint_value_axis_jac_px.y,
        cross(local_tray_workerThread_owned_structPoint_value_axis_jac_px, local_tray_workerThread_owned_structPoint_value_axis_basis_px)};
    double local_tray_workerThread_owned_double_value_scale_norm_x =
        hypot(local_tray_workerThread_owned_structPoint_value_axis_orientation_x.x, local_tray_workerThread_owned_structPoint_value_axis_orientation_x.y);
    if (!(local_tray_workerThread_owned_double_value_scale_norm_x > 0 && isfinite(local_tray_workerThread_owned_double_value_scale_norm_x)))
        return 0;
    internal_tray_workerThread_owned_structPoint_array4_rotation_turns_x[parameter_tray_workerThread_owned_int_value_index_which_x] =
        (Point){local_tray_workerThread_owned_structPoint_value_axis_orientation_x.x / local_tray_workerThread_owned_double_value_scale_norm_x,
                local_tray_workerThread_owned_structPoint_value_axis_orientation_x.y / local_tray_workerThread_owned_double_value_scale_norm_x};
    return 1;
}

static Point internal_tray_workerThread_owned_structPoint_function_position_reference_mm(int parameter_tray_workerThread_owned_int_value_index_refMark_x,
                                                                    int parameter_tray_workerThread_owned_int_value_index_refIx_x) {
    static const int local_tray_workerThread_owned_int_array7_geometry_octant_x[] = {0, 1, 2, 3, 0, 1, 3};
    int local_tray_workerThread_owned_int_value_index_side_x =
        local_tray_workerThread_owned_int_array7_geometry_octant_x[parameter_tray_workerThread_owned_int_value_index_refIx_x];
    double local_tray_workerThread_owned_double_value_position_half_mm =
        parameter_tray_workerThread_owned_int_value_index_refIx_x < 4
            ? 10.0
            : 10.0 * (internal_tray_workerThread_owned_int_array4_size_modules_x[parameter_tray_workerThread_owned_int_value_index_refMark_x] - 7) /
                  internal_tray_workerThread_owned_int_array4_size_modules_x[parameter_tray_workerThread_owned_int_value_index_refMark_x];
    Point local_tray_workerThread_owned_structPoint_value_vector_axis_x =
        internal_tray_workerThread_owned_structPoint_array4_rotation_turns_x[parameter_tray_workerThread_owned_int_value_index_refMark_x];
    double local_tray_workerThread_owned_double_value_length_dx_mm =
        (local_tray_workerThread_owned_int_value_index_side_x == 1 || local_tray_workerThread_owned_int_value_index_side_x == 2)
            ? local_tray_workerThread_owned_double_value_position_half_mm
            : -local_tray_workerThread_owned_double_value_position_half_mm;
    double local_tray_workerThread_owned_double_value_length_dy_mm = local_tray_workerThread_owned_int_value_index_side_x < 2
                                                               ? -local_tray_workerThread_owned_double_value_position_half_mm
                                                               : local_tray_workerThread_owned_double_value_position_half_mm;
    return shifted(metric[parameter_tray_workerThread_owned_int_value_index_refMark_x], local_tray_workerThread_owned_structPoint_value_vector_axis_x,
                   (Point){-local_tray_workerThread_owned_structPoint_value_vector_axis_x.y, local_tray_workerThread_owned_structPoint_value_vector_axis_x.x},
                   local_tray_workerThread_owned_double_value_length_dx_mm, local_tray_workerThread_owned_double_value_length_dy_mm);
}
static double internal_tray_workerThread_owned_double_function_residual_errorRatio_x(int parameter_tray_workerThread_owned_int_value_index_refMark_x,
                                                                      int parameter_tray_workerThread_owned_int_value_index_refIx_x,
                                                                      Point parameter_tray_workerThread_owned_structPoint_value_position_refTarget_mm) {
    Point local_tray_workerThread_owned_structPoint_value_position_fit_px =
        map(parameter_tray_workerThread_owned_structPoint_value_position_refTarget_mm.x, parameter_tray_workerThread_owned_structPoint_value_position_refTarget_mm.y);
    Point local_tray_workerThread_owned_structPoint_value_position_diff_px =
        minus(local_tray_workerThread_owned_structPoint_value_position_fit_px,
              internal_tray_workerThread_owned_structPoint_array4x7_geometry_observedLandmarks_px[parameter_tray_workerThread_owned_int_value_index_refMark_x]
                                                                             [parameter_tray_workerThread_owned_int_value_index_refIx_x]);
    /* One pixel of quantisation plus roughly one module. */
    double local_tray_workerThread_owned_double_value_position_tolerance_px =
        1 + sqrt(8.) * markers_seen[parameter_tray_workerThread_owned_int_value_index_refMark_x].radius /
                internal_tray_workerThread_owned_int_array4_size_modules_x[parameter_tray_workerThread_owned_int_value_index_refMark_x];
    return hypot(local_tray_workerThread_owned_structPoint_value_position_diff_px.x, local_tray_workerThread_owned_structPoint_value_position_diff_px.y) /
           local_tray_workerThread_owned_double_value_position_tolerance_px;
}
static int internal_tray_workerThread_x_int_function_state_fitTray_x(void) {
    Point local_tray_workerThread_owned_structPoint_value_position_origin_mm = {(metric[0].x + metric[2].x) * 0.5,
                                                                (metric[0].y + metric[2].y) * 0.5};
    double local_tray_workerThread_owned_double_value_position_extent_mm =
        hypot(local_tray_workerThread_owned_structPoint_value_position_origin_mm.x - metric[0].x,
              local_tray_workerThread_owned_structPoint_value_position_origin_mm.y - metric[0].y);
    double local_tray_workerThread_owned_double_value_position_span_px = fmax(width, height);
    if (!(local_tray_workerThread_owned_double_value_position_extent_mm > 0) || !calibrate())
        return 0;
    for (int local_tray_workerThread_owned_int_value_index_passId_x = 0; local_tray_workerThread_owned_int_value_index_passId_x < 4;
         local_tray_workerThread_owned_int_value_index_passId_x++) {
        for (int local_tray_workerThread_owned_int_value_index_mark_x = 0; local_tray_workerThread_owned_int_value_index_mark_x < 4;
             local_tray_workerThread_owned_int_value_index_mark_x++) {
            internal_tray_workerThread_owned_structPoint_array4_rotation_turns_x[local_tray_workerThread_owned_int_value_index_mark_x] = (Point){1, 0};
            if ((count & corner_flag(local_tray_workerThread_owned_int_value_index_mark_x)) &&
                !internal_tray_workerThread_x_int_function_state_alignMarker_x(local_tray_workerThread_owned_int_value_index_mark_x))
                return 0;
        }
        double local_tray_workerThread_owned_double_array8x9_system_systemFit_x[8][9] = {{0}};
        for (int local_tray_workerThread_owned_int_value_index_mark_x = 0; local_tray_workerThread_owned_int_value_index_mark_x < 4;
             local_tray_workerThread_owned_int_value_index_mark_x++)
            if (count & corner_flag(local_tray_workerThread_owned_int_value_index_mark_x)) {
                for (int local_tray_workerThread_owned_int_value_index_ix_x = 0; local_tray_workerThread_owned_int_value_index_ix_x < 7;
                     local_tray_workerThread_owned_int_value_index_ix_x++) {
                    Point local_tray_workerThread_owned_structPoint_value_position_target_mm =
                        internal_tray_workerThread_owned_structPoint_function_position_reference_mm(local_tray_workerThread_owned_int_value_index_mark_x,
                                                                               local_tray_workerThread_owned_int_value_index_ix_x);
                    Point local_tray_workerThread_owned_structPoint_value_position_item_px =
                        internal_tray_workerThread_owned_structPoint_array4x7_geometry_observedLandmarks_px[local_tray_workerThread_owned_int_value_index_mark_x]
                                                                                       [local_tray_workerThread_owned_int_value_index_ix_x];
                    double local_tray_workerThread_owned_double_value_value_uNorm_x = (local_tray_workerThread_owned_structPoint_value_position_target_mm.x -
                                                                             local_tray_workerThread_owned_structPoint_value_position_origin_mm.x) /
                                                                            local_tray_workerThread_owned_double_value_position_extent_mm,
                           local_tray_workerThread_owned_double_value_value_vNorm_x = (local_tray_workerThread_owned_structPoint_value_position_target_mm.y -
                                                                             local_tray_workerThread_owned_structPoint_value_position_origin_mm.y) /
                                                                            local_tray_workerThread_owned_double_value_position_extent_mm;
                    double local_tray_workerThread_owned_double_value_value_xNorm_x =
                               (local_tray_workerThread_owned_structPoint_value_position_item_px.x - width * .5) /
                               local_tray_workerThread_owned_double_value_position_span_px,
                           local_tray_workerThread_owned_double_value_value_yNorm_x =
                               (local_tray_workerThread_owned_structPoint_value_position_item_px.y - height * .5) /
                               local_tray_workerThread_owned_double_value_position_span_px;
                    double local_tray_workerThread_owned_double_array2x9_rows_rowsNorm_x[2][9] = {
                        {local_tray_workerThread_owned_double_value_value_uNorm_x, local_tray_workerThread_owned_double_value_value_vNorm_x, 1, 0, 0, 0,
                         -local_tray_workerThread_owned_double_value_value_xNorm_x * local_tray_workerThread_owned_double_value_value_uNorm_x,
                         -local_tray_workerThread_owned_double_value_value_xNorm_x * local_tray_workerThread_owned_double_value_value_vNorm_x,
                         local_tray_workerThread_owned_double_value_value_xNorm_x},
                        {0, 0, 0, local_tray_workerThread_owned_double_value_value_uNorm_x, local_tray_workerThread_owned_double_value_value_vNorm_x, 1,
                         -local_tray_workerThread_owned_double_value_value_yNorm_x * local_tray_workerThread_owned_double_value_value_uNorm_x,
                         -local_tray_workerThread_owned_double_value_value_yNorm_x * local_tray_workerThread_owned_double_value_value_vNorm_x,
                         local_tray_workerThread_owned_double_value_value_yNorm_x}};
                    /* The decoded grid corners share a fitted warp. Give the
                       independent finder measurements more weight. */
                    double local_tray_workerThread_owned_double_value_value_weight_x = local_tray_workerThread_owned_int_value_index_ix_x < 4 ? 1 : 4;
                    if (local_tray_workerThread_owned_int_value_index_passId_x) {
                        double local_tray_workerThread_owned_double_value_value_residual_x =
                            internal_tray_workerThread_owned_double_function_residual_errorRatio_x(
                                local_tray_workerThread_owned_int_value_index_mark_x, local_tray_workerThread_owned_int_value_index_ix_x,
                                local_tray_workerThread_owned_structPoint_value_position_target_mm);
                        if (local_tray_workerThread_owned_double_value_value_residual_x >= 2)
                            continue;
                        local_tray_workerThread_owned_double_value_value_weight_x /=
                            1 + local_tray_workerThread_owned_double_value_value_residual_x *
                                    local_tray_workerThread_owned_double_value_value_residual_x * 4;
                    }
                    for (int local_tray_workerThread_owned_int_value_index_row_x = 0; local_tray_workerThread_owned_int_value_index_row_x < 8;
                         local_tray_workerThread_owned_int_value_index_row_x++)
                        for (int local_tray_workerThread_owned_int_value_index_col_x = 0; local_tray_workerThread_owned_int_value_index_col_x < 9;
                             local_tray_workerThread_owned_int_value_index_col_x++)
                            local_tray_workerThread_owned_double_array8x9_system_systemFit_x[local_tray_workerThread_owned_int_value_index_row_x]
                                                                                  [local_tray_workerThread_owned_int_value_index_col_x] +=
                                local_tray_workerThread_owned_double_value_value_weight_x *
                                (local_tray_workerThread_owned_double_array2x9_rows_rowsNorm_x[0][local_tray_workerThread_owned_int_value_index_row_x] *
                                     local_tray_workerThread_owned_double_array2x9_rows_rowsNorm_x
                                         [0][local_tray_workerThread_owned_int_value_index_col_x] +
                                 local_tray_workerThread_owned_double_array2x9_rows_rowsNorm_x[1][local_tray_workerThread_owned_int_value_index_row_x] *
                                     local_tray_workerThread_owned_double_array2x9_rows_rowsNorm_x
                                         [1][local_tray_workerThread_owned_int_value_index_col_x]);
                }
            }
        if (!internal_tray_workerThread_x_int_function_state_solve_x(local_tray_workerThread_owned_double_array8x9_system_systemFit_x))
            return 0;
        project[2][0] =
            local_tray_workerThread_owned_double_array8x9_system_systemFit_x[6][8] / local_tray_workerThread_owned_double_value_position_extent_mm;
        project[2][1] =
            local_tray_workerThread_owned_double_array8x9_system_systemFit_x[7][8] / local_tray_workerThread_owned_double_value_position_extent_mm;
        project[2][2] = 1 - project[2][0] * local_tray_workerThread_owned_structPoint_value_position_origin_mm.x -
                        project[2][1] * local_tray_workerThread_owned_structPoint_value_position_origin_mm.y;
        for (int local_tray_workerThread_owned_int_value_index_row_x = 0; local_tray_workerThread_owned_int_value_index_row_x < 2;
             local_tray_workerThread_owned_int_value_index_row_x++) {
            double local_tray_workerThread_owned_double_value_position_mid_px =
                (local_tray_workerThread_owned_int_value_index_row_x ? height : width) * .5;
            double *local_tray_workerThread_borrowed_double_ptr_axis_axis_x = project[local_tray_workerThread_owned_int_value_index_row_x];
            local_tray_workerThread_borrowed_double_ptr_axis_axis_x[0] =
                local_tray_workerThread_owned_double_array8x9_system_systemFit_x[3 * local_tray_workerThread_owned_int_value_index_row_x][8] *
                local_tray_workerThread_owned_double_value_position_span_px / local_tray_workerThread_owned_double_value_position_extent_mm;
            local_tray_workerThread_borrowed_double_ptr_axis_axis_x[1] =
                local_tray_workerThread_owned_double_array8x9_system_systemFit_x[3 * local_tray_workerThread_owned_int_value_index_row_x + 1][8] *
                local_tray_workerThread_owned_double_value_position_span_px / local_tray_workerThread_owned_double_value_position_extent_mm;
            local_tray_workerThread_borrowed_double_ptr_axis_axis_x[2] =
                local_tray_workerThread_owned_double_array8x9_system_systemFit_x[3 * local_tray_workerThread_owned_int_value_index_row_x + 2][8] *
                    local_tray_workerThread_owned_double_value_position_span_px -
                local_tray_workerThread_borrowed_double_ptr_axis_axis_x[0] * local_tray_workerThread_owned_structPoint_value_position_origin_mm.x -
                local_tray_workerThread_borrowed_double_ptr_axis_axis_x[1] * local_tray_workerThread_owned_structPoint_value_position_origin_mm.y;
            for (int local_tray_workerThread_owned_int_value_index_col_x = 0; local_tray_workerThread_owned_int_value_index_col_x < 3;
                 local_tray_workerThread_owned_int_value_index_col_x++)
                local_tray_workerThread_borrowed_double_ptr_axis_axis_x[local_tray_workerThread_owned_int_value_index_col_x] +=
                    local_tray_workerThread_owned_double_value_position_mid_px * project[2][local_tray_workerThread_owned_int_value_index_col_x];
        }
    }
    /* Require local evidence at EACH decoded identity. Never remove a
       whole marker or synthesize a detection at the predicted position. */
    Point local_tray_workerThread_owned_structPoint_array4_projection_projected_px[4];
    for (int local_tray_workerThread_owned_int_value_index_mark_x = 0; local_tray_workerThread_owned_int_value_index_mark_x < 4;
         local_tray_workerThread_owned_int_value_index_mark_x++) {
        Point local_tray_workerThread_owned_structPoint_value_position_target_mm = metric[local_tray_workerThread_owned_int_value_index_mark_x];
        if (!(affine(project[2], local_tray_workerThread_owned_structPoint_value_position_target_mm.x,
                     local_tray_workerThread_owned_structPoint_value_position_target_mm.y) > 0))
            return 0;
        local_tray_workerThread_owned_structPoint_array4_projection_projected_px[local_tray_workerThread_owned_int_value_index_mark_x] =
            map(local_tray_workerThread_owned_structPoint_value_position_target_mm.x, local_tray_workerThread_owned_structPoint_value_position_target_mm.y);
        if (!(count & corner_flag(local_tray_workerThread_owned_int_value_index_mark_x)))
            continue;
        int local_tray_workerThread_owned_int_value_size_hits_x = 0;
        for (int local_tray_workerThread_owned_int_value_index_ix_x = 0; local_tray_workerThread_owned_int_value_index_ix_x < 7;
             local_tray_workerThread_owned_int_value_index_ix_x++)
            local_tray_workerThread_owned_int_value_size_hits_x +=
                internal_tray_workerThread_owned_double_function_residual_errorRatio_x(
                    local_tray_workerThread_owned_int_value_index_mark_x, local_tray_workerThread_owned_int_value_index_ix_x,
                    internal_tray_workerThread_owned_structPoint_function_position_reference_mm(local_tray_workerThread_owned_int_value_index_mark_x,
                                                                           local_tray_workerThread_owned_int_value_index_ix_x)) < 2;
        if (local_tray_workerThread_owned_int_value_size_hits_x < 5)
            return 0;
    }
    Matrix local_tray_workerThread_owned_matrix_value_basis_orientation_x;
    return square_to(local_tray_workerThread_owned_structPoint_array4_projection_projected_px,
                     local_tray_workerThread_owned_matrix_value_basis_orientation_x);
}

static void internal_tray_workerThread_x_void_function_search_region_x(Point parameter_tray_workerThread_owned_structPoint_value_center_estimate_px,
                                                       double parameter_tray_workerThread_owned_double_value_size_radius_px,
                                                       double parameter_tray_workerThread_owned_double_value_density_step_x) {
    double local_tray_workerThread_owned_double_value_position_cropLeft_px =
               fmax(0, floor(parameter_tray_workerThread_owned_structPoint_value_center_estimate_px.x - parameter_tray_workerThread_owned_double_value_size_radius_px)),
           local_tray_workerThread_owned_double_value_position_cropTop_px =
               fmax(0, floor(parameter_tray_workerThread_owned_structPoint_value_center_estimate_px.y - parameter_tray_workerThread_owned_double_value_size_radius_px));
    double local_tray_workerThread_owned_double_value_position_right_px = fmin(
               width, ceil(parameter_tray_workerThread_owned_structPoint_value_center_estimate_px.x + parameter_tray_workerThread_owned_double_value_size_radius_px)),
           local_tray_workerThread_owned_double_value_position_bottom_px = fmin(
               height, ceil(parameter_tray_workerThread_owned_structPoint_value_center_estimate_px.y + parameter_tray_workerThread_owned_double_value_size_radius_px));
    if (!(local_tray_workerThread_owned_double_value_position_right_px - local_tray_workerThread_owned_double_value_position_cropLeft_px >= 2 &&
          local_tray_workerThread_owned_double_value_position_bottom_px - local_tray_workerThread_owned_double_value_position_cropTop_px >= 2))
        return;
    double local_tray_workerThread_owned_double_value_scale_cropScale_x =
        fmax(parameter_tray_workerThread_owned_double_value_density_step_x,
             fmax(local_tray_workerThread_owned_double_value_position_right_px - local_tray_workerThread_owned_double_value_position_cropLeft_px,
                  local_tray_workerThread_owned_double_value_position_bottom_px - local_tray_workerThread_owned_double_value_position_cropTop_px) /
                 MAX_SAMPLING_SIDE);
    int local_tray_workerThread_owned_int_value_size_cols_px =
            (int)((local_tray_workerThread_owned_double_value_position_right_px - local_tray_workerThread_owned_double_value_position_cropLeft_px) /
                  local_tray_workerThread_owned_double_value_scale_cropScale_x),
        local_tray_workerThread_owned_int_value_size_lines_px =
            (int)((local_tray_workerThread_owned_double_value_position_bottom_px - local_tray_workerThread_owned_double_value_position_cropTop_px) /
                  local_tray_workerThread_owned_double_value_scale_cropScale_x);
    uint8_t *local_tray_workerThread_borrowed_uint8T_ptr_region_crop_x =
        prepare(local_tray_workerThread_owned_int_value_size_cols_px, local_tray_workerThread_owned_int_value_size_lines_px, 1);
    if (!local_tray_workerThread_borrowed_uint8T_ptr_region_crop_x) {
        fatal = -3;
        return;
    }
    extract(local_tray_workerThread_borrowed_uint8T_ptr_region_crop_x, (unsigned)local_tray_workerThread_owned_double_value_position_cropLeft_px,
            (unsigned)local_tray_workerThread_owned_double_value_position_cropTop_px, local_tray_workerThread_owned_double_value_scale_cropScale_x);
    scan_markers(
        local_tray_workerThread_borrowed_uint8T_ptr_region_crop_x, ORIGINAL, (unsigned)local_tray_workerThread_owned_double_value_position_cropLeft_px,
        (unsigned)local_tray_workerThread_owned_double_value_position_cropTop_px, local_tray_workerThread_owned_double_value_scale_cropScale_x);
    if (fatal)
        return;
    extract(work, (unsigned)local_tray_workerThread_owned_double_value_position_cropLeft_px,
            (unsigned)local_tray_workerThread_owned_double_value_position_cropTop_px, local_tray_workerThread_owned_double_value_scale_cropScale_x);
    scan_markers(quirc_begin(qr, NULL, NULL), LOCAL, (unsigned)local_tray_workerThread_owned_double_value_position_cropLeft_px,
                 (unsigned)local_tray_workerThread_owned_double_value_position_cropTop_px,
                 local_tray_workerThread_owned_double_value_scale_cropScale_x);
}

/* The three finders on the nearest decoded symbol give two local axes.
   Extrapolation only selects a search window. No point from this estimate
   is used by the actual homography or by the viewfinder. */
static void internal_tray_workerThread_x_void_function_search_searchNeighbours_x(void) {
    for (int local_tray_workerThread_owned_int_value_index_missing_x = 0; local_tray_workerThread_owned_int_value_index_missing_x < 4 && !fatal;
         local_tray_workerThread_owned_int_value_index_missing_x++) {
        if (count & corner_flag(local_tray_workerThread_owned_int_value_index_missing_x))
            continue;
        double local_tray_workerThread_owned_double_value_distance_best_mm = INFINITY;
        int local_tray_workerThread_owned_int_value_index_nearId_x = -1;
        for (int local_tray_workerThread_owned_int_value_index_marker_x = 0; local_tray_workerThread_owned_int_value_index_marker_x < 4;
             local_tray_workerThread_owned_int_value_index_marker_x++)
            if (count & corner_flag(local_tray_workerThread_owned_int_value_index_marker_x)) {
                Point local_tray_workerThread_owned_structPoint_value_vector_delta_mm = minus(metric[local_tray_workerThread_owned_int_value_index_missing_x],
                                                                              metric[local_tray_workerThread_owned_int_value_index_marker_x]);
                double local_tray_workerThread_owned_double_value_distance_distance_mm =
                    hypot(local_tray_workerThread_owned_structPoint_value_vector_delta_mm.x, local_tray_workerThread_owned_structPoint_value_vector_delta_mm.y);
                if (local_tray_workerThread_owned_double_value_distance_distance_mm < local_tray_workerThread_owned_double_value_distance_best_mm) {
                    local_tray_workerThread_owned_int_value_index_nearId_x = local_tray_workerThread_owned_int_value_index_marker_x;
                    local_tray_workerThread_owned_double_value_distance_best_mm = local_tray_workerThread_owned_double_value_distance_distance_mm;
                }
            }
        if (local_tray_workerThread_owned_int_value_index_nearId_x < 0)
            continue;
        const Point *local_tray_workerThread_borrowed_structPoint_ptrConst_landmarks_land_px =
            internal_tray_workerThread_owned_structPoint_array4x7_geometry_observedLandmarks_px[local_tray_workerThread_owned_int_value_index_nearId_x];
        Point local_tray_workerThread_owned_structPoint_value_vector_horizontal_px =
                  minus(local_tray_workerThread_borrowed_structPoint_ptrConst_landmarks_land_px[5],
                        local_tray_workerThread_borrowed_structPoint_ptrConst_landmarks_land_px[4]),
              local_tray_workerThread_owned_structPoint_value_vector_vertical_px =
                  minus(local_tray_workerThread_borrowed_structPoint_ptrConst_landmarks_land_px[6],
                        local_tray_workerThread_borrowed_structPoint_ptrConst_landmarks_land_px[4]);
        Point local_tray_workerThread_owned_structPoint_value_vector_physical_mm =
            minus(metric[local_tray_workerThread_owned_int_value_index_missing_x], metric[local_tray_workerThread_owned_int_value_index_nearId_x]);
        double local_tray_workerThread_owned_double_value_distance_span_mm =
            20. * (internal_tray_workerThread_owned_int_array4_size_modules_x[local_tray_workerThread_owned_int_value_index_nearId_x] - 7) /
            internal_tray_workerThread_owned_int_array4_size_modules_x[local_tray_workerThread_owned_int_value_index_nearId_x];
        Point local_tray_workerThread_owned_structPoint_value_vector_estimated_px =
            shifted(corner[local_tray_workerThread_owned_int_value_index_nearId_x], local_tray_workerThread_owned_structPoint_value_vector_horizontal_px,
                    local_tray_workerThread_owned_structPoint_value_vector_vertical_px,
                    local_tray_workerThread_owned_structPoint_value_vector_physical_mm.x / local_tray_workerThread_owned_double_value_distance_span_mm,
                    local_tray_workerThread_owned_structPoint_value_vector_physical_mm.y / local_tray_workerThread_owned_double_value_distance_span_mm);
        double local_tray_workerThread_owned_double_value_distance_pitch_px =
            sqrt(8.) * markers_seen[local_tray_workerThread_owned_int_value_index_nearId_x].radius /
            internal_tray_workerThread_owned_int_array4_size_modules_x[local_tray_workerThread_owned_int_value_index_nearId_x];
        double local_tray_workerThread_owned_double_value_distance_reach_px =
            (local_tray_workerThread_owned_double_value_distance_best_mm * .2 + 20.) * local_tray_workerThread_owned_double_value_distance_pitch_px *
            internal_tray_workerThread_owned_int_array4_size_modules_x[local_tray_workerThread_owned_int_value_index_nearId_x] / 20.;
        internal_tray_workerThread_x_void_function_search_region_x(local_tray_workerThread_owned_structPoint_value_vector_estimated_px,
                                                   local_tray_workerThread_owned_double_value_distance_reach_px,
                                                   fmax(.5, local_tray_workerThread_owned_double_value_distance_pitch_px / 5.));
    }
}
static void internal_tray_workerThread_x_void_function_refine_revisit_x(int parameter_tray_workerThread_owned_int_value_index_cropMark_x) {
    Point local_tray_workerThread_owned_structPoint_value_position_target_mm = metric[parameter_tray_workerThread_owned_int_value_index_cropMark_x],
          local_tray_workerThread_owned_structPoint_value_position_estimate_px =
              map(local_tray_workerThread_owned_structPoint_value_position_target_mm.x, local_tray_workerThread_owned_structPoint_value_position_target_mm.y);
    double local_tray_workerThread_owned_double_value_position_radius_px = 0;
    for (int local_tray_workerThread_owned_int_value_index_ix_x = 0; local_tray_workerThread_owned_int_value_index_ix_x < 4;
         local_tray_workerThread_owned_int_value_index_ix_x++) {
        Point local_tray_workerThread_owned_structPoint_value_position_item_mm = internal_tray_workerThread_owned_structPoint_function_position_reference_mm(
            parameter_tray_workerThread_owned_int_value_index_cropMark_x, local_tray_workerThread_owned_int_value_index_ix_x);
        Point local_tray_workerThread_owned_structPoint_value_position_diff_px =
            minus(map(local_tray_workerThread_owned_structPoint_value_position_item_mm.x, local_tray_workerThread_owned_structPoint_value_position_item_mm.y),
                  local_tray_workerThread_owned_structPoint_value_position_estimate_px);
        local_tray_workerThread_owned_double_value_position_radius_px =
            fmax(local_tray_workerThread_owned_double_value_position_radius_px,
                 hypot(local_tray_workerThread_owned_structPoint_value_position_diff_px.x, local_tray_workerThread_owned_structPoint_value_position_diff_px.y));
    }
    local_tray_workerThread_owned_double_value_position_radius_px *= 3;
    internal_tray_workerThread_x_void_function_search_region_x(local_tray_workerThread_owned_structPoint_value_position_estimate_px,
                                               local_tray_workerThread_owned_double_value_position_radius_px, 1.);
    if (!fatal && count != 15)
        internal_tray_workerThread_x_void_function_search_region_x(local_tray_workerThread_owned_structPoint_value_position_estimate_px,
                                                   local_tray_workerThread_owned_double_value_position_radius_px, .5);
}

static int internal_tray_workerThread_x_int_function_state_calibrateTray_x(void) {
    if (!*internal_tray_workerThread_owned_char_array_identity_door_x &&
        (count == 15 || strncmp(markers[0],"MOLD|12P_V1|",12)))
        return count == 15 ? calibrate() : -1;
    if (__builtin_popcount(count) < 3)
        return -1;
    if (!internal_tray_workerThread_x_int_function_state_fitTray_x())
        return 0;
    if (count != 15) {
        internal_tray_workerThread_x_void_function_refine_revisit_x(__builtin_ctz(15u ^ count));
        if (count == 15 && !fatal)
            return internal_tray_workerThread_x_int_function_state_fitTray_x();
    }
    return 1;
}
