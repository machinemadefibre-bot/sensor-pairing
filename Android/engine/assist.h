/* A completed empty read grants one retry on the same frame and slot.
   Neither the proposal nor an old payload is an observation. */
static int int_assist_wrk_x_int_val_idx_slot_elem=-2;
static file_vision_any_x_recPoint_val_als_point_x int_assist_wrk_x_point_val_stat_center_mm;
static file_vision_any_x_recPoint_val_als_point_x int_assist_wrk_x_point_val_stat_halfExtent_x;

static void int_assist_wrk_clear_state_x_x_void_x(void) {
    int_assist_wrk_x_int_val_idx_slot_elem=-2;
}

static void int_assist_wrk_begin_pass_x_x_void_x(
    int prm_assist_wrk_x_int_val_idx_slot_elem,
    double prm_assist_wrk_x_dbl_val_in_horizontal_mm,
    double prm_assist_wrk_x_dbl_val_in_vertical_mm,
    double prm_assist_wrk_x_dbl_val_in_halfWidth_x,
    double prm_assist_wrk_x_dbl_val_in_halfHeight_x) {
    int_assist_wrk_x_int_val_idx_slot_elem=prm_assist_wrk_x_int_val_idx_slot_elem;
    int_assist_wrk_x_point_val_stat_center_mm=(file_vision_any_x_recPoint_val_als_point_x){
        prm_assist_wrk_x_dbl_val_in_horizontal_mm,
        prm_assist_wrk_x_dbl_val_in_vertical_mm};
    int_assist_wrk_x_point_val_stat_halfExtent_x=(file_vision_any_x_recPoint_val_als_point_x){
        prm_assist_wrk_x_dbl_val_in_halfWidth_x,
        prm_assist_wrk_x_dbl_val_in_halfHeight_x};
}

/* The previous centre and the end of its radius are in tray mm or,
   for a close-up (-1), in sensor pixels. Project both so rotation and
   perspective do not distort the zoom estimate. A null return keeps
   the full read unchanged. The payload is borrowed until the next read. */
