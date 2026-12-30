/* Crop coordinates are full-frame sensor pixels. Decode the unresampled
   candidate first. Preserve the WeChat scale schedule and border, using
   the official super-resolution network on small difficult crops. */
#include "wechat_sr.h"
static void int_candidate_wrk_retry_region_x_x_void_x(double prm_candidate_wrk_x_dbl_val_in_left_px,double prm_candidate_wrk_x_dbl_val_in_top_px,double prm_candidate_wrk_x_dbl_val_in_right_px,double prm_candidate_wrk_x_dbl_val_in_bottom_px,
                   double prm_candidate_wrk_x_dbl_val_in_halfWidth_x,double prm_candidate_wrk_x_dbl_val_in_halfHeight_x,int prm_candidate_wrk_x_int_val_flag_isMarker_x) {
    double loc_candidate_wrk_x_dbl_val_len_horizontalPadding_px=fmax(15.,.1*(prm_candidate_wrk_x_dbl_val_in_right_px-prm_candidate_wrk_x_dbl_val_in_left_px)), loc_candidate_wrk_x_dbl_val_len_verticalPadding_px=fmax(15.,.1*(prm_candidate_wrk_x_dbl_val_in_bottom_px-prm_candidate_wrk_x_dbl_val_in_top_px));
    /* The main scanner must see exactly the same pixels as a slot
       worker holding a copy of its sampling band, including at edges. */
    if (!prm_candidate_wrk_x_int_val_flag_isMarker_x && !int_tray_wrk_x_int_val_flag_isCloseUp_x &&
        !int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px && !int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px) {
        file_vision_any_x_recPoint_val_als_point_x loc_candidate_wrk_x_point_val_in_center_mm=int_volume_wrk_x_point_val_stat_origin_mm;
        const unsigned *loc_candidate_wrk_bor_uint_ptrC_in_band_px=slot_band(loc_candidate_wrk_x_point_val_in_center_mm.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,loc_candidate_wrk_x_point_val_in_center_mm.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x,2*prm_candidate_wrk_x_dbl_val_in_halfWidth_x,2*prm_candidate_wrk_x_dbl_val_in_halfHeight_x);
        if (loc_candidate_wrk_bor_uint_ptrC_in_band_px) {
            prm_candidate_wrk_x_dbl_val_in_left_px=fmax(prm_candidate_wrk_x_dbl_val_in_left_px,loc_candidate_wrk_bor_uint_ptrC_in_band_px[0]+loc_candidate_wrk_x_dbl_val_len_horizontalPadding_px);
            prm_candidate_wrk_x_dbl_val_in_top_px=fmax(prm_candidate_wrk_x_dbl_val_in_top_px,loc_candidate_wrk_bor_uint_ptrC_in_band_px[1]+loc_candidate_wrk_x_dbl_val_len_verticalPadding_px);
            prm_candidate_wrk_x_dbl_val_in_right_px=fmin(prm_candidate_wrk_x_dbl_val_in_right_px,loc_candidate_wrk_bor_uint_ptrC_in_band_px[2]-loc_candidate_wrk_x_dbl_val_len_horizontalPadding_px);
            prm_candidate_wrk_x_dbl_val_in_bottom_px=fmin(prm_candidate_wrk_x_dbl_val_in_bottom_px,loc_candidate_wrk_bor_uint_ptrC_in_band_px[3]-loc_candidate_wrk_x_dbl_val_len_verticalPadding_px);
        }
    }
    double loc_candidate_wrk_x_dbl_val_off_left_px=fmax(0.,floor(prm_candidate_wrk_x_dbl_val_in_left_px-int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px-loc_candidate_wrk_x_dbl_val_len_horizontalPadding_px));
    double loc_candidate_wrk_x_dbl_val_off_top_px=fmax(0.,floor(prm_candidate_wrk_x_dbl_val_in_top_px-int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px-loc_candidate_wrk_x_dbl_val_len_verticalPadding_px));
    double loc_candidate_wrk_x_dbl_val_len_width_px=fmin(int_vision_wrk_x_uint_val_dim_width_px,ceil(prm_candidate_wrk_x_dbl_val_in_right_px-int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px+loc_candidate_wrk_x_dbl_val_len_horizontalPadding_px))-loc_candidate_wrk_x_dbl_val_off_left_px;
    double loc_candidate_wrk_x_dbl_val_len_height_px=fmin(int_vision_wrk_x_uint_val_dim_height_px,ceil(prm_candidate_wrk_x_dbl_val_in_bottom_px-int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px+loc_candidate_wrk_x_dbl_val_len_verticalPadding_px))-loc_candidate_wrk_x_dbl_val_off_top_px;
    if (!(loc_candidate_wrk_x_dbl_val_len_width_px>=2 && loc_candidate_wrk_x_dbl_val_len_height_px>=2)) return;
    unsigned loc_candidate_wrk_x_uint_val_off_left_px=(unsigned)loc_candidate_wrk_x_dbl_val_off_left_px, loc_candidate_wrk_x_uint_val_off_top_px=(unsigned)loc_candidate_wrk_x_dbl_val_off_top_px;
    file_vision_any_x_recPoint_val_als_point_x loc_candidate_wrk_x_point_val_stat_origin_px = {
        loc_candidate_wrk_x_dbl_val_off_left_px + int_vision_wrk_x_uint_val_off_sourceHorizontalCoordinate_px,
        loc_candidate_wrk_x_dbl_val_off_top_px + int_vision_wrk_x_uint_val_off_sourceVerticalCoordinate_px};
    int loc_candidate_wrk_x_int_val_flag_isSmall_x=loc_candidate_wrk_x_dbl_val_len_width_px<320 || loc_candidate_wrk_x_dbl_val_len_height_px<320;
    int loc_candidate_wrk_x_int_val_flag_isLarge_x=!loc_candidate_wrk_x_int_val_flag_isSmall_x && fmax(loc_candidate_wrk_x_dbl_val_len_width_px,loc_candidate_wrk_x_dbl_val_len_height_px)>=640;
    unsigned loc_candidate_wrk_x_uint_val_mask_corner_bit=int_vision_wrk_x_uint_val_mask_cornerPresence_bit;
    for (int loc_candidate_wrk_x_int_val_idx_scale_elem=0;loc_candidate_wrk_x_int_val_idx_scale_elem<2+loc_candidate_wrk_x_int_val_flag_isSmall_x;loc_candidate_wrk_x_int_val_idx_scale_elem++) {
        double loc_candidate_wrk_x_dbl_val_stat_step_px=loc_candidate_wrk_x_int_val_flag_isSmall_x && loc_candidate_wrk_x_int_val_idx_scale_elem==1?.5:(loc_candidate_wrk_x_int_val_idx_scale_elem==0)!=loc_candidate_wrk_x_int_val_flag_isLarge_x?1.:2.;
        if (fmax(loc_candidate_wrk_x_dbl_val_len_width_px,loc_candidate_wrk_x_dbl_val_len_height_px)>(loc_candidate_wrk_x_dbl_val_stat_step_px*file_binding_any_x_int_val_cnst_maximumSamplingSide_px+(loc_candidate_wrk_x_dbl_val_stat_step_px==.5))) continue;
        int loc_candidate_wrk_x_int_val_len_width_px=(int)floor(loc_candidate_wrk_x_dbl_val_len_width_px/loc_candidate_wrk_x_dbl_val_stat_step_px)-(loc_candidate_wrk_x_dbl_val_stat_step_px==.5);
        int loc_candidate_wrk_x_int_val_len_height_px=(int)floor(loc_candidate_wrk_x_dbl_val_len_height_px/loc_candidate_wrk_x_dbl_val_stat_step_px)-(loc_candidate_wrk_x_dbl_val_stat_step_px==.5);
        if (!ext_binding_call_is_validRegion_x_x_int_x(loc_candidate_wrk_x_int_val_len_width_px,loc_candidate_wrk_x_int_val_len_height_px)) continue;
        uint8_t *loc_candidate_wrk_bor_u8_ptr_io_image_px=int_vision_wrk_prepare_imageBuffer_x_bor_u8Ptr_px(loc_candidate_wrk_x_int_val_len_width_px,loc_candidate_wrk_x_int_val_len_height_px,1);
        if (!loc_candidate_wrk_bor_u8_ptr_io_image_px) continue;
        /* single_step already exhausted original, local and hybrid on
           the unchanged full-size close-up before trying its proposals.
           Reuse only that empty result. Other crops and scales still run. */
        if (!prm_candidate_wrk_x_int_val_flag_isMarker_x &&
            int_tray_wrk_x_int_val_flag_isCloseUp_x &&
            !*int_vision_wrk_own_char_arr8897_stat_payload_byte &&
            loc_candidate_wrk_x_dbl_val_stat_step_px == 1. &&
            loc_candidate_wrk_x_point_val_stat_origin_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x == 0. &&
            loc_candidate_wrk_x_point_val_stat_origin_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x == 0. &&
            loc_candidate_wrk_x_dbl_val_len_width_px == int_vision_wrk_x_uint_val_dim_width_px &&
            loc_candidate_wrk_x_dbl_val_len_height_px == int_vision_wrk_x_uint_val_dim_height_px)
            continue;
        if (loc_candidate_wrk_x_dbl_val_stat_step_px==.5 && loc_candidate_wrk_x_dbl_val_len_width_px*loc_candidate_wrk_x_dbl_val_len_height_px<160*160) {
            /* qr->image holds the packed input. Only after inference
               does the decoder reuse it for thresholding. */
            for (unsigned loc_candidate_wrk_x_uint_val_idx_row_elem=0;loc_candidate_wrk_x_uint_val_idx_row_elem<(unsigned)loc_candidate_wrk_x_dbl_val_len_height_px;loc_candidate_wrk_x_uint_val_idx_row_elem++)
                memcpy(loc_candidate_wrk_bor_u8_ptr_io_image_px+loc_candidate_wrk_x_uint_val_idx_row_elem*(unsigned)loc_candidate_wrk_x_dbl_val_len_width_px,int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px+(loc_candidate_wrk_x_uint_val_off_top_px+loc_candidate_wrk_x_uint_val_idx_row_elem)*int_vision_wrk_x_uint_val_dim_width_px+loc_candidate_wrk_x_uint_val_off_left_px,(unsigned)loc_candidate_wrk_x_dbl_val_len_width_px);
            if (!int_weChatSuperResolution_any_enhance_image_x_x_int_x(
                    loc_candidate_wrk_bor_u8_ptr_io_image_px,(int)loc_candidate_wrk_x_dbl_val_len_width_px,(int)loc_candidate_wrk_x_dbl_val_len_height_px,int_vision_wrk_own_u8_ptr_stat_work_px)) continue;
        } else if (loc_candidate_wrk_x_dbl_val_stat_step_px==2.) {
            for (int loc_candidate_wrk_x_int_val_idx_row_elem=0;loc_candidate_wrk_x_int_val_idx_row_elem<loc_candidate_wrk_x_int_val_len_height_px;loc_candidate_wrk_x_int_val_idx_row_elem++) {
                const uint8_t *loc_candidate_wrk_bor_u8_ptrC_in_row_px=int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px+(loc_candidate_wrk_x_uint_val_off_top_px+2*loc_candidate_wrk_x_int_val_idx_row_elem)*int_vision_wrk_x_uint_val_dim_width_px+loc_candidate_wrk_x_uint_val_off_left_px;
                for (int loc_candidate_wrk_x_int_val_idx_column_elem=0;loc_candidate_wrk_x_int_val_idx_column_elem<loc_candidate_wrk_x_int_val_len_width_px;loc_candidate_wrk_x_int_val_idx_column_elem++) {
                    const uint8_t *loc_candidate_wrk_bor_u8_ptrC_in_sample_px=loc_candidate_wrk_bor_u8_ptrC_in_row_px+2*loc_candidate_wrk_x_int_val_idx_column_elem;
                    int_vision_wrk_own_u8_ptr_stat_work_px[loc_candidate_wrk_x_int_val_idx_row_elem*loc_candidate_wrk_x_int_val_len_width_px+loc_candidate_wrk_x_int_val_idx_column_elem]=(uint8_t)((loc_candidate_wrk_bor_u8_ptrC_in_sample_px[0]+loc_candidate_wrk_bor_u8_ptrC_in_sample_px[1]+loc_candidate_wrk_bor_u8_ptrC_in_sample_px[int_vision_wrk_x_uint_val_dim_width_px]+loc_candidate_wrk_bor_u8_ptrC_in_sample_px[int_vision_wrk_x_uint_val_dim_width_px+1]+2)/4);
                }
            }
        } else int_vision_wrk_extract_region_x_x_void_x(int_vision_wrk_own_u8_ptr_stat_work_px,loc_candidate_wrk_x_uint_val_off_left_px,loc_candidate_wrk_x_uint_val_off_top_px,loc_candidate_wrk_x_dbl_val_stat_step_px);
        if (prm_candidate_wrk_x_int_val_flag_isMarker_x) {
            memcpy(loc_candidate_wrk_bor_u8_ptr_io_image_px,
                int_vision_wrk_own_u8_ptr_stat_work_px,
                int_vision_wrk_x_int_val_dim_decoderWidth_px * int_vision_wrk_x_int_val_dim_decoderHeight_px);
            int_vision_wrk_scan_marker_x_x_void_x(loc_candidate_wrk_bor_u8_ptr_io_image_px,file_pixel_any_x_int_val_cnst_original_x,loc_candidate_wrk_x_uint_val_off_left_px,loc_candidate_wrk_x_uint_val_off_top_px,loc_candidate_wrk_x_dbl_val_stat_step_px);
            if (!int_vision_wrk_x_int_val_err_fatalError_x) int_vision_wrk_scan_marker_x_x_void_x(quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL),file_hybrid_any_x_int_val_cnst_hybrid_x,loc_candidate_wrk_x_uint_val_off_left_px,loc_candidate_wrk_x_uint_val_off_top_px,loc_candidate_wrk_x_dbl_val_stat_step_px);
            if (!int_vision_wrk_x_int_val_err_fatalError_x)
                int_vision_wrk_scan_marker_x_x_void_x(quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x, NULL, NULL),
                    file_pixel_any_x_int_val_cnst_local_x,
                    loc_candidate_wrk_x_uint_val_off_left_px,
                    loc_candidate_wrk_x_uint_val_off_top_px,
                    loc_candidate_wrk_x_dbl_val_stat_step_px);
            if (int_vision_wrk_x_int_val_err_fatalError_x ||
                int_vision_wrk_x_uint_val_mask_cornerPresence_bit != loc_candidate_wrk_x_uint_val_mask_corner_bit)
                return;
        } else {
            file_recovery_any_x_recRejectedGridList_val_als_rejectedGridList_x loc_candidate_wrk_x_rejectedGridList_val_stat_failureList_x;
            loc_candidate_wrk_x_rejectedGridList_val_stat_failureList_x.fld_recovery_wrk_x_uint_val_cnt_rejectedGrid_elem = 0;
            int_vision_wrk_read_area_x_x_void_x(&loc_candidate_wrk_x_rejectedGridList_val_stat_failureList_x, int_vision_wrk_own_u8_ptr_stat_work_px,file_pixel_any_x_int_val_cnst_original_x,loc_candidate_wrk_x_dbl_val_stat_step_px,prm_candidate_wrk_x_dbl_val_in_halfWidth_x,prm_candidate_wrk_x_dbl_val_in_halfHeight_x,0,&loc_candidate_wrk_x_point_val_stat_origin_px);
            if (!int_vision_wrk_x_int_val_flag_isAmbiguous_x) int_vision_wrk_read_area_x_x_void_x(&loc_candidate_wrk_x_rejectedGridList_val_stat_failureList_x, quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x,NULL,NULL),file_hybrid_any_x_int_val_cnst_hybrid_x,loc_candidate_wrk_x_dbl_val_stat_step_px,prm_candidate_wrk_x_dbl_val_in_halfWidth_x,prm_candidate_wrk_x_dbl_val_in_halfHeight_x,0,&loc_candidate_wrk_x_point_val_stat_origin_px);
            if (!int_vision_wrk_x_int_val_flag_isAmbiguous_x)
                int_vision_wrk_read_area_x_x_void_x(&loc_candidate_wrk_x_rejectedGridList_val_stat_failureList_x, quirc_begin(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x, NULL, NULL),
                    file_pixel_any_x_int_val_cnst_local_x,
                    loc_candidate_wrk_x_dbl_val_stat_step_px,
                    prm_candidate_wrk_x_dbl_val_in_halfWidth_x,
                    prm_candidate_wrk_x_dbl_val_in_halfHeight_x,
                    0,
                    &loc_candidate_wrk_x_point_val_stat_origin_px);
            if (int_vision_wrk_x_int_val_flag_isAmbiguous_x || *int_vision_wrk_own_char_arr8897_stat_payload_byte) return;
        }
    }
}

