#ifndef mac_slot_any_x_x_x_flag_isHeaderIncluded_x
#define mac_slot_any_x_x_x_flag_isHeaderIncluded_x

uint8_t *slot_source(void) { return int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px; }
double *slot_matrix(void) { return int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[0]; }
unsigned slot_width(void) { return int_vision_wrk_x_uint_val_dim_width_px; }

/* Enclose every scale using the exact raster radii from read_slot.
   Bound each numerator and the denominator separately using the same
   binary64 operations as rectify(). Keep singular projections local. */
const unsigned *slot_band(double prm_slot_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm,
    double prm_slot_wrk_x_dbl_val_in_centerVerticalCoordinate_mm,
    double prm_slot_wrk_x_dbl_val_in_regionWidth_mm,
    double prm_slot_wrk_x_dbl_val_in_regionHeight_mm) {
    static unsigned loc_slot_wrk_own_uint_arr4_stat_band_px[4];
    double loc_slot_wrk_x_dbl_val_stat_horizontalDifference_mm=0,loc_slot_wrk_x_dbl_val_stat_verticalDifference_mm=0;
    int_volume_wrk_get_extent_x_x_void_x(prm_slot_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm,
        prm_slot_wrk_x_dbl_val_in_centerVerticalCoordinate_mm,
        &prm_slot_wrk_x_dbl_val_in_regionWidth_mm,
        &prm_slot_wrk_x_dbl_val_in_regionHeight_mm);
    for (size_t loc_slot_wrk_x_size_val_idx_pitchIndex_elem = 0;
        loc_slot_wrk_x_size_val_idx_pitchIndex_elem < sizeof int_vision_wrk_own_dbl_arr3C_rate_samplingPitch_pxPerMm /
                                                          sizeof *int_vision_wrk_own_dbl_arr3C_rate_samplingPitch_pxPerMm;
        loc_slot_wrk_x_size_val_idx_pitchIndex_elem++) {
        double loc_slot_wrk_x_dbl_val_rate_samplingDensity_pxPerMm =
            fmin(int_vision_wrk_own_dbl_arr3C_rate_samplingPitch_pxPerMm[loc_slot_wrk_x_size_val_idx_pitchIndex_elem],
                file_binding_any_x_int_val_cnst_maximumSamplingSide_px /
                    fmax(prm_slot_wrk_x_dbl_val_in_regionWidth_mm, prm_slot_wrk_x_dbl_val_in_regionHeight_mm));
        if (!(loc_slot_wrk_x_dbl_val_rate_samplingDensity_pxPerMm>0)) return NULL;
        loc_slot_wrk_x_dbl_val_stat_horizontalDifference_mm = fmax(loc_slot_wrk_x_dbl_val_stat_horizontalDifference_mm,
            lround(prm_slot_wrk_x_dbl_val_in_regionWidth_mm * loc_slot_wrk_x_dbl_val_rate_samplingDensity_pxPerMm) * 0.5 /
                loc_slot_wrk_x_dbl_val_rate_samplingDensity_pxPerMm);
        loc_slot_wrk_x_dbl_val_stat_verticalDifference_mm = fmax(loc_slot_wrk_x_dbl_val_stat_verticalDifference_mm,
            lround(prm_slot_wrk_x_dbl_val_in_regionHeight_mm * loc_slot_wrk_x_dbl_val_rate_samplingDensity_pxPerMm) * 0.5 /
                loc_slot_wrk_x_dbl_val_rate_samplingDensity_pxPerMm);
    }
    double loc_slot_wrk_own_dbl_arr3_stat_low_x[3]={INFINITY,INFINITY,INFINITY};
    double loc_slot_wrk_own_dbl_arr3_stat_high_x[3]={-INFINITY,-INFINITY,-INFINITY};
    for (int loc_slot_wrk_x_int_val_idx_cornerIndex_elem = 0; loc_slot_wrk_x_int_val_idx_cornerIndex_elem < 4;
        loc_slot_wrk_x_int_val_idx_cornerIndex_elem++) {
        double loc_slot_wrk_x_dbl_val_stat_horizontalCoordinate_mm =
                   (loc_slot_wrk_x_int_val_idx_cornerIndex_elem & 1)
                       ? prm_slot_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm + loc_slot_wrk_x_dbl_val_stat_horizontalDifference_mm
                       : prm_slot_wrk_x_dbl_val_in_centerHorizontalCoordinate_mm - loc_slot_wrk_x_dbl_val_stat_horizontalDifference_mm,
               loc_slot_wrk_x_dbl_val_stat_verticalCoordinate_mm =
                   (loc_slot_wrk_x_int_val_idx_cornerIndex_elem & 2)
                       ? prm_slot_wrk_x_dbl_val_in_centerVerticalCoordinate_mm + loc_slot_wrk_x_dbl_val_stat_verticalDifference_mm
                       : prm_slot_wrk_x_dbl_val_in_centerVerticalCoordinate_mm - loc_slot_wrk_x_dbl_val_stat_verticalDifference_mm;
        for (int loc_slot_wrk_x_int_val_idx_axisIndex_elem = 0; loc_slot_wrk_x_int_val_idx_axisIndex_elem < 3;
            loc_slot_wrk_x_int_val_idx_axisIndex_elem++) {
            double loc_slot_wrk_x_dbl_val_stat_value_x = int_vision_wrk_apply_affineTransform_x_x_dbl_x(
                int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[loc_slot_wrk_x_int_val_idx_axisIndex_elem],
                loc_slot_wrk_x_dbl_val_stat_horizontalCoordinate_mm,
                loc_slot_wrk_x_dbl_val_stat_verticalCoordinate_mm);
            if (!isfinite(loc_slot_wrk_x_dbl_val_stat_value_x)) return NULL;
            loc_slot_wrk_own_dbl_arr3_stat_low_x[loc_slot_wrk_x_int_val_idx_axisIndex_elem] = fmin(
                loc_slot_wrk_own_dbl_arr3_stat_low_x[loc_slot_wrk_x_int_val_idx_axisIndex_elem], loc_slot_wrk_x_dbl_val_stat_value_x);
            loc_slot_wrk_own_dbl_arr3_stat_high_x[loc_slot_wrk_x_int_val_idx_axisIndex_elem] = fmax(
                loc_slot_wrk_own_dbl_arr3_stat_high_x[loc_slot_wrk_x_int_val_idx_axisIndex_elem], loc_slot_wrk_x_dbl_val_stat_value_x);
        }
    }
    double loc_slot_wrk_x_dbl_val_stat_minimumDepth_x = loc_slot_wrk_own_dbl_arr3_stat_low_x[2],
           loc_slot_wrk_x_dbl_val_stat_maximumDepth_x = loc_slot_wrk_own_dbl_arr3_stat_high_x[2];
    if (loc_slot_wrk_x_dbl_val_stat_minimumDepth_x<=0 && loc_slot_wrk_x_dbl_val_stat_maximumDepth_x>=0) return NULL;
    unsigned loc_slot_wrk_own_uint_arr2_stat_size_px[2]={int_vision_wrk_x_uint_val_dim_width_px,int_vision_wrk_x_uint_val_dim_height_px};
    for (int loc_slot_wrk_x_int_val_idx_axisIndex_elem = 0; loc_slot_wrk_x_int_val_idx_axisIndex_elem < 2;
        loc_slot_wrk_x_int_val_idx_axisIndex_elem++) {
        double loc_slot_wrk_x_dbl_val_stat_minimum_px =
            fmin(fmin(loc_slot_wrk_own_dbl_arr3_stat_low_x[loc_slot_wrk_x_int_val_idx_axisIndex_elem] /
                          loc_slot_wrk_x_dbl_val_stat_minimumDepth_x,
                     loc_slot_wrk_own_dbl_arr3_stat_low_x[loc_slot_wrk_x_int_val_idx_axisIndex_elem] /
                         loc_slot_wrk_x_dbl_val_stat_maximumDepth_x),
                fmin(loc_slot_wrk_own_dbl_arr3_stat_high_x[loc_slot_wrk_x_int_val_idx_axisIndex_elem] /
                         loc_slot_wrk_x_dbl_val_stat_minimumDepth_x,
                    loc_slot_wrk_own_dbl_arr3_stat_high_x[loc_slot_wrk_x_int_val_idx_axisIndex_elem] /
                        loc_slot_wrk_x_dbl_val_stat_maximumDepth_x));
        double loc_slot_wrk_x_dbl_val_stat_maximum_px =
            fmax(fmax(loc_slot_wrk_own_dbl_arr3_stat_low_x[loc_slot_wrk_x_int_val_idx_axisIndex_elem] /
                          loc_slot_wrk_x_dbl_val_stat_minimumDepth_x,
                     loc_slot_wrk_own_dbl_arr3_stat_low_x[loc_slot_wrk_x_int_val_idx_axisIndex_elem] /
                         loc_slot_wrk_x_dbl_val_stat_maximumDepth_x),
                fmax(loc_slot_wrk_own_dbl_arr3_stat_high_x[loc_slot_wrk_x_int_val_idx_axisIndex_elem] /
                         loc_slot_wrk_x_dbl_val_stat_minimumDepth_x,
                    loc_slot_wrk_own_dbl_arr3_stat_high_x[loc_slot_wrk_x_int_val_idx_axisIndex_elem] /
                        loc_slot_wrk_x_dbl_val_stat_maximumDepth_x));
        /* One extra sensor pixel on each side for the Laplacian. */
        loc_slot_wrk_own_uint_arr4_stat_band_px[loc_slot_wrk_x_int_val_idx_axisIndex_elem] = (unsigned)fmax(0,
            fmin(loc_slot_wrk_own_uint_arr2_stat_size_px[loc_slot_wrk_x_int_val_idx_axisIndex_elem] - 1,
                loc_slot_wrk_x_dbl_val_stat_minimum_px - 1));
        loc_slot_wrk_own_uint_arr4_stat_band_px[loc_slot_wrk_x_int_val_idx_axisIndex_elem + 2] = (unsigned)fmax(1,
            fmin(loc_slot_wrk_own_uint_arr2_stat_size_px[loc_slot_wrk_x_int_val_idx_axisIndex_elem],
                loc_slot_wrk_x_dbl_val_stat_maximum_px + 3));
    }
    if ((loc_slot_wrk_own_uint_arr4_stat_band_px[2] - loc_slot_wrk_own_uint_arr4_stat_band_px[0]) *
            (loc_slot_wrk_own_uint_arr4_stat_band_px[3] - loc_slot_wrk_own_uint_arr4_stat_band_px[1]) ==
        int_vision_wrk_x_uint_val_dim_width_px * int_vision_wrk_x_uint_val_dim_height_px)
        return NULL;
    return loc_slot_wrk_own_uint_arr4_stat_band_px;
}

