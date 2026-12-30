/* The frame owns 90 doubles. Two row-major homographies map old
   sensor pixels to new ones and tray mm to old pixels. The last
   twenty-four triples hold unique visual anchors in slot_hint order.
   These coordinates select pixels only. They never become matches. */
double *external_motion_workerThread_borrowed_double_functionPtr_result_acquireProjection_x(void) {
    return int_motion_wrk_own_dbl_arr90_stat_projection_x;
}

static file_vision_any_x_recPoint_val_als_point_x int_motion_wrk_project_point_x_x_point_px(
    const double *prm_motion_wrk_bor_dbl_ptrC_in_matrix_x,
    file_vision_any_x_recPoint_val_als_point_x prm_motion_wrk_x_point_val_in_position_x) {
    double loc_motion_wrk_x_dbl_val_stat_depth_x =
        int_vision_wrk_apply_affineTransform_x_x_dbl_x(prm_motion_wrk_bor_dbl_ptrC_in_matrix_x + 6,
            prm_motion_wrk_x_point_val_in_position_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
            prm_motion_wrk_x_point_val_in_position_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
    if (!(loc_motion_wrk_x_dbl_val_stat_depth_x>0)) return (file_vision_any_x_recPoint_val_als_point_x){NAN,NAN};
    return (file_vision_any_x_recPoint_val_als_point_x){
        int_vision_wrk_apply_affineTransform_x_x_dbl_x(prm_motion_wrk_bor_dbl_ptrC_in_matrix_x,
            prm_motion_wrk_x_point_val_in_position_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
            prm_motion_wrk_x_point_val_in_position_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x) /
            loc_motion_wrk_x_dbl_val_stat_depth_x,
        int_vision_wrk_apply_affineTransform_x_x_dbl_x(prm_motion_wrk_bor_dbl_ptrC_in_matrix_x + 3,
            prm_motion_wrk_x_point_val_in_position_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
            prm_motion_wrk_x_point_val_in_position_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x) /
            loc_motion_wrk_x_dbl_val_stat_depth_x};
}

static file_vision_any_x_recPoint_val_als_point_x int_motion_wrk_predict_point_x_x_point_px(
    file_vision_any_x_recPoint_val_als_point_x prm_motion_wrk_x_point_val_in_position_x,
    int prm_motion_wrk_x_int_val_flag_isTray_x) {
    if (prm_motion_wrk_x_int_val_flag_isTray_x)
        prm_motion_wrk_x_point_val_in_position_x=int_motion_wrk_project_point_x_x_point_px(
            int_motion_wrk_own_dbl_arr90_stat_projection_x+9,prm_motion_wrk_x_point_val_in_position_x);
    return int_motion_wrk_project_point_x_x_point_px(
        int_motion_wrk_own_dbl_arr90_stat_projection_x,prm_motion_wrk_x_point_val_in_position_x);
}

/* Preserve all full-frame conflict checks. Rescue missing markers
   before the costlier full-frame retries. If still short of three
   corners, seek only registered identities not already observed. */
static void int_motion_wrk_search_region_x_x_void_x(void) {
    for (int loc_motion_wrk_x_int_val_idx_reference_elem=-4;
         loc_motion_wrk_x_int_val_idx_reference_elem<int_tray_wrk_x_int_val_cnt_reference_elem &&
             __builtin_popcount(int_vision_wrk_x_uint_val_mask_cornerPresence_bit)<3 && !int_vision_wrk_x_int_val_err_fatalError_x;
         ++loc_motion_wrk_x_int_val_idx_reference_elem) {
        file_vision_any_x_recPoint_val_als_point_x loc_motion_wrk_x_point_val_stat_center_mm;
        double loc_motion_wrk_x_dbl_val_len_radius_mm;
        if (loc_motion_wrk_x_int_val_idx_reference_elem<0) {
            if (int_vision_wrk_x_uint_val_mask_cornerPresence_bit &
                ext_binding_call_get_cornerBit_x_x_uint_bit(-1 - loc_motion_wrk_x_int_val_idx_reference_elem))
                continue;
            loc_motion_wrk_x_point_val_stat_center_mm=int_vision_wrk_own_point_arr4_stat_metricCorner_mm[-1-loc_motion_wrk_x_int_val_idx_reference_elem];
            loc_motion_wrk_x_dbl_val_len_radius_mm=ext_tray_wrk_get_markerWidth_x_x_dbl_mm()/sqrt(8.);
        } else {
            if (int_tray_wrk_own_detection_arr24_res_center_px[loc_motion_wrk_x_int_val_idx_reference_elem].fld_vision_wrk_x_dbl_val_dim_radius_x) continue;
            const double *loc_motion_wrk_bor_dbl_ptrC_in_anchor_mm=
                int_motion_wrk_own_dbl_arr90_stat_projection_x+18+3*loc_motion_wrk_x_int_val_idx_reference_elem;
            loc_motion_wrk_x_point_val_stat_center_mm=(file_vision_any_x_recPoint_val_als_point_x){
                loc_motion_wrk_bor_dbl_ptrC_in_anchor_mm[0],loc_motion_wrk_bor_dbl_ptrC_in_anchor_mm[1]};
            loc_motion_wrk_x_dbl_val_len_radius_mm=loc_motion_wrk_bor_dbl_ptrC_in_anchor_mm[2];
        }
        file_vision_any_x_recPoint_val_als_point_x loc_motion_wrk_x_point_val_stat_center_px=int_motion_wrk_predict_point_x_x_point_px(
            loc_motion_wrk_x_point_val_stat_center_mm,1);
        loc_motion_wrk_x_point_val_stat_center_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x+=loc_motion_wrk_x_dbl_val_len_radius_mm;
        file_vision_any_x_recPoint_val_als_point_x loc_motion_wrk_x_point_val_stat_edge_px=int_motion_wrk_predict_point_x_x_point_px(
            loc_motion_wrk_x_point_val_stat_center_mm,1);
        double loc_motion_wrk_x_dbl_val_len_reach_px =
            3. * hypot(loc_motion_wrk_x_point_val_stat_edge_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
                           loc_motion_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
                     loc_motion_wrk_x_point_val_stat_edge_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x -
                         loc_motion_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
        if (!(loc_motion_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x >= 0 &&
                loc_motion_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x <
                    int_vision_wrk_x_uint_val_dim_width_px &&
                loc_motion_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x >= 0 &&
                loc_motion_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x <
                    int_vision_wrk_x_uint_val_dim_height_px &&
                loc_motion_wrk_x_dbl_val_len_reach_px > 0 && isfinite(loc_motion_wrk_x_dbl_val_len_reach_px)))
            continue;
        int_tray_wrk_get_region_x_x_void_x(
            loc_motion_wrk_x_point_val_stat_center_px,loc_motion_wrk_x_dbl_val_len_reach_px,1.);
    }
}