static void int_candidate_wrk_restore_region_x_x_void_x(double prm_candidate_wrk_x_dbl_val_in_halfWidth_x,double prm_candidate_wrk_x_dbl_val_in_halfHeight_x) {
    if (!*int_vision_wrk_own_char_arr8897_stat_payload_byte && !int_vision_wrk_x_int_val_flag_isAmbiguous_x &&
        int_candidate_wrk_x_int_val_cnt_support_elem) {
        double loc_candidate_wrk_x_dbl_val_len_reach_px=(int_candidate_wrk_x_int_val_cnt_support_elem==1?4.:int_candidate_wrk_x_int_val_cnt_support_elem==2?2.5:2.)*int_candidate_wrk_x_detection_val_stat_proposal_px.fld_vision_wrk_x_dbl_val_dim_radius_x;
        int_candidate_wrk_retry_region_x_x_void_x(int_candidate_wrk_x_detection_val_stat_proposal_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x-loc_candidate_wrk_x_dbl_val_len_reach_px,int_candidate_wrk_x_detection_val_stat_proposal_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x-loc_candidate_wrk_x_dbl_val_len_reach_px,int_candidate_wrk_x_detection_val_stat_proposal_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x+loc_candidate_wrk_x_dbl_val_len_reach_px,int_candidate_wrk_x_detection_val_stat_proposal_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x+loc_candidate_wrk_x_dbl_val_len_reach_px,prm_candidate_wrk_x_dbl_val_in_halfWidth_x,prm_candidate_wrk_x_dbl_val_in_halfHeight_x,0);
    }
    if (*int_vision_wrk_own_char_arr8897_stat_payload_byte || int_vision_wrk_x_int_val_flag_isAmbiguous_x)
        int_candidate_wrk_clear_state_x_x_void_x();
}

