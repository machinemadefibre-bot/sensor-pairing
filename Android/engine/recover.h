#ifndef mac_recovery_any_x_x_x_flag_isHeaderIncluded_x
#define mac_recovery_any_x_x_x_flag_isHeaderIncluded_x

/* Coordinate (0,0) is the centre of the first module. The axes are the
   measured module vectors, so rotation and unequal scales are retained. */
typedef struct {
    file_vision_any_x_recPoint_val_als_point_x fld_recovery_wrk_x_point_val_stat_origin_x,
        fld_recovery_wrk_x_point_val_stat_horizontalAxis_x, fld_recovery_wrk_x_point_val_stat_verticalAxis_x;
} file_recovery_any_x_recModuleGrid_val_als_moduleGrid_x;

static file_vision_any_x_recPoint_val_als_point_x int_recovery_wrk_get_finderCenter_x_x_point_px(
    const struct quirc_capstone *prm_recovery_wrk_bor_recQuircCapstone_ptrC_in_finderPattern_x) {
    file_vision_any_x_recPoint_val_als_point_x loc_recovery_wrk_x_point_val_stat_center_px={0};
    for (int loc_recovery_wrk_x_int_val_idx_cornerIndex_elem = 0; loc_recovery_wrk_x_int_val_idx_cornerIndex_elem < 4;
        loc_recovery_wrk_x_int_val_idx_cornerIndex_elem++) {
        loc_recovery_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +=
            .25 *
            prm_recovery_wrk_bor_recQuircCapstone_ptrC_in_finderPattern_x->corners[loc_recovery_wrk_x_int_val_idx_cornerIndex_elem].x;
        loc_recovery_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x +=
            .25 *
            prm_recovery_wrk_bor_recQuircCapstone_ptrC_in_finderPattern_x->corners[loc_recovery_wrk_x_int_val_idx_cornerIndex_elem].y;
    }
    return loc_recovery_wrk_x_point_val_stat_center_px;
}
static inline file_vision_any_x_recPoint_val_als_point_x int_recovery_wrk_move_gridPoint_x_x_point_px(
    file_vision_any_x_recPoint_val_als_point_x prm_recovery_wrk_x_point_val_in_point_px,
    file_vision_any_x_recPoint_val_als_point_x prm_recovery_wrk_x_point_val_in_horizontalAxis_x,
    file_vision_any_x_recPoint_val_als_point_x prm_recovery_wrk_x_point_val_in_verticalAxis_x,
    double prm_recovery_wrk_x_dbl_val_in_horizontalCoordinate_module,
    double prm_recovery_wrk_x_dbl_val_in_verticalCoordinate_module) {
    return (file_vision_any_x_recPoint_val_als_point_x){
        prm_recovery_wrk_x_point_val_in_point_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
            prm_recovery_wrk_x_dbl_val_in_horizontalCoordinate_module *
                prm_recovery_wrk_x_point_val_in_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
            prm_recovery_wrk_x_dbl_val_in_verticalCoordinate_module *
                prm_recovery_wrk_x_point_val_in_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
        prm_recovery_wrk_x_point_val_in_point_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x +
            prm_recovery_wrk_x_dbl_val_in_horizontalCoordinate_module *
                prm_recovery_wrk_x_point_val_in_horizontalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x +
            prm_recovery_wrk_x_dbl_val_in_verticalCoordinate_module *
                prm_recovery_wrk_x_point_val_in_verticalAxis_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x};
}
static file_recovery_any_x_recModuleGrid_val_als_moduleGrid_x int_recovery_wrk_create_moduleGrid_x_x_moduleGrid_x(
    const file_vision_any_x_recPoint_val_als_point_x prm_recovery_wrk_bor_point_ptrC_in_finderCenter_px[3],
    int prm_recovery_wrk_x_int_val_in_gridWidth_module) {
    double loc_recovery_wrk_x_dbl_val_stat_moduleScale_x=1./(prm_recovery_wrk_x_int_val_in_gridWidth_module-7);
    file_vision_any_x_recPoint_val_als_point_x loc_recovery_wrk_x_point_val_stat_horizontalAxis_x = {
        (prm_recovery_wrk_bor_point_ptrC_in_finderCenter_px[2].fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
            prm_recovery_wrk_bor_point_ptrC_in_finderCenter_px[1].fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x) *
            loc_recovery_wrk_x_dbl_val_stat_moduleScale_x,
        (prm_recovery_wrk_bor_point_ptrC_in_finderCenter_px[2].fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x -
            prm_recovery_wrk_bor_point_ptrC_in_finderCenter_px[1].fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x) *
            loc_recovery_wrk_x_dbl_val_stat_moduleScale_x};
    file_vision_any_x_recPoint_val_als_point_x loc_recovery_wrk_x_point_val_stat_verticalAxis_x = {
        (prm_recovery_wrk_bor_point_ptrC_in_finderCenter_px[0].fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
            prm_recovery_wrk_bor_point_ptrC_in_finderCenter_px[1].fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x) *
            loc_recovery_wrk_x_dbl_val_stat_moduleScale_x,
        (prm_recovery_wrk_bor_point_ptrC_in_finderCenter_px[0].fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x -
            prm_recovery_wrk_bor_point_ptrC_in_finderCenter_px[1].fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x) *
            loc_recovery_wrk_x_dbl_val_stat_moduleScale_x};
    return (file_recovery_any_x_recModuleGrid_val_als_moduleGrid_x){
        int_recovery_wrk_move_gridPoint_x_x_point_px(prm_recovery_wrk_bor_point_ptrC_in_finderCenter_px[1],
            loc_recovery_wrk_x_point_val_stat_horizontalAxis_x,
            loc_recovery_wrk_x_point_val_stat_verticalAxis_x,
            -3,
            -3),
        loc_recovery_wrk_x_point_val_stat_horizontalAxis_x,
        loc_recovery_wrk_x_point_val_stat_verticalAxis_x};
}
static inline int int_recovery_wrk_get_cellLuminance_x_x_int_x(
    const file_recovery_any_x_recModuleGrid_val_als_moduleGrid_x *prm_recovery_wrk_bor_moduleGrid_ptrC_in_moduleGrid_x,
    const uint8_t *prm_recovery_wrk_bor_u8_ptrC_in_source_px,
    double prm_recovery_wrk_x_dbl_val_in_horizontalCoordinate_module,
    double prm_recovery_wrk_x_dbl_val_in_verticalCoordinate_module) {
    file_vision_any_x_recPoint_val_als_point_x loc_recovery_wrk_x_point_val_stat_point_px =
        int_recovery_wrk_move_gridPoint_x_x_point_px(
            prm_recovery_wrk_bor_moduleGrid_ptrC_in_moduleGrid_x->fld_recovery_wrk_x_point_val_stat_origin_x,
            prm_recovery_wrk_bor_moduleGrid_ptrC_in_moduleGrid_x->fld_recovery_wrk_x_point_val_stat_horizontalAxis_x,
            prm_recovery_wrk_bor_moduleGrid_ptrC_in_moduleGrid_x->fld_recovery_wrk_x_point_val_stat_verticalAxis_x,
            prm_recovery_wrk_x_dbl_val_in_horizontalCoordinate_module,
            prm_recovery_wrk_x_dbl_val_in_verticalCoordinate_module);
    return int_pixel_wrk_sample_grayscalePixel_x_x_u8_x(prm_recovery_wrk_bor_u8_ptrC_in_source_px,
        int_vision_wrk_x_int_val_dim_decoderWidth_px,
        int_vision_wrk_x_int_val_dim_decoderHeight_px,
        loc_recovery_wrk_x_point_val_stat_point_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
        loc_recovery_wrk_x_point_val_stat_point_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
}
static inline int int_recovery_wrk_get_ringIndex_x_x_int_x(
    int prm_recovery_wrk_x_int_val_in_horizontalCoordinate_module, int prm_recovery_wrk_x_int_val_in_verticalCoordinate_module) {
    int loc_recovery_wrk_x_int_val_stat_horizontalDifference_module =
            abs(prm_recovery_wrk_x_int_val_in_horizontalCoordinate_module - 3),
        loc_recovery_wrk_x_int_val_stat_verticalDifference_module = abs(prm_recovery_wrk_x_int_val_in_verticalCoordinate_module - 3);
    return loc_recovery_wrk_x_int_val_stat_horizontalDifference_module > loc_recovery_wrk_x_int_val_stat_verticalDifference_module
               ? loc_recovery_wrk_x_int_val_stat_horizontalDifference_module
               : loc_recovery_wrk_x_int_val_stat_verticalDifference_module;
}
static inline int int_recovery_wrk_is_whiteFinderCell_x_x_int_x(
    int prm_recovery_wrk_x_int_val_in_horizontalCoordinate_module, int prm_recovery_wrk_x_int_val_in_verticalCoordinate_module) {
    int loc_recovery_wrk_x_int_val_idx_ringIndex_elem = int_recovery_wrk_get_ringIndex_x_x_int_x(
        prm_recovery_wrk_x_int_val_in_horizontalCoordinate_module, prm_recovery_wrk_x_int_val_in_verticalCoordinate_module);
    return loc_recovery_wrk_x_int_val_idx_ringIndex_elem==2 || loc_recovery_wrk_x_int_val_idx_ringIndex_elem==4;
}

/* Only the regular QR function patterns determine the fit. The three
   finders include their inward separator. Versions >=2 have an alignment
   pattern centred at (n-7,n-7), even if other alignment patterns exist. */
static int int_recovery_wrk_calculate_fitScore_x_x_int_x(
    const file_recovery_any_x_recModuleGrid_val_als_moduleGrid_x *prm_recovery_wrk_bor_moduleGrid_ptrC_in_grid_x,
    const uint8_t *prm_recovery_wrk_bor_u8_ptrC_in_source_px,
    int prm_recovery_wrk_x_int_val_in_gridWidth_module) {
    int loc_recovery_wrk_x_int_val_stat_score_x=0;
    for (int loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module = 0;
        loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module < 8;
        loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module++)
        for (int loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module = 0;
            loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module < 8;
            loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module++) {
            int loc_recovery_wrk_x_int_val_stat_sum_x =
                int_recovery_wrk_get_cellLuminance_x_x_int_x(prm_recovery_wrk_bor_moduleGrid_ptrC_in_grid_x,
                    prm_recovery_wrk_bor_u8_ptrC_in_source_px,
                    loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module,
                    loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module) +
                int_recovery_wrk_get_cellLuminance_x_x_int_x(prm_recovery_wrk_bor_moduleGrid_ptrC_in_grid_x,
                    prm_recovery_wrk_bor_u8_ptrC_in_source_px,
                    prm_recovery_wrk_x_int_val_in_gridWidth_module - 1 - loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module,
                    loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module) +
                int_recovery_wrk_get_cellLuminance_x_x_int_x(prm_recovery_wrk_bor_moduleGrid_ptrC_in_grid_x,
                    prm_recovery_wrk_bor_u8_ptrC_in_source_px,
                    loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module,
                    prm_recovery_wrk_x_int_val_in_gridWidth_module - 1 - loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module);
            loc_recovery_wrk_x_int_val_stat_score_x +=
                int_recovery_wrk_is_whiteFinderCell_x_x_int_x(loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module,
                    loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module)
                    ? loc_recovery_wrk_x_int_val_stat_sum_x
                    : -loc_recovery_wrk_x_int_val_stat_sum_x;
        }
    for (int loc_recovery_wrk_x_int_val_idx_position_elem = 8;
        loc_recovery_wrk_x_int_val_idx_position_elem < prm_recovery_wrk_x_int_val_in_gridWidth_module - 8;
        loc_recovery_wrk_x_int_val_idx_position_elem++)
        loc_recovery_wrk_x_int_val_stat_score_x +=
            (loc_recovery_wrk_x_int_val_idx_position_elem & 1 ? 1 : -1) *
            (int_recovery_wrk_get_cellLuminance_x_x_int_x(prm_recovery_wrk_bor_moduleGrid_ptrC_in_grid_x,
                 prm_recovery_wrk_bor_u8_ptrC_in_source_px,
                 6,
                 loc_recovery_wrk_x_int_val_idx_position_elem) +
                int_recovery_wrk_get_cellLuminance_x_x_int_x(prm_recovery_wrk_bor_moduleGrid_ptrC_in_grid_x,
                    prm_recovery_wrk_bor_u8_ptrC_in_source_px,
                    loc_recovery_wrk_x_int_val_idx_position_elem,
                    6));
    if (prm_recovery_wrk_x_int_val_in_gridWidth_module>21)
        for (int loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module = 0;
            loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module < 5;
            loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module++)
            for (int loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module = 0;
                loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module < 5;
                loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module++)
                loc_recovery_wrk_x_int_val_stat_score_x +=
                    (int_recovery_wrk_get_ringIndex_x_x_int_x(loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module + 1,
                         loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module + 1) == 1
                            ? 1
                            : -1) *
                    int_recovery_wrk_get_cellLuminance_x_x_int_x(prm_recovery_wrk_bor_moduleGrid_ptrC_in_grid_x,
                        prm_recovery_wrk_bor_u8_ptrC_in_source_px,
                        prm_recovery_wrk_x_int_val_in_gridWidth_module - 9 +
                            loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module,
                        prm_recovery_wrk_x_int_val_in_gridWidth_module - 9 + loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module);
    return loc_recovery_wrk_x_int_val_stat_score_x;
}
static file_recovery_any_x_recModuleGrid_val_als_moduleGrid_x int_recovery_wrk_refine_moduleGrid_x_x_moduleGrid_x(
    file_vision_any_x_recPoint_val_als_point_x prm_recovery_wrk_bor_point_ptr_in_finderCenter_px[3],
    int prm_recovery_wrk_x_int_val_in_gridWidth_module,
    const uint8_t *prm_recovery_wrk_bor_u8_ptrC_in_source_px) {
    file_recovery_any_x_recModuleGrid_val_als_moduleGrid_x loc_recovery_wrk_x_moduleGrid_val_stat_grid_x =
        int_recovery_wrk_create_moduleGrid_x_x_moduleGrid_x(
            prm_recovery_wrk_bor_point_ptr_in_finderCenter_px, prm_recovery_wrk_x_int_val_in_gridWidth_module);
    int loc_recovery_wrk_x_int_val_stat_best_x =
        int_recovery_wrk_calculate_fitScore_x_x_int_x(&loc_recovery_wrk_x_moduleGrid_val_stat_grid_x,
            prm_recovery_wrk_bor_u8_ptrC_in_source_px,
            prm_recovery_wrk_x_int_val_in_gridWidth_module);
    /* Search inside one module in decreasing steps. Each accepted
       displacement improves agreement with the fixed patterns. */
    for (double loc_recovery_wrk_x_dbl_val_stat_step_x = .5; loc_recovery_wrk_x_dbl_val_stat_step_x >= 1. / 32;
        loc_recovery_wrk_x_dbl_val_stat_step_x *= .5) {
        for (int loc_recovery_wrk_x_int_val_idx_finderIndex_elem = 0; loc_recovery_wrk_x_int_val_idx_finderIndex_elem < 3;
            loc_recovery_wrk_x_int_val_idx_finderIndex_elem++) {
            file_vision_any_x_recPoint_val_als_point_x
                loc_recovery_wrk_x_point_val_stat_start_x =
                    prm_recovery_wrk_bor_point_ptr_in_finderCenter_px[loc_recovery_wrk_x_int_val_idx_finderIndex_elem],
                loc_recovery_wrk_x_point_val_stat_next_x = loc_recovery_wrk_x_point_val_stat_start_x;
            file_recovery_any_x_recModuleGrid_val_als_moduleGrid_x loc_recovery_wrk_x_moduleGrid_val_stat_previousGrid_x =
                loc_recovery_wrk_x_moduleGrid_val_stat_grid_x;
            for (int loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module = -1;
                loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module <= 1;
                loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module++)
                for (int loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module = -1;
                    loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module <= 1;
                    loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module++) {
                    if (!loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module &&
                        !loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module)
                        continue;
                    prm_recovery_wrk_bor_point_ptr_in_finderCenter_px[loc_recovery_wrk_x_int_val_idx_finderIndex_elem] =
                        int_recovery_wrk_move_gridPoint_x_x_point_px(loc_recovery_wrk_x_point_val_stat_start_x,
                            loc_recovery_wrk_x_moduleGrid_val_stat_previousGrid_x.fld_recovery_wrk_x_point_val_stat_horizontalAxis_x,
                            loc_recovery_wrk_x_moduleGrid_val_stat_previousGrid_x.fld_recovery_wrk_x_point_val_stat_verticalAxis_x,
                            loc_recovery_wrk_x_dbl_val_stat_step_x * loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module,
                            loc_recovery_wrk_x_dbl_val_stat_step_x * loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module);
                    file_recovery_any_x_recModuleGrid_val_als_moduleGrid_x loc_recovery_wrk_x_moduleGrid_val_stat_candidate_x =
                        int_recovery_wrk_create_moduleGrid_x_x_moduleGrid_x(
                            prm_recovery_wrk_bor_point_ptr_in_finderCenter_px, prm_recovery_wrk_x_int_val_in_gridWidth_module);
                    int loc_recovery_wrk_x_int_val_stat_score_x =
                        int_recovery_wrk_calculate_fitScore_x_x_int_x(&loc_recovery_wrk_x_moduleGrid_val_stat_candidate_x,
                            prm_recovery_wrk_bor_u8_ptrC_in_source_px,
                            prm_recovery_wrk_x_int_val_in_gridWidth_module);
                    if (loc_recovery_wrk_x_int_val_stat_score_x > loc_recovery_wrk_x_int_val_stat_best_x) {
                        loc_recovery_wrk_x_int_val_stat_best_x = loc_recovery_wrk_x_int_val_stat_score_x;
                        loc_recovery_wrk_x_moduleGrid_val_stat_grid_x = loc_recovery_wrk_x_moduleGrid_val_stat_candidate_x;
                        loc_recovery_wrk_x_point_val_stat_next_x =
                            prm_recovery_wrk_bor_point_ptr_in_finderCenter_px[loc_recovery_wrk_x_int_val_idx_finderIndex_elem];
                    }
                }
            prm_recovery_wrk_bor_point_ptr_in_finderCenter_px[loc_recovery_wrk_x_int_val_idx_finderIndex_elem] =
                loc_recovery_wrk_x_point_val_stat_next_x;
        }
    }
    return loc_recovery_wrk_x_moduleGrid_val_stat_grid_x;
}

/* Do not promote a geometric hypothesis unless the image supports every
   part of all three finders: dark centre, white ring and dark rim. */
static int int_recovery_wrk_has_finderPattern_x_x_int_x(const int *prm_recovery_wrk_bor_int_ptrC_in_levelMap_x,
    int prm_recovery_wrk_x_int_val_in_gridWidth_module,
    int prm_recovery_wrk_x_int_val_in_startHorizontalCoordinate_module,
    int prm_recovery_wrk_x_int_val_in_startVerticalCoordinate_module,
    double prm_recovery_wrk_x_dbl_val_in_threshold_x) {
    int loc_recovery_wrk_own_int_arr3_stat_vote_x[3]={0};
    for (int loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module = 0;
        loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module < 7;
        loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module++)
        for (int loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module = 0;
            loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module < 7;
            loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module++) {
            int loc_recovery_wrk_x_int_val_idx_ringIndex_elem = int_recovery_wrk_get_ringIndex_x_x_int_x(
                loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module, loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module);
            int loc_recovery_wrk_x_int_val_stat_isDark_x =
                prm_recovery_wrk_bor_int_ptrC_in_levelMap_x[(prm_recovery_wrk_x_int_val_in_startVerticalCoordinate_module +
                                                                loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module) *
                                                                prm_recovery_wrk_x_int_val_in_gridWidth_module +
                                                            prm_recovery_wrk_x_int_val_in_startHorizontalCoordinate_module +
                                                            loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module] <
                prm_recovery_wrk_x_dbl_val_in_threshold_x;
            loc_recovery_wrk_own_int_arr3_stat_vote_x[loc_recovery_wrk_x_int_val_idx_ringIndex_elem < 2
                                                          ? 0
                                                          : loc_recovery_wrk_x_int_val_idx_ringIndex_elem - 1] +=
                loc_recovery_wrk_x_int_val_stat_isDark_x == (loc_recovery_wrk_x_int_val_idx_ringIndex_elem != 2) ? 1 : -1;
        }
    return loc_recovery_wrk_own_int_arr3_stat_vote_x[0] > 0 && loc_recovery_wrk_own_int_arr3_stat_vote_x[1] > 0 &&
           loc_recovery_wrk_own_int_arr3_stat_vote_x[2] > 0;
}
static int int_recovery_wrk_recover_code_x_x_int_x(
    file_vision_any_x_recPoint_val_als_point_x prm_recovery_wrk_bor_point_ptr_out_finderCenter_px[3],
    int prm_recovery_wrk_x_int_val_in_gridWidth_module,
    const uint8_t *prm_recovery_wrk_bor_u8_ptrC_in_source_px,
    struct quirc_code *prm_recovery_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x,
    struct quirc_data *prm_recovery_wrk_bor_recQuircData_ptr_out_decodedData_x) {
    file_recovery_any_x_recModuleGrid_val_als_moduleGrid_x loc_recovery_wrk_x_moduleGrid_val_stat_grid_x =
        int_recovery_wrk_refine_moduleGrid_x_x_moduleGrid_x(prm_recovery_wrk_bor_point_ptr_out_finderCenter_px,
            prm_recovery_wrk_x_int_val_in_gridWidth_module,
            prm_recovery_wrk_bor_u8_ptrC_in_source_px);
    int loc_recovery_wrk_own_int_arr31329_stat_levelMap_x[QUIRC_MAX_GRID_SIZE*QUIRC_MAX_GRID_SIZE];
    int loc_recovery_wrk_own_int_arr31329_stat_contrast_x[QUIRC_MAX_GRID_SIZE*QUIRC_MAX_GRID_SIZE];
    /* Sample the central patch at the same offsets as the quirc fit.
       Square the sum to approximate linear light. The common divisor
       cancels during thresholding. 12*(9*255)^2 fits in a signed int. */
    for (int loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module = 0;
        loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module < prm_recovery_wrk_x_int_val_in_gridWidth_module;
        loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module++)
        for (int loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module = 0;
            loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module < prm_recovery_wrk_x_int_val_in_gridWidth_module;
            loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module++) {
            int loc_recovery_wrk_x_int_val_stat_sum_x = 0;
            for (int loc_recovery_wrk_x_int_val_idx_secondIndex_elem = -1; loc_recovery_wrk_x_int_val_idx_secondIndex_elem <= 1;
                loc_recovery_wrk_x_int_val_idx_secondIndex_elem++)
                for (int loc_recovery_wrk_x_int_val_idx_position_elem = -1; loc_recovery_wrk_x_int_val_idx_position_elem <= 1;
                    loc_recovery_wrk_x_int_val_idx_position_elem++)
                    loc_recovery_wrk_x_int_val_stat_sum_x += int_recovery_wrk_get_cellLuminance_x_x_int_x(
                        &loc_recovery_wrk_x_moduleGrid_val_stat_grid_x,
                        prm_recovery_wrk_bor_u8_ptrC_in_source_px,
                        loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module + loc_recovery_wrk_x_int_val_idx_position_elem * .2,
                        loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module +
                            loc_recovery_wrk_x_int_val_idx_secondIndex_elem * .2);
            loc_recovery_wrk_own_int_arr31329_stat_levelMap_x[loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module *
                                                                  prm_recovery_wrk_x_int_val_in_gridWidth_module +
                                                              loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module] =
                loc_recovery_wrk_x_int_val_stat_sum_x * loc_recovery_wrk_x_int_val_stat_sum_x;
        }
    /* Unsharp masking in module units, with replicated outer edges. */
    for (int loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module = 0;
        loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module < prm_recovery_wrk_x_int_val_in_gridWidth_module;
        loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module++)
        for (int loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module = 0;
            loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module < prm_recovery_wrk_x_int_val_in_gridWidth_module;
            loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module++) {
            int loc_recovery_wrk_x_int_val_idx_position_elem =
                loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module * prm_recovery_wrk_x_int_val_in_gridWidth_module +
                loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module;
            int loc_recovery_wrk_x_int_val_stat_sum_x =
                loc_recovery_wrk_own_int_arr31329_stat_levelMap_x[loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module
                                                                      ? loc_recovery_wrk_x_int_val_idx_position_elem - 1
                                                                      : loc_recovery_wrk_x_int_val_idx_position_elem] +
                loc_recovery_wrk_own_int_arr31329_stat_levelMap_x[loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module + 1 <
                                                                          prm_recovery_wrk_x_int_val_in_gridWidth_module
                                                                      ? loc_recovery_wrk_x_int_val_idx_position_elem + 1
                                                                      : loc_recovery_wrk_x_int_val_idx_position_elem] +
                loc_recovery_wrk_own_int_arr31329_stat_levelMap_x[loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module
                                                                      ? loc_recovery_wrk_x_int_val_idx_position_elem -
                                                                            prm_recovery_wrk_x_int_val_in_gridWidth_module
                                                                      : loc_recovery_wrk_x_int_val_idx_position_elem] +
                loc_recovery_wrk_own_int_arr31329_stat_levelMap_x[loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module + 1 <
                                                                          prm_recovery_wrk_x_int_val_in_gridWidth_module
                                                                      ? loc_recovery_wrk_x_int_val_idx_position_elem +
                                                                            prm_recovery_wrk_x_int_val_in_gridWidth_module
                                                                      : loc_recovery_wrk_x_int_val_idx_position_elem];
            loc_recovery_wrk_own_int_arr31329_stat_contrast_x[loc_recovery_wrk_x_int_val_idx_position_elem] =
                12 * loc_recovery_wrk_own_int_arr31329_stat_levelMap_x[loc_recovery_wrk_x_int_val_idx_position_elem] -
                2 * loc_recovery_wrk_x_int_val_stat_sum_x;
        }
    double loc_recovery_wrk_own_dbl_arr2_stat_colorList_x[2]={0};
    for (int loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module = 0;
        loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module < 8;
        loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module++)
        for (int loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module = 0;
            loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module < 8;
            loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module++)
            loc_recovery_wrk_own_dbl_arr2_stat_colorList_x[int_recovery_wrk_is_whiteFinderCell_x_x_int_x(
                loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module,
                loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module)] +=
                loc_recovery_wrk_own_int_arr31329_stat_contrast_x[loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module *
                                                                      prm_recovery_wrk_x_int_val_in_gridWidth_module +
                                                                  loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module] +
                loc_recovery_wrk_own_int_arr31329_stat_contrast_x[loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module *
                                                                      prm_recovery_wrk_x_int_val_in_gridWidth_module +
                                                                  prm_recovery_wrk_x_int_val_in_gridWidth_module - 1 -
                                                                  loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module] +
                loc_recovery_wrk_own_int_arr31329_stat_contrast_x[(prm_recovery_wrk_x_int_val_in_gridWidth_module - 1 -
                                                                      loc_recovery_wrk_x_int_val_stat_verticalCoordinate_module) *
                                                                      prm_recovery_wrk_x_int_val_in_gridWidth_module +
                                                                  loc_recovery_wrk_x_int_val_stat_horizontalCoordinate_module];
    /* Each 8x8 finder and separator contains 33 dark and 31 white cells. */
    double loc_recovery_wrk_x_dbl_val_stat_black_x = loc_recovery_wrk_own_dbl_arr2_stat_colorList_x[0] / 99,
           loc_recovery_wrk_x_dbl_val_stat_white_x = loc_recovery_wrk_own_dbl_arr2_stat_colorList_x[1] / 93;
    double loc_recovery_wrk_x_dbl_val_stat_threshold_x =
        .5 * (loc_recovery_wrk_x_dbl_val_stat_black_x + loc_recovery_wrk_x_dbl_val_stat_white_x);
    if (loc_recovery_wrk_x_dbl_val_stat_white_x <= loc_recovery_wrk_x_dbl_val_stat_black_x ||
        !int_recovery_wrk_has_finderPattern_x_x_int_x(loc_recovery_wrk_own_int_arr31329_stat_contrast_x,
            prm_recovery_wrk_x_int_val_in_gridWidth_module,
            0,
            0,
            loc_recovery_wrk_x_dbl_val_stat_threshold_x) ||
        !int_recovery_wrk_has_finderPattern_x_x_int_x(loc_recovery_wrk_own_int_arr31329_stat_contrast_x,
            prm_recovery_wrk_x_int_val_in_gridWidth_module,
            prm_recovery_wrk_x_int_val_in_gridWidth_module - 7,
            0,
            loc_recovery_wrk_x_dbl_val_stat_threshold_x) ||
        !int_recovery_wrk_has_finderPattern_x_x_int_x(loc_recovery_wrk_own_int_arr31329_stat_contrast_x,
            prm_recovery_wrk_x_int_val_in_gridWidth_module,
            0,
            prm_recovery_wrk_x_int_val_in_gridWidth_module - 7,
            loc_recovery_wrk_x_dbl_val_stat_threshold_x))
        return 0;

    memset(prm_recovery_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x,0,sizeof *prm_recovery_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x);
    prm_recovery_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x->size=prm_recovery_wrk_x_int_val_in_gridWidth_module;
    for (int loc_recovery_wrk_x_int_val_idx_position_elem = 0;
        loc_recovery_wrk_x_int_val_idx_position_elem <
        prm_recovery_wrk_x_int_val_in_gridWidth_module * prm_recovery_wrk_x_int_val_in_gridWidth_module;
        loc_recovery_wrk_x_int_val_idx_position_elem++)
        prm_recovery_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x->cell_bitmap[loc_recovery_wrk_x_int_val_idx_position_elem >> 3] |=
            (loc_recovery_wrk_own_int_arr31329_stat_contrast_x[loc_recovery_wrk_x_int_val_idx_position_elem] <
                loc_recovery_wrk_x_dbl_val_stat_threshold_x)
            << (loc_recovery_wrk_x_int_val_idx_position_elem & 7);
    if (!int_vision_wrk_decode_moduleGrid_x_x_int_x(
            prm_recovery_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x, prm_recovery_wrk_bor_recQuircData_ptr_out_decodedData_x))
        return 0;
    for (int loc_recovery_wrk_x_int_val_idx_secondIndex_elem = 0; loc_recovery_wrk_x_int_val_idx_secondIndex_elem < 4;
        loc_recovery_wrk_x_int_val_idx_secondIndex_elem++) {
        file_vision_any_x_recPoint_val_als_point_x loc_recovery_wrk_x_point_val_stat_corner_px =
            int_recovery_wrk_move_gridPoint_x_x_point_px(
                loc_recovery_wrk_x_moduleGrid_val_stat_grid_x.fld_recovery_wrk_x_point_val_stat_origin_x,
                loc_recovery_wrk_x_moduleGrid_val_stat_grid_x.fld_recovery_wrk_x_point_val_stat_horizontalAxis_x,
                loc_recovery_wrk_x_moduleGrid_val_stat_grid_x.fld_recovery_wrk_x_point_val_stat_verticalAxis_x,
                ((loc_recovery_wrk_x_int_val_idx_secondIndex_elem == 1 || loc_recovery_wrk_x_int_val_idx_secondIndex_elem == 2)
                        ? prm_recovery_wrk_x_int_val_in_gridWidth_module
                        : 0) -
                    .5,
                (loc_recovery_wrk_x_int_val_idx_secondIndex_elem >= 2 ? prm_recovery_wrk_x_int_val_in_gridWidth_module : 0) - .5);
        prm_recovery_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x->corners[loc_recovery_wrk_x_int_val_idx_secondIndex_elem] =
            (struct quirc_point){
                lround(loc_recovery_wrk_x_point_val_stat_corner_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x),
                lround(loc_recovery_wrk_x_point_val_stat_corner_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x)};
    }
    return 1;
}

/* Perspective estimates from individual softened finder rims may diverge.
   In a rectified area, build QR proposals from comparable finder widths
   and centre spacing. Reuse quirc's 20% neighbour tolerance. */
typedef struct {
    file_vision_any_x_recPoint_val_als_point_x fld_recovery_wrk_x_point_val_stat_center_px;
    double fld_recovery_wrk_x_dbl_val_dim_width_px;
} file_recovery_any_x_recFinder_val_als_finder_x;
static file_recovery_any_x_recFinder_val_als_finder_x int_recovery_wrk_measure_finder_x_x_finder_px(
    const struct quirc_capstone *prm_recovery_wrk_bor_recQuircCapstone_ptrC_in_finderPattern_x) {
    double loc_recovery_wrk_x_dbl_val_stat_perimeter_x=0;
    for (int loc_recovery_wrk_x_int_val_idx_position_elem = 0; loc_recovery_wrk_x_int_val_idx_position_elem < 4;
        loc_recovery_wrk_x_int_val_idx_position_elem++) {
        struct quirc_point loc_recovery_wrk_x_recQuircPoint_val_stat_firstCorner_x =
                               prm_recovery_wrk_bor_recQuircCapstone_ptrC_in_finderPattern_x
                                   ->corners[loc_recovery_wrk_x_int_val_idx_position_elem],
                           loc_recovery_wrk_x_recQuircPoint_val_stat_secondCorner_x =
                               prm_recovery_wrk_bor_recQuircCapstone_ptrC_in_finderPattern_x
                                   ->corners[(loc_recovery_wrk_x_int_val_idx_position_elem + 1) % 4];
        loc_recovery_wrk_x_dbl_val_stat_perimeter_x += hypot(
            loc_recovery_wrk_x_recQuircPoint_val_stat_secondCorner_x.x - loc_recovery_wrk_x_recQuircPoint_val_stat_firstCorner_x.x,
            loc_recovery_wrk_x_recQuircPoint_val_stat_secondCorner_x.y - loc_recovery_wrk_x_recQuircPoint_val_stat_firstCorner_x.y);
    }
    return (file_recovery_any_x_recFinder_val_als_finder_x){
        int_recovery_wrk_get_finderCenter_x_x_point_px(prm_recovery_wrk_bor_recQuircCapstone_ptrC_in_finderPattern_x),
        loc_recovery_wrk_x_dbl_val_stat_perimeter_x * .25 + 1};
}
/* A threshold changes finder proposals, but grayscale recovery depends
   only on the ordered BL/TL/TR centres, module count and unchanged work
   image. A new crop, scale or polarity gets a fresh list. */
typedef struct {
    unsigned fld_recovery_wrk_x_uint_val_cnt_rejectedGrid_elem;
    int fld_recovery_wrk_own_int_arr96_dim_gridWidthList_module[QUIRC_MAX_CAPSTONES];
    file_vision_any_x_recPoint_val_als_point_x fld_recovery_wrk_own_point_arr96Arr3_stat_centerList_px[QUIRC_MAX_CAPSTONES][3];
} file_recovery_any_x_recRejectedGridList_val_als_rejectedGridList_x;

static int int_recovery_wrk_match_finderPattern_x_x_int_x(
    const file_recovery_any_x_recFinder_val_als_finder_x *prm_recovery_wrk_bor_finder_ptrC_in_finderList_x,
    uint8_t *prm_recovery_wrk_bor_u8_ptr_io_usedFinderList_x,
    file_recovery_any_x_recRejectedGridList_val_als_rejectedGridList_x *prm_recovery_wrk_bor_rejectedGridList_ptr_io_failureList_x,
    int prm_recovery_wrk_x_int_val_idx_firstFinder_elem,
    int prm_recovery_wrk_x_int_val_idx_secondFinder_elem,
    struct quirc_code *prm_recovery_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x,
    struct quirc_data *prm_recovery_wrk_bor_recQuircData_ptr_out_decodedData_x,
    struct quirc_grid *prm_recovery_wrk_bor_recQuircGrid_ptr_out_matchedGrid_x) {
    if (fabs(prm_recovery_wrk_bor_finder_ptrC_in_finderList_x[prm_recovery_wrk_x_int_val_idx_firstFinder_elem]
                 .fld_recovery_wrk_x_dbl_val_dim_width_px -
             prm_recovery_wrk_bor_finder_ptrC_in_finderList_x[prm_recovery_wrk_x_int_val_idx_secondFinder_elem]
                 .fld_recovery_wrk_x_dbl_val_dim_width_px) >
        .2 * fmax(prm_recovery_wrk_bor_finder_ptrC_in_finderList_x[prm_recovery_wrk_x_int_val_idx_firstFinder_elem]
                      .fld_recovery_wrk_x_dbl_val_dim_width_px,
                 prm_recovery_wrk_bor_finder_ptrC_in_finderList_x[prm_recovery_wrk_x_int_val_idx_secondFinder_elem]
                     .fld_recovery_wrk_x_dbl_val_dim_width_px))
        return 0;
    file_vision_any_x_recPoint_val_als_point_x
        loc_recovery_wrk_x_point_val_stat_firstCenter_px =
            prm_recovery_wrk_bor_finder_ptrC_in_finderList_x[prm_recovery_wrk_x_int_val_idx_firstFinder_elem]
                .fld_recovery_wrk_x_point_val_stat_center_px,
        loc_recovery_wrk_x_point_val_stat_secondCenter_px =
            prm_recovery_wrk_bor_finder_ptrC_in_finderList_x[prm_recovery_wrk_x_int_val_idx_secondFinder_elem]
                .fld_recovery_wrk_x_point_val_stat_center_px;
    file_vision_any_x_recPoint_val_als_point_x
        loc_recovery_wrk_x_point_val_stat_segment_px =
            {loc_recovery_wrk_x_point_val_stat_secondCenter_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
                    loc_recovery_wrk_x_point_val_stat_firstCenter_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
                loc_recovery_wrk_x_point_val_stat_secondCenter_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x -
                    loc_recovery_wrk_x_point_val_stat_firstCenter_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x},
        loc_recovery_wrk_x_point_val_stat_normal_px = {
            -loc_recovery_wrk_x_point_val_stat_segment_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x,
            loc_recovery_wrk_x_point_val_stat_segment_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x};
    double loc_recovery_wrk_x_dbl_val_stat_span_px =
               hypot(loc_recovery_wrk_x_point_val_stat_segment_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
                   loc_recovery_wrk_x_point_val_stat_segment_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x),
           loc_recovery_wrk_x_dbl_val_stat_widthSum_px =
               prm_recovery_wrk_bor_finder_ptrC_in_finderList_x[prm_recovery_wrk_x_int_val_idx_firstFinder_elem]
                   .fld_recovery_wrk_x_dbl_val_dim_width_px +
               prm_recovery_wrk_bor_finder_ptrC_in_finderList_x[prm_recovery_wrk_x_int_val_idx_secondFinder_elem]
                   .fld_recovery_wrk_x_dbl_val_dim_width_px;
    /* The observed segment may be a diagonal or either leg. Each
       proposal must independently recover the third finder in gray. */
    file_vision_any_x_recPoint_val_als_point_x loc_recovery_wrk_own_point_arr3_stat_proposedCenterList_px[] = {
        {(loc_recovery_wrk_x_point_val_stat_firstCenter_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
             loc_recovery_wrk_x_point_val_stat_secondCenter_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
             loc_recovery_wrk_x_point_val_stat_normal_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x) *
                .5,
            (loc_recovery_wrk_x_point_val_stat_firstCenter_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x +
                loc_recovery_wrk_x_point_val_stat_secondCenter_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x -
                loc_recovery_wrk_x_point_val_stat_normal_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x) *
                .5},
        {loc_recovery_wrk_x_point_val_stat_firstCenter_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x +
                loc_recovery_wrk_x_point_val_stat_normal_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
            loc_recovery_wrk_x_point_val_stat_firstCenter_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x +
                loc_recovery_wrk_x_point_val_stat_normal_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x},
        {loc_recovery_wrk_x_point_val_stat_firstCenter_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
                loc_recovery_wrk_x_point_val_stat_normal_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
            loc_recovery_wrk_x_point_val_stat_firstCenter_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x -
                loc_recovery_wrk_x_point_val_stat_normal_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x}};
    for (int loc_recovery_wrk_x_int_val_idx_proposal_elem = 0; loc_recovery_wrk_x_int_val_idx_proposal_elem < 3;
        loc_recovery_wrk_x_int_val_idx_proposal_elem++) {
        file_vision_any_x_recPoint_val_als_point_x loc_recovery_wrk_x_point_val_stat_thirdCenter_px =
            loc_recovery_wrk_own_point_arr3_stat_proposedCenterList_px[loc_recovery_wrk_x_int_val_idx_proposal_elem];
        if (!(loc_recovery_wrk_x_point_val_stat_thirdCenter_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x >= 0 &&
                loc_recovery_wrk_x_point_val_stat_thirdCenter_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x >= 0 &&
                loc_recovery_wrk_x_point_val_stat_thirdCenter_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x <
                    int_vision_wrk_x_int_val_dim_decoderWidth_px &&
                loc_recovery_wrk_x_point_val_stat_thirdCenter_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x <
                    int_vision_wrk_x_int_val_dim_decoderHeight_px))
            continue;
        double loc_recovery_wrk_x_dbl_val_stat_armLength_px = loc_recovery_wrk_x_int_val_idx_proposal_elem
                                                           ? loc_recovery_wrk_x_dbl_val_stat_span_px
                                                           : loc_recovery_wrk_x_dbl_val_stat_span_px * sqrt(.5);
        double loc_recovery_wrk_x_dbl_val_stat_estimatedGridWidth_module =
            7 + 14 * loc_recovery_wrk_x_dbl_val_stat_armLength_px / loc_recovery_wrk_x_dbl_val_stat_widthSum_px;
        int loc_recovery_wrk_x_int_val_stat_gridWidth_module=17+4*(int)round((loc_recovery_wrk_x_dbl_val_stat_estimatedGridWidth_module-17)*.25);
        if (loc_recovery_wrk_x_int_val_stat_gridWidth_module < 21 ||
            loc_recovery_wrk_x_int_val_stat_gridWidth_module > QUIRC_MAX_GRID_SIZE)
            continue;
        double loc_recovery_wrk_x_dbl_val_stat_closestDistance_px=.2*loc_recovery_wrk_x_dbl_val_stat_armLength_px;
        int loc_recovery_wrk_x_int_val_idx_thirdFinder_elem=-1;
        for (int loc_recovery_wrk_x_int_val_idx_candidateFinder_elem = 0;
            loc_recovery_wrk_x_int_val_idx_candidateFinder_elem < int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->num_capstones;
            loc_recovery_wrk_x_int_val_idx_candidateFinder_elem++) {
            if (loc_recovery_wrk_x_int_val_idx_candidateFinder_elem == prm_recovery_wrk_x_int_val_idx_firstFinder_elem ||
                loc_recovery_wrk_x_int_val_idx_candidateFinder_elem == prm_recovery_wrk_x_int_val_idx_secondFinder_elem ||
                prm_recovery_wrk_bor_u8_ptr_io_usedFinderList_x[loc_recovery_wrk_x_int_val_idx_candidateFinder_elem])
                continue;
            double loc_recovery_wrk_x_dbl_val_stat_distance_px =
                hypot(loc_recovery_wrk_x_point_val_stat_thirdCenter_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
                          prm_recovery_wrk_bor_finder_ptrC_in_finderList_x[loc_recovery_wrk_x_int_val_idx_candidateFinder_elem]
                              .fld_recovery_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
                    loc_recovery_wrk_x_point_val_stat_thirdCenter_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x -
                        prm_recovery_wrk_bor_finder_ptrC_in_finderList_x[loc_recovery_wrk_x_int_val_idx_candidateFinder_elem]
                            .fld_recovery_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
            if (loc_recovery_wrk_x_dbl_val_stat_distance_px < loc_recovery_wrk_x_dbl_val_stat_closestDistance_px) {
                loc_recovery_wrk_x_dbl_val_stat_closestDistance_px = loc_recovery_wrk_x_dbl_val_stat_distance_px;
                loc_recovery_wrk_x_int_val_idx_thirdFinder_elem = loc_recovery_wrk_x_int_val_idx_candidateFinder_elem;
            }
        }
        if (prm_recovery_wrk_bor_recQuircGrid_ptr_out_matchedGrid_x && loc_recovery_wrk_x_int_val_idx_thirdFinder_elem<0) continue;
        if (loc_recovery_wrk_x_int_val_idx_thirdFinder_elem >= 0)
            loc_recovery_wrk_x_point_val_stat_thirdCenter_px =
                prm_recovery_wrk_bor_finder_ptrC_in_finderList_x[loc_recovery_wrk_x_int_val_idx_thirdFinder_elem]
                    .fld_recovery_wrk_x_point_val_stat_center_px;
        /* Use the same BL, TL, TR order for fitting and reporting. The
           third centre may be estimated only when decoding a device. */
        const file_vision_any_x_recPoint_val_als_point_x loc_recovery_wrk_own_point_arr3C_point_centerList_px[3] = {
            loc_recovery_wrk_x_point_val_stat_firstCenter_px,
            loc_recovery_wrk_x_point_val_stat_secondCenter_px,
            loc_recovery_wrk_x_point_val_stat_thirdCenter_px};
        const int loc_recovery_wrk_own_int_arr3C_idx_finderIndex_elem[3] = {prm_recovery_wrk_x_int_val_idx_firstFinder_elem,
            prm_recovery_wrk_x_int_val_idx_secondFinder_elem,
            loc_recovery_wrk_x_int_val_idx_thirdFinder_elem};
        static const unsigned loc_recovery_wrk_own_uint_arr3Arr3C_order_roleList_x[3][3] = {{0, 2, 1}, {2, 0, 1}, {1, 0, 2}};
        const unsigned *loc_recovery_wrk_bor_uint_ptrC_map_order_x =
            loc_recovery_wrk_own_uint_arr3Arr3C_order_roleList_x[loc_recovery_wrk_x_int_val_idx_proposal_elem];
        file_vision_any_x_recPoint_val_als_point_x loc_recovery_wrk_own_point_arr3_stat_pointList_px[3];
        for (int loc_recovery_wrk_x_int_val_idx_pointOrder_elem = 0; loc_recovery_wrk_x_int_val_idx_pointOrder_elem < 3;
             loc_recovery_wrk_x_int_val_idx_pointOrder_elem++)
            loc_recovery_wrk_own_point_arr3_stat_pointList_px[loc_recovery_wrk_x_int_val_idx_pointOrder_elem] =
                loc_recovery_wrk_own_point_arr3C_point_centerList_px
                    [loc_recovery_wrk_bor_uint_ptrC_map_order_x[loc_recovery_wrk_x_int_val_idx_pointOrder_elem]];
        unsigned loc_recovery_wrk_x_uint_val_idx_failure_elem = 0;
        if (prm_recovery_wrk_bor_rejectedGridList_ptr_io_failureList_x) {
            for (; loc_recovery_wrk_x_uint_val_idx_failure_elem < prm_recovery_wrk_bor_rejectedGridList_ptr_io_failureList_x->fld_recovery_wrk_x_uint_val_cnt_rejectedGrid_elem;
                 loc_recovery_wrk_x_uint_val_idx_failure_elem++)
                if (prm_recovery_wrk_bor_rejectedGridList_ptr_io_failureList_x->fld_recovery_wrk_own_int_arr96_dim_gridWidthList_module[loc_recovery_wrk_x_uint_val_idx_failure_elem] == loc_recovery_wrk_x_int_val_stat_gridWidth_module &&
                    !memcmp(prm_recovery_wrk_bor_rejectedGridList_ptr_io_failureList_x->fld_recovery_wrk_own_point_arr96Arr3_stat_centerList_px[loc_recovery_wrk_x_uint_val_idx_failure_elem],
                            loc_recovery_wrk_own_point_arr3_stat_pointList_px, sizeof loc_recovery_wrk_own_point_arr3_stat_pointList_px))
                    break;
            if (loc_recovery_wrk_x_uint_val_idx_failure_elem < prm_recovery_wrk_bor_rejectedGridList_ptr_io_failureList_x->fld_recovery_wrk_x_uint_val_cnt_rejectedGrid_elem)
                continue;
            /* Refinement moves the centres. Save the originals, but
               commit them only on failure. Overflow just disables writes. */
            if (loc_recovery_wrk_x_uint_val_idx_failure_elem < QUIRC_MAX_CAPSTONES) {
                prm_recovery_wrk_bor_rejectedGridList_ptr_io_failureList_x->fld_recovery_wrk_own_int_arr96_dim_gridWidthList_module[loc_recovery_wrk_x_uint_val_idx_failure_elem] = loc_recovery_wrk_x_int_val_stat_gridWidth_module;
                memcpy(prm_recovery_wrk_bor_rejectedGridList_ptr_io_failureList_x->fld_recovery_wrk_own_point_arr96Arr3_stat_centerList_px[loc_recovery_wrk_x_uint_val_idx_failure_elem],
                       loc_recovery_wrk_own_point_arr3_stat_pointList_px, sizeof loc_recovery_wrk_own_point_arr3_stat_pointList_px);
            }
        }
        file_recovery_any_x_recModuleGrid_val_als_moduleGrid_x loc_recovery_wrk_x_moduleGrid_val_stat_initial_x =
            int_recovery_wrk_create_moduleGrid_x_x_moduleGrid_x(
                loc_recovery_wrk_own_point_arr3_stat_pointList_px, loc_recovery_wrk_x_int_val_stat_gridWidth_module);
        if (int_recovery_wrk_calculate_fitScore_x_x_int_x(&loc_recovery_wrk_x_moduleGrid_val_stat_initial_x,
                int_vision_wrk_own_u8_ptr_stat_work_px,
                loc_recovery_wrk_x_int_val_stat_gridWidth_module) <= 0 ||
            !int_recovery_wrk_recover_code_x_x_int_x(loc_recovery_wrk_own_point_arr3_stat_pointList_px,
                loc_recovery_wrk_x_int_val_stat_gridWidth_module,
                int_vision_wrk_own_u8_ptr_stat_work_px,
                prm_recovery_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x,
                prm_recovery_wrk_bor_recQuircData_ptr_out_decodedData_x)) {
            if (prm_recovery_wrk_bor_rejectedGridList_ptr_io_failureList_x && loc_recovery_wrk_x_uint_val_idx_failure_elem < QUIRC_MAX_CAPSTONES)
                prm_recovery_wrk_bor_rejectedGridList_ptr_io_failureList_x->fld_recovery_wrk_x_uint_val_cnt_rejectedGrid_elem++;
            continue;
        }
        if (prm_recovery_wrk_bor_recQuircGrid_ptr_out_matchedGrid_x) {
            for (int loc_recovery_wrk_x_int_val_idx_finderOrder_elem = 0; loc_recovery_wrk_x_int_val_idx_finderOrder_elem < 3;
                 loc_recovery_wrk_x_int_val_idx_finderOrder_elem++)
                prm_recovery_wrk_bor_recQuircGrid_ptr_out_matchedGrid_x->caps[loc_recovery_wrk_x_int_val_idx_finderOrder_elem] =
                    loc_recovery_wrk_own_int_arr3C_idx_finderIndex_elem
                        [loc_recovery_wrk_bor_uint_ptrC_map_order_x[loc_recovery_wrk_x_int_val_idx_finderOrder_elem]];
            prm_recovery_wrk_bor_recQuircGrid_ptr_out_matchedGrid_x->grid_size = loc_recovery_wrk_x_int_val_stat_gridWidth_module;
        }
        prm_recovery_wrk_bor_u8_ptr_io_usedFinderList_x[prm_recovery_wrk_x_int_val_idx_firstFinder_elem] =
            prm_recovery_wrk_bor_u8_ptr_io_usedFinderList_x[prm_recovery_wrk_x_int_val_idx_secondFinder_elem] = 1;
        if (loc_recovery_wrk_x_int_val_idx_thirdFinder_elem >= 0)
            prm_recovery_wrk_bor_u8_ptr_io_usedFinderList_x[loc_recovery_wrk_x_int_val_idx_thirdFinder_elem] = 1;
        return 1;
    }
    return 0;
}

#endif
