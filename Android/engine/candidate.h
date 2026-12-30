/* A proposal is always separate from decoded observations. It carries
   no payload and cannot establish a slot, marker or calibration. */
static file_vision_any_x_recDetection_val_als_detection_x int_candidate_wrk_x_detection_val_stat_proposal_px;
static int int_candidate_wrk_x_int_val_cnt_support_elem;
const file_vision_any_x_recDetection_val_als_detection_x *potential(void) {
    return int_candidate_wrk_x_int_val_cnt_support_elem>=2 ? &int_candidate_wrk_x_detection_val_stat_proposal_px : NULL;
}

static void int_candidate_wrk_clear_state_x_x_void_x(void) {
    int_candidate_wrk_x_int_val_cnt_support_elem=0;
}

/* Solve H*(x,y,1) = z*(u,v,1) for a measured sensor point. The usual
   physical ray test runs on this result, never on the proposal centre. */
static file_vision_any_x_recPoint_val_als_point_x int_candidate_wrk_unproject_point_x_x_point_mm(
    file_vision_any_x_recPoint_val_als_point_x prm_candidate_wrk_x_point_val_in_source_px) {
    file_vision_any_x_recPoint_val_als_point_x loc_candidate_wrk_x_point_val_stat_horizontal_x = {
        int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[0][0] -
            prm_candidate_wrk_x_point_val_in_source_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x *
                int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][0],
        int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[1][0] -
            prm_candidate_wrk_x_point_val_in_source_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x *
                int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][0]};
    file_vision_any_x_recPoint_val_als_point_x loc_candidate_wrk_x_point_val_stat_vertical_x = {
        int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[0][1] -
            prm_candidate_wrk_x_point_val_in_source_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x *
                int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][1],
        int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[1][1] -
            prm_candidate_wrk_x_point_val_in_source_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x *
                int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][1]};
    file_vision_any_x_recPoint_val_als_point_x loc_candidate_wrk_x_point_val_stat_offset_x = {
        prm_candidate_wrk_x_point_val_in_source_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x *
                int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][2] -
            int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[0][2],
        prm_candidate_wrk_x_point_val_in_source_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x *
                int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[2][2] -
            int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[1][2]};
    double loc_candidate_wrk_x_dbl_val_stat_determinant_x=int_vision_wrk_calculate_crossProduct_x_x_dbl_x(loc_candidate_wrk_x_point_val_stat_horizontal_x,loc_candidate_wrk_x_point_val_stat_vertical_x);
    if (!loc_candidate_wrk_x_dbl_val_stat_determinant_x) return (file_vision_any_x_recPoint_val_als_point_x){NAN,NAN};
    return (file_vision_any_x_recPoint_val_als_point_x){
        int_vision_wrk_calculate_crossProduct_x_x_dbl_x(
            loc_candidate_wrk_x_point_val_stat_offset_x, loc_candidate_wrk_x_point_val_stat_vertical_x) /
            loc_candidate_wrk_x_dbl_val_stat_determinant_x,
        int_vision_wrk_calculate_crossProduct_x_x_dbl_x(
            loc_candidate_wrk_x_point_val_stat_horizontal_x, loc_candidate_wrk_x_point_val_stat_offset_x) /
            loc_candidate_wrk_x_dbl_val_stat_determinant_x};
}

/* Work with undecoded finder centres, including incomplete QR grids.
   A lone finder guides a retry only. A decoded identity always wins.
   The diagonal between BL and TR locates the centre of a complete grid. */