static const char *int_assist_wrk_read_region_x_bor_charPtrC_byte(
                         int prm_assist_wrk_x_int_val_idx_slot_elem,
                         double prm_assist_wrk_x_dbl_val_in_horizontal_x,
                         double prm_assist_wrk_x_dbl_val_in_vertical_x,
                         double prm_assist_wrk_x_dbl_val_in_edgeHorizontal_x,
                         double prm_assist_wrk_x_dbl_val_in_edgeVertical_x) {
    double loc_assist_wrk_x_dbl_val_in_halfWidth_x=int_assist_wrk_x_point_val_stat_halfExtent_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x;
    double loc_assist_wrk_x_dbl_val_in_halfHeight_x=int_assist_wrk_x_point_val_stat_halfExtent_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x;
    file_vision_any_x_recPoint_val_als_point_x loc_assist_wrk_x_point_val_stat_center_px={prm_assist_wrk_x_dbl_val_in_horizontal_x,prm_assist_wrk_x_dbl_val_in_vertical_x};
    file_vision_any_x_recPoint_val_als_point_x loc_assist_wrk_x_point_val_stat_edge_px={prm_assist_wrk_x_dbl_val_in_edgeHorizontal_x,prm_assist_wrk_x_dbl_val_in_edgeVertical_x};
    const unsigned *loc_assist_wrk_bor_uint_ptrC_in_band_px=NULL;
    if (prm_assist_wrk_x_int_val_idx_slot_elem>=0) {
        if (!int_vision_wrk_x_int_val_flag_isCalibrated_x || !int_volume_wrk_is_uniquePoint_x_x_int_x(
                int_vision_wrk_subtract_point_x_x_point_x((file_vision_any_x_recPoint_val_als_point_x){prm_assist_wrk_x_dbl_val_in_horizontal_x,prm_assist_wrk_x_dbl_val_in_vertical_x},int_assist_wrk_x_point_val_stat_center_mm),
                loc_assist_wrk_x_dbl_val_in_halfWidth_x,loc_assist_wrk_x_dbl_val_in_halfHeight_x)) return NULL;
        loc_assist_wrk_x_point_val_stat_center_px=int_vision_wrk_map_point_x_x_point_px(prm_assist_wrk_x_dbl_val_in_horizontal_x,prm_assist_wrk_x_dbl_val_in_vertical_x);
        loc_assist_wrk_x_point_val_stat_edge_px=int_vision_wrk_map_point_x_x_point_px(prm_assist_wrk_x_dbl_val_in_edgeHorizontal_x,prm_assist_wrk_x_dbl_val_in_edgeVertical_x);
        if (!int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px && !int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px)
            loc_assist_wrk_bor_uint_ptrC_in_band_px=slot_band(int_assist_wrk_x_point_val_stat_center_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
                int_assist_wrk_x_point_val_stat_center_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x,2*loc_assist_wrk_x_dbl_val_in_halfWidth_x,2*loc_assist_wrk_x_dbl_val_in_halfHeight_x);
    }
    double loc_assist_wrk_x_dbl_val_len_radius_px=hypot(
        loc_assist_wrk_x_point_val_stat_edge_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x-loc_assist_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,loc_assist_wrk_x_point_val_stat_edge_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-loc_assist_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
    if (!(loc_assist_wrk_x_dbl_val_len_radius_px>0 && isfinite(loc_assist_wrk_x_dbl_val_len_radius_px) &&
          loc_assist_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x>=int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px && loc_assist_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x-int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px<int_vision_wrk_x_uint_val_dim_width_px &&
          loc_assist_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x>=int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px && loc_assist_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px<int_vision_wrk_x_uint_val_dim_height_px)) return NULL;
    /* Keep the whole diagonal and its quiet zone. Both the full frame
       and a remote slot use the same sensor band for interpolation. */
    double loc_assist_wrk_x_dbl_val_len_reach_px=2.5*loc_assist_wrk_x_dbl_val_len_radius_px;
    file_vision_any_x_recPoint_val_als_point_x loc_assist_wrk_x_point_val_stat_origin_px={
        fmax(loc_assist_wrk_bor_uint_ptrC_in_band_px?loc_assist_wrk_bor_uint_ptrC_in_band_px[0]:int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px,floor(loc_assist_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x-loc_assist_wrk_x_dbl_val_len_reach_px)),
        fmax(loc_assist_wrk_bor_uint_ptrC_in_band_px?loc_assist_wrk_bor_uint_ptrC_in_band_px[1]:int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px,floor(loc_assist_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-loc_assist_wrk_x_dbl_val_len_reach_px))};
    file_vision_any_x_recPoint_val_als_point_x loc_assist_wrk_x_point_val_stat_end_px={
        fmin(loc_assist_wrk_bor_uint_ptrC_in_band_px?loc_assist_wrk_bor_uint_ptrC_in_band_px[2]:int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px+(double)int_vision_wrk_x_uint_val_dim_width_px,ceil(loc_assist_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x+loc_assist_wrk_x_dbl_val_len_reach_px)),
        fmin(loc_assist_wrk_bor_uint_ptrC_in_band_px?loc_assist_wrk_bor_uint_ptrC_in_band_px[3]:int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px+(double)int_vision_wrk_x_uint_val_dim_height_px,ceil(loc_assist_wrk_x_point_val_stat_center_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x+loc_assist_wrk_x_dbl_val_len_reach_px))};
    /* Aim for eight samples per module on a minimum-size QR. Never
       magnify a single sensor pixel beyond that sampling pitch. */
    double loc_assist_wrk_x_dbl_val_stat_magnification_x=fmin(8.,ceil((8.*21/sqrt(8.))/loc_assist_wrk_x_dbl_val_len_radius_px));
    double loc_assist_wrk_x_dbl_val_len_width_px=(loc_assist_wrk_x_point_val_stat_end_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x-loc_assist_wrk_x_point_val_stat_origin_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x-1)*loc_assist_wrk_x_dbl_val_stat_magnification_x;
    double loc_assist_wrk_x_dbl_val_len_height_px=(loc_assist_wrk_x_point_val_stat_end_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-loc_assist_wrk_x_point_val_stat_origin_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-1)*loc_assist_wrk_x_dbl_val_stat_magnification_x;
    if (!(loc_assist_wrk_x_dbl_val_len_width_px>=2 && loc_assist_wrk_x_dbl_val_len_width_px<=file_binding_any_x_int_val_cnst_maximumSamplingSide_px &&
          loc_assist_wrk_x_dbl_val_len_height_px>=2 && loc_assist_wrk_x_dbl_val_len_height_px<=file_binding_any_x_int_val_cnst_maximumSamplingSide_px)) return NULL;
    if (!int_vision_wrk_prepare_imageBuffer_x_bor_u8Ptr_px((int)loc_assist_wrk_x_dbl_val_len_width_px,(int)loc_assist_wrk_x_dbl_val_len_height_px,1)) return NULL;
    double loc_assist_wrk_x_dbl_val_stat_step_px=1./loc_assist_wrk_x_dbl_val_stat_magnification_x;
    int_vision_wrk_extract_region_x_x_void_x(int_vision_wrk_own_u8_ptr_stat_work_px,(unsigned)(loc_assist_wrk_x_point_val_stat_origin_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x-int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px),
                 (unsigned)(loc_assist_wrk_x_point_val_stat_origin_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px),loc_assist_wrk_x_dbl_val_stat_step_px);
    for (int loc_assist_wrk_x_int_val_idx_pass_elem=0;loc_assist_wrk_x_int_val_idx_pass_elem<2 && !int_vision_wrk_x_int_val_flag_isAmbiguous_x;loc_assist_wrk_x_int_val_idx_pass_elem++) {
        if (loc_assist_wrk_x_int_val_idx_pass_elem) {
            int_vision_wrk_filter_localNeighborhood_x_x_void_x(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->image,(int)loc_assist_wrk_x_dbl_val_stat_magnification_x,file_pixel_any_x_int_val_cnst_sharpen_x);
            memcpy(int_vision_wrk_own_u8_ptr_stat_work_px,int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->image,int_vision_wrk_x_int_val_dim_decoderWidth_px*int_vision_wrk_x_int_val_dim_decoderHeight_px);
        }
        quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL);
        int_vision_wrk_read_area_x_x_void_x(NULL, int_vision_wrk_own_u8_ptr_stat_work_px,file_pixel_any_x_int_val_cnst_original_x,loc_assist_wrk_x_dbl_val_stat_step_px,loc_assist_wrk_x_dbl_val_in_halfWidth_x,loc_assist_wrk_x_dbl_val_in_halfHeight_x,0,&loc_assist_wrk_x_point_val_stat_origin_px);
        if (!int_vision_wrk_x_int_val_flag_isAmbiguous_x) int_vision_wrk_read_area_x_x_void_x(NULL, quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL),file_hybrid_any_x_int_val_cnst_hybrid_x,
            loc_assist_wrk_x_dbl_val_stat_step_px,loc_assist_wrk_x_dbl_val_in_halfWidth_x,loc_assist_wrk_x_dbl_val_in_halfHeight_x,0,&loc_assist_wrk_x_point_val_stat_origin_px);
        if (!int_vision_wrk_x_int_val_flag_isAmbiguous_x) int_vision_wrk_read_area_x_x_void_x(NULL, quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL),file_pixel_any_x_int_val_cnst_local_x,
            loc_assist_wrk_x_dbl_val_stat_step_px,loc_assist_wrk_x_dbl_val_in_halfWidth_x,loc_assist_wrk_x_dbl_val_in_halfHeight_x,0,&loc_assist_wrk_x_point_val_stat_origin_px);
    }
    if (*int_vision_wrk_own_char_arr8897_stat_payload_byte && prm_assist_wrk_x_int_val_idx_slot_elem>=0)
        int_candidate_wrk_store_code_x_x_void_x(int_assist_wrk_x_point_val_stat_center_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,int_assist_wrk_x_point_val_stat_center_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
    return int_vision_wrk_own_char_arr8897_stat_payload_byte;
}