uint8_t *slot_begin(unsigned prm_slot_wrk_x_uint_val_dim_width_px,
    unsigned prm_slot_wrk_x_uint_val_dim_height_px,
    unsigned prm_slot_wrk_x_uint_val_off_horizontalOrigin_px,
    unsigned prm_slot_wrk_x_uint_val_off_verticalOrigin_px) {
    if (!frame(prm_slot_wrk_x_uint_val_dim_width_px,prm_slot_wrk_x_uint_val_dim_height_px)) return NULL;
    int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px=prm_slot_wrk_x_uint_val_off_horizontalOrigin_px;
    int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px=prm_slot_wrk_x_uint_val_off_verticalOrigin_px;
    int_vision_wrk_x_int_val_flag_isCalibrated_x=1;
    return int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px;
}

/* On an independent frame, slot_volume holds the four measured x,y
   pairs and input holds the cabinet identity. With every corner already
   observed, these passes can only reject a conflicting observation.
   Passes 8..11 include each filter's source, also on the short schedule. */
int external_tray_workerThread_x_int_function_result_verifyProjection_x(int prm_tray_wrk_x_int_val_in_version_x) {
    memset(int_tray_wrk_own_dbl_arr4_len_displacement_px,0,sizeof int_tray_wrk_own_dbl_arr4_len_displacement_px);
    int_vision_wrk_x_uint_val_mask_cornerPresence_bit=15;
    int_vision_wrk_x_int_val_err_fatalError_x=0;
    int_vision_wrk_x_int_val_stat_issue_x=-1;
    int_tray_wrk_x_int_val_version_protocol_x=prm_tray_wrk_x_int_val_in_version_x;
    memcpy(int_tray_wrk_own_char_arr8897_identity_door_byte,input(),sizeof int_tray_wrk_own_char_arr8897_identity_door_byte);
    for (unsigned loc_tray_wrk_x_uint_val_idx_marker_elem=0;
         loc_tray_wrk_x_uint_val_idx_marker_elem<4;
         ++loc_tray_wrk_x_uint_val_idx_marker_elem) {
        int_vision_wrk_own_point_arr4_stat_corner_px[loc_tray_wrk_x_uint_val_idx_marker_elem] =
            (file_vision_any_x_recPoint_val_als_point_x){slot_volume()[2 * loc_tray_wrk_x_uint_val_idx_marker_elem],
                slot_volume()[2 * loc_tray_wrk_x_uint_val_idx_marker_elem + 1]};
    }
    for (unsigned loc_tray_wrk_x_uint_val_idx_pass_elem=8;
         loc_tray_wrk_x_uint_val_idx_pass_elem<12;
         ++loc_tray_wrk_x_uint_val_idx_pass_elem)
        if (locate_step(loc_tray_wrk_x_uint_val_idx_pass_elem)) return 0;
    memcpy(slot_volume()+8,int_tray_wrk_own_dbl_arr4_len_displacement_px,sizeof int_tray_wrk_own_dbl_arr4_len_displacement_px);
    return 1;
}