/* The full-frame network runs once, only if the ordinary marker sweep
   or close-up could not read the frame. A box never counts as a marker.
   Check every proposal through the same QR and identity checks. */
#include "wechat_detector.h"
static void int_candidate_wrk_detect_code_x_x_void_x(int prm_candidate_wrk_x_int_val_flag_isMarker_x) {
    float loc_candidate_wrk_own_flt_arr100Arr5_res_box_px[100][5];
    int loc_candidate_wrk_x_int_val_cnt_proposal_elem =
        int_weChatDetection_any_detect_code_x_x_int_x(int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px,
            (int)int_vision_wrk_x_uint_val_dim_width_px,
            (int)int_vision_wrk_x_uint_val_dim_height_px,
            loc_candidate_wrk_own_flt_arr100Arr5_res_box_px);
    for (int loc_candidate_wrk_x_int_val_idx_box_elem=0;loc_candidate_wrk_x_int_val_idx_box_elem<loc_candidate_wrk_x_int_val_cnt_proposal_elem;loc_candidate_wrk_x_int_val_idx_box_elem++) {
        const float *loc_candidate_wrk_bor_flt_ptrC_in_box_px=loc_candidate_wrk_own_flt_arr100Arr5_res_box_px[loc_candidate_wrk_x_int_val_idx_box_elem];
        file_vision_any_x_recDetection_val_als_detection_x loc_candidate_wrk_x_detection_val_stat_candidate_px={.5*(loc_candidate_wrk_bor_flt_ptrC_in_box_px[0]+loc_candidate_wrk_bor_flt_ptrC_in_box_px[2]),.5*(loc_candidate_wrk_bor_flt_ptrC_in_box_px[1]+loc_candidate_wrk_bor_flt_ptrC_in_box_px[3]),
                              .25*hypot(loc_candidate_wrk_bor_flt_ptrC_in_box_px[2]-loc_candidate_wrk_bor_flt_ptrC_in_box_px[0],loc_candidate_wrk_bor_flt_ptrC_in_box_px[3]-loc_candidate_wrk_bor_flt_ptrC_in_box_px[1])};
        if (prm_candidate_wrk_x_int_val_flag_isMarker_x) {
            int loc_candidate_wrk_x_int_val_flag_isKnown_x=0;
            for (int loc_candidate_wrk_x_int_val_idx_marker_elem=0;loc_candidate_wrk_x_int_val_idx_marker_elem<4;loc_candidate_wrk_x_int_val_idx_marker_elem++)
                if ((int_vision_wrk_x_uint_val_mask_cornerPresence_bit &
                        ext_binding_call_get_cornerBit_x_x_uint_bit(loc_candidate_wrk_x_int_val_idx_marker_elem)) &&
                    hypot(int_vision_wrk_own_point_arr4_stat_corner_px[loc_candidate_wrk_x_int_val_idx_marker_elem]
                                  .fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x -
                              loc_candidate_wrk_x_detection_val_stat_candidate_px.fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x,
                        int_vision_wrk_own_point_arr4_stat_corner_px[loc_candidate_wrk_x_int_val_idx_marker_elem]
                                .fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x -
                            loc_candidate_wrk_x_detection_val_stat_candidate_px.fld_vision_wrk_x_dbl_val_stat_verticalCoordinate_x) <
                        loc_candidate_wrk_x_detection_val_stat_candidate_px.fld_vision_wrk_x_dbl_val_dim_radius_x)
                    loc_candidate_wrk_x_int_val_flag_isKnown_x=1;
            if (loc_candidate_wrk_x_int_val_flag_isKnown_x) continue;
        }
        unsigned loc_candidate_wrk_x_uint_val_mask_corner_bit=int_vision_wrk_x_uint_val_mask_cornerPresence_bit;
        int_candidate_wrk_retry_region_x_x_void_x(loc_candidate_wrk_bor_flt_ptrC_in_box_px[0],loc_candidate_wrk_bor_flt_ptrC_in_box_px[1],loc_candidate_wrk_bor_flt_ptrC_in_box_px[2],loc_candidate_wrk_bor_flt_ptrC_in_box_px[3],int_vision_wrk_x_uint_val_dim_width_px,int_vision_wrk_x_uint_val_dim_height_px,prm_candidate_wrk_x_int_val_flag_isMarker_x);
        if (prm_candidate_wrk_x_int_val_flag_isMarker_x ? int_vision_wrk_x_int_val_err_fatalError_x
                                                        : int_vision_wrk_x_int_val_flag_isAmbiguous_x) {
            int_candidate_wrk_clear_state_x_x_void_x();
            return;
        }
        if (loc_candidate_wrk_x_uint_val_mask_corner_bit==int_vision_wrk_x_uint_val_mask_cornerPresence_bit && int_candidate_wrk_x_int_val_cnt_support_elem<4) {
            int_candidate_wrk_x_detection_val_stat_proposal_px=loc_candidate_wrk_x_detection_val_stat_candidate_px;
            int_candidate_wrk_x_int_val_cnt_support_elem=4;
        }
    }
    if (prm_candidate_wrk_x_int_val_flag_isMarker_x ? __builtin_popcount(int_vision_wrk_x_uint_val_mask_cornerPresence_bit) >= 3
                                                    : *int_vision_wrk_own_char_arr8897_stat_payload_byte)
        int_candidate_wrk_clear_state_x_x_void_x();
}