const char *retry_region(int prm_assist_wrk_x_int_val_idx_slot_elem,
                         double prm_assist_wrk_x_dbl_val_in_horizontal_x,
                         double prm_assist_wrk_x_dbl_val_in_vertical_x,
                         double prm_assist_wrk_x_dbl_val_in_edgeHorizontal_x,
                         double prm_assist_wrk_x_dbl_val_in_edgeVertical_x) {
    if (int_assist_wrk_x_int_val_idx_slot_elem==-2 || prm_assist_wrk_x_int_val_idx_slot_elem!=int_assist_wrk_x_int_val_idx_slot_elem) return NULL;
    int_assist_wrk_clear_state_x_x_void_x();
    const char *loc_assist_wrk_bor_char_ptrC_res_payload_byte=NULL;
    /* A tray crop is always checked against this frame's calibrated
       volume, including when its search centre came from the gyro. */
    if (int_motion_wrk_own_dbl_arr90_stat_projection_x[8]) {
        file_vision_any_x_recPoint_val_als_point_x loc_assist_wrk_x_point_val_stat_prediction_x=int_motion_wrk_predict_point_x_x_point_px(
            (file_vision_any_x_recPoint_val_als_point_x){prm_assist_wrk_x_dbl_val_in_horizontal_x,prm_assist_wrk_x_dbl_val_in_vertical_x},prm_assist_wrk_x_int_val_idx_slot_elem>=0);
        file_vision_any_x_recPoint_val_als_point_x loc_assist_wrk_x_point_val_stat_endpoint_x=int_motion_wrk_predict_point_x_x_point_px(
            (file_vision_any_x_recPoint_val_als_point_x){prm_assist_wrk_x_dbl_val_in_edgeHorizontal_x,prm_assist_wrk_x_dbl_val_in_edgeVertical_x},prm_assist_wrk_x_int_val_idx_slot_elem>=0);
        if (prm_assist_wrk_x_int_val_idx_slot_elem>=0) {
            loc_assist_wrk_x_point_val_stat_prediction_x=int_candidate_wrk_unproject_point_x_x_point_mm(loc_assist_wrk_x_point_val_stat_prediction_x);
            loc_assist_wrk_x_point_val_stat_endpoint_x=int_candidate_wrk_unproject_point_x_x_point_mm(loc_assist_wrk_x_point_val_stat_endpoint_x);
        }
        loc_assist_wrk_bor_char_ptrC_res_payload_byte=
            int_assist_wrk_read_region_x_bor_charPtrC_byte(prm_assist_wrk_x_int_val_idx_slot_elem,
            loc_assist_wrk_x_point_val_stat_prediction_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,loc_assist_wrk_x_point_val_stat_prediction_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x,loc_assist_wrk_x_point_val_stat_endpoint_x.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,loc_assist_wrk_x_point_val_stat_endpoint_x.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x);
    }
    if (!*int_vision_wrk_own_char_arr8897_stat_payload_byte && !int_vision_wrk_x_int_val_flag_isAmbiguous_x)
        loc_assist_wrk_bor_char_ptrC_res_payload_byte=
            int_assist_wrk_read_region_x_bor_charPtrC_byte(prm_assist_wrk_x_int_val_idx_slot_elem,
            prm_assist_wrk_x_dbl_val_in_horizontal_x,prm_assist_wrk_x_dbl_val_in_vertical_x,prm_assist_wrk_x_dbl_val_in_edgeHorizontal_x,prm_assist_wrk_x_dbl_val_in_edgeVertical_x);
    if (!prm_assist_wrk_x_int_val_idx_slot_elem && !*int_vision_wrk_own_char_arr8897_stat_payload_byte && int_vision_wrk_x_int_val_flag_isUnresolved_x && !int_vision_wrk_x_int_val_flag_isAmbiguous_x) int_vision_wrk_x_int_val_flag_isAmbiguous_x=2;
    if (*int_vision_wrk_own_char_arr8897_stat_payload_byte || int_vision_wrk_x_int_val_flag_isAmbiguous_x) int_candidate_wrk_clear_state_x_x_void_x();
    return loc_assist_wrk_bor_char_ptrC_res_payload_byte;
}