/* Every measured center is in the disk returned by the independent
   worker. Accept only when that entire disk lies inside the original
   conflict threshold. Leave a margin for rounded distances and sums.
   The caller separately verifies identity and protocol. */
int external_tray_workerThread_x_int_function_result_acceptObservation_x(int prm_tray_wrk_x_int_val_idx_marker_elem,double prm_tray_wrk_x_dbl_val_in_horizontal_px,double prm_tray_wrk_x_dbl_val_in_vertical_px,double prm_tray_wrk_x_dbl_val_len_displacement_px) {
    if (int_vision_wrk_x_uint_val_mask_cornerPresence_bit!=15 || (unsigned)prm_tray_wrk_x_int_val_idx_marker_elem>=4 || !(prm_tray_wrk_x_dbl_val_len_displacement_px>=0)) return 0;
    double loc_tray_wrk_x_dbl_val_len_tolerance_px =
        fmax(int_vision_wrk_x_uint_val_dim_width_px, int_vision_wrk_x_uint_val_dim_height_px) * .01;
    return hypot(int_vision_wrk_own_point_arr4_stat_corner_px[prm_tray_wrk_x_int_val_idx_marker_elem]
                         .fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
                     prm_tray_wrk_x_dbl_val_in_horizontal_px,
               int_vision_wrk_own_point_arr4_stat_corner_px[prm_tray_wrk_x_int_val_idx_marker_elem]
                       .fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x -
                   prm_tray_wrk_x_dbl_val_in_vertical_px) +
               prm_tray_wrk_x_dbl_val_len_displacement_px <
           loc_tray_wrk_x_dbl_val_len_tolerance_px * (1. - 16. * 0x1p-52);
}

#endif