static void int_candidate_wrk_collect_candidate_x_x_void_x(const file_recovery_any_x_recFinder_val_als_finder_x *prm_candidate_wrk_bor_finder_ptrC_in_finder_px,const uint8_t *prm_candidate_wrk_bor_u8_ptrC_in_assigned_elem,
                     double prm_candidate_wrk_x_dbl_val_in_scale_x,double prm_candidate_wrk_x_dbl_val_in_phase_px,double prm_candidate_wrk_x_dbl_val_in_halfWidth_x,double prm_candidate_wrk_x_dbl_val_in_halfHeight_x) {
    for (int loc_candidate_wrk_x_int_val_idx_first_elem=0;loc_candidate_wrk_x_int_val_idx_first_elem<int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->num_capstones;loc_candidate_wrk_x_int_val_idx_first_elem++) {
        if (prm_candidate_wrk_bor_u8_ptrC_in_assigned_elem[loc_candidate_wrk_x_int_val_idx_first_elem]) continue;
        file_vision_any_x_recPoint_val_als_point_x loc_candidate_wrk_x_point_val_stat_center_px =
            prm_candidate_wrk_bor_finder_ptrC_in_finder_px[loc_candidate_wrk_x_int_val_idx_first_elem]
                .fld_recovery_wrk_x_point_val_stat_center_px;
        double loc_candidate_wrk_x_dbl_val_stat_radius_px=prm_candidate_wrk_bor_finder_ptrC_in_finder_px[loc_candidate_wrk_x_int_val_idx_first_elem].fld_recovery_wrk_x_dbl_val_dim_width_px;
        int loc_candidate_wrk_x_int_val_cnt_support_elem=1;
        int loc_candidate_wrk_x_int_val_idx_grid_elem=int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->capstones[loc_candidate_wrk_x_int_val_idx_first_elem].qr_grid;
        if (loc_candidate_wrk_x_int_val_idx_grid_elem>=0 && int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->grids[loc_candidate_wrk_x_int_val_idx_grid_elem].grid_size>=21) {
            const struct quirc_grid *loc_candidate_wrk_bor_recQuircGrid_ptrC_in_grid_x=int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->grids+loc_candidate_wrk_x_int_val_idx_grid_elem;
            file_vision_any_x_recPoint_val_als_point_x loc_candidate_wrk_x_point_val_stat_first_px =
                int_recovery_wrk_get_finderCenter_x_x_point_px(&int_vision_wrk_own_recQuirc_ptr_stat_decoder_x
                        ->capstones[loc_candidate_wrk_bor_recQuircGrid_ptrC_in_grid_x->caps[0]]);
            file_vision_any_x_recPoint_val_als_point_x loc_candidate_wrk_x_point_val_stat_second_px =
                int_recovery_wrk_get_finderCenter_x_x_point_px(&int_vision_wrk_own_recQuirc_ptr_stat_decoder_x
                        ->capstones[loc_candidate_wrk_bor_recQuircGrid_ptrC_in_grid_x->caps[2]]);
            loc_candidate_wrk_x_point_val_stat_center_px = (file_vision_any_x_recPoint_val_als_point_x){
                (loc_candidate_wrk_x_point_val_stat_first_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
                    loc_candidate_wrk_x_point_val_stat_second_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x) *
                    .5,
                (loc_candidate_wrk_x_point_val_stat_first_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x +
                    loc_candidate_wrk_x_point_val_stat_second_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x) *
                    .5};
            loc_candidate_wrk_x_dbl_val_stat_radius_px =
                .25 *
                hypot(loc_candidate_wrk_x_point_val_stat_first_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
                          loc_candidate_wrk_x_point_val_stat_second_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
                    loc_candidate_wrk_x_point_val_stat_first_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x -
                        loc_candidate_wrk_x_point_val_stat_second_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x) *
                loc_candidate_wrk_bor_recQuircGrid_ptrC_in_grid_x->grid_size /
                (loc_candidate_wrk_bor_recQuircGrid_ptrC_in_grid_x->grid_size - 7);
            loc_candidate_wrk_x_int_val_cnt_support_elem=3;
        } else {
            for (int loc_candidate_wrk_x_int_val_idx_second_elem=0;loc_candidate_wrk_x_int_val_idx_second_elem<loc_candidate_wrk_x_int_val_idx_first_elem;loc_candidate_wrk_x_int_val_idx_second_elem++) {
                if (prm_candidate_wrk_bor_u8_ptrC_in_assigned_elem[loc_candidate_wrk_x_int_val_idx_second_elem]) continue;
                double loc_candidate_wrk_x_dbl_val_stat_width_px=prm_candidate_wrk_bor_finder_ptrC_in_finder_px[loc_candidate_wrk_x_int_val_idx_second_elem].fld_recovery_wrk_x_dbl_val_dim_width_px;
                if (fabs(loc_candidate_wrk_x_dbl_val_stat_radius_px-loc_candidate_wrk_x_dbl_val_stat_width_px)>.2*fmax(loc_candidate_wrk_x_dbl_val_stat_radius_px,loc_candidate_wrk_x_dbl_val_stat_width_px)) continue;
                file_vision_any_x_recPoint_val_als_point_x loc_candidate_wrk_x_point_val_stat_second_px =
                    prm_candidate_wrk_bor_finder_ptrC_in_finder_px[loc_candidate_wrk_x_int_val_idx_second_elem]
                        .fld_recovery_wrk_x_point_val_stat_center_px;
                double loc_candidate_wrk_x_dbl_val_len_diagonal_px =
                    hypot(loc_candidate_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
                              loc_candidate_wrk_x_point_val_stat_second_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
                        loc_candidate_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x -
                            loc_candidate_wrk_x_point_val_stat_second_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
                if (loc_candidate_wrk_x_dbl_val_len_diagonal_px<.8*(loc_candidate_wrk_x_dbl_val_stat_width_px+loc_candidate_wrk_x_dbl_val_stat_radius_px) || loc_candidate_wrk_x_dbl_val_len_diagonal_px>(loc_candidate_wrk_x_dbl_val_stat_width_px+loc_candidate_wrk_x_dbl_val_stat_radius_px)*(QUIRC_MAX_GRID_SIZE-7)*sqrt(.5)/7) continue;
                loc_candidate_wrk_x_point_val_stat_center_px = (file_vision_any_x_recPoint_val_als_point_x){
                    (loc_candidate_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
                        loc_candidate_wrk_x_point_val_stat_second_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x) *
                        .5,
                    (loc_candidate_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x +
                        loc_candidate_wrk_x_point_val_stat_second_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x) *
                        .5};
                loc_candidate_wrk_x_dbl_val_stat_radius_px=.25*(loc_candidate_wrk_x_dbl_val_len_diagonal_px+(loc_candidate_wrk_x_dbl_val_stat_width_px+loc_candidate_wrk_x_dbl_val_stat_radius_px)*.5)*sqrt(2.);
                loc_candidate_wrk_x_int_val_cnt_support_elem=2;
                break;
            }
        }
        if (loc_candidate_wrk_x_int_val_cnt_support_elem<=int_candidate_wrk_x_int_val_cnt_support_elem) continue;
        loc_candidate_wrk_x_dbl_val_stat_radius_px*=prm_candidate_wrk_x_dbl_val_in_scale_x;
        if (int_tray_wrk_x_int_val_flag_isCloseUp_x) {
            loc_candidate_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x *=
                prm_candidate_wrk_x_dbl_val_in_scale_x;
            loc_candidate_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x *=
                prm_candidate_wrk_x_dbl_val_in_scale_x;
        } else {
            file_vision_any_x_recPoint_val_als_point_x loc_candidate_wrk_x_point_val_stat_offset_mm = {
                (loc_candidate_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
                    prm_candidate_wrk_x_dbl_val_in_phase_px - int_vision_wrk_x_int_val_dim_decoderWidth_px * .5) *
                    prm_candidate_wrk_x_dbl_val_in_scale_x,
                (loc_candidate_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x +
                    prm_candidate_wrk_x_dbl_val_in_phase_px - int_vision_wrk_x_int_val_dim_decoderHeight_px * .5) *
                    prm_candidate_wrk_x_dbl_val_in_scale_x};
            if (!int_volume_wrk_is_uniquePoint_x_x_int_x(loc_candidate_wrk_x_point_val_stat_offset_mm,prm_candidate_wrk_x_dbl_val_in_halfWidth_x,prm_candidate_wrk_x_dbl_val_in_halfHeight_x)) continue;
            file_vision_any_x_recPoint_val_als_point_x loc_candidate_wrk_x_point_val_stat_center_mm = {
                int_volume_wrk_x_point_val_stat_origin_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
                    loc_candidate_wrk_x_point_val_stat_offset_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
                int_volume_wrk_x_point_val_stat_origin_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x +
                    loc_candidate_wrk_x_point_val_stat_offset_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x};
            loc_candidate_wrk_x_point_val_stat_center_px = int_vision_wrk_map_point_x_x_point_px(
                loc_candidate_wrk_x_point_val_stat_center_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
                loc_candidate_wrk_x_point_val_stat_center_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
            file_vision_any_x_recPoint_val_als_point_x loc_candidate_wrk_x_point_val_stat_right_px =
                int_vision_wrk_map_point_x_x_point_px(
                    loc_candidate_wrk_x_point_val_stat_center_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
                        loc_candidate_wrk_x_dbl_val_stat_radius_px,
                    loc_candidate_wrk_x_point_val_stat_center_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
            file_vision_any_x_recPoint_val_als_point_x loc_candidate_wrk_x_point_val_stat_down_px =
                int_vision_wrk_map_point_x_x_point_px(
                    loc_candidate_wrk_x_point_val_stat_center_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
                    loc_candidate_wrk_x_point_val_stat_center_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x +
                        loc_candidate_wrk_x_dbl_val_stat_radius_px);
            loc_candidate_wrk_x_dbl_val_stat_radius_px =
                fmax(hypot(loc_candidate_wrk_x_point_val_stat_right_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
                               loc_candidate_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
                         loc_candidate_wrk_x_point_val_stat_right_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x -
                             loc_candidate_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x),
                    hypot(loc_candidate_wrk_x_point_val_stat_down_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
                              loc_candidate_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
                        loc_candidate_wrk_x_point_val_stat_down_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x -
                            loc_candidate_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x));
        }
        if (!(loc_candidate_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x >=
                    int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px &&
                loc_candidate_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x >=
                    int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px &&
                loc_candidate_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
                        int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px <
                    int_vision_wrk_x_uint_val_dim_width_px &&
                loc_candidate_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x -
                        int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px <
                    int_vision_wrk_x_uint_val_dim_height_px &&
                isfinite(loc_candidate_wrk_x_dbl_val_stat_radius_px) && loc_candidate_wrk_x_dbl_val_stat_radius_px > 0))
            continue;
        int_candidate_wrk_x_detection_val_stat_proposal_px = (file_vision_any_x_recDetection_val_als_detection_x){
            loc_candidate_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
            loc_candidate_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x,
            loc_candidate_wrk_x_dbl_val_stat_radius_px};
        int_candidate_wrk_x_int_val_cnt_support_elem=loc_candidate_wrk_x_int_val_cnt_support_elem;
    }
}
