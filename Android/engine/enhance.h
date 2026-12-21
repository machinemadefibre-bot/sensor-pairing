/* Crop coordinates are full-frame sensor pixels. Decode the unresampled
   candidate first. Preserve the WeChat scale schedule and border, using
   the official super-resolution network on small difficult crops. */
#include "wechat_sr.h"
static void internal_candidate_workerThread_x_void_function_result_retry_x(double parameter_candidate_workerThread_owned_double_value_input_left_pixel,double parameter_candidate_workerThread_owned_double_value_input_top_pixel,double parameter_candidate_workerThread_owned_double_value_input_right_pixel,double parameter_candidate_workerThread_owned_double_value_input_bottom_pixel,
                   double parameter_candidate_workerThread_owned_double_value_input_halfWidth_x,double parameter_candidate_workerThread_owned_double_value_input_halfHeight_x,int parameter_candidate_workerThread_owned_int_value_flag_marker_x) {
    double local_candidate_workerThread_owned_double_value_length_horizontalPadding_pixel=fmax(15.,.1*(parameter_candidate_workerThread_owned_double_value_input_right_pixel-parameter_candidate_workerThread_owned_double_value_input_left_pixel)), local_candidate_workerThread_owned_double_value_length_verticalPadding_pixel=fmax(15.,.1*(parameter_candidate_workerThread_owned_double_value_input_bottom_pixel-parameter_candidate_workerThread_owned_double_value_input_top_pixel));
    /* The main scanner must see exactly the same pixels as a slot
       worker holding a copy of its sampling band, including at edges. */
    if (!parameter_candidate_workerThread_owned_int_value_flag_marker_x && !internal_tray_workerThread_owned_int_value_state_closeUp_x && !source_x && !source_y) {
        Point local_candidate_workerThread_owned_point_value_input_center_millimeter=internal_volume_workerThread_owned_point_value_state_origin_x;
        const unsigned *local_candidate_workerThread_borrowed_unsignedInt_ptrConst_input_band_pixel=slot_band(local_candidate_workerThread_owned_point_value_input_center_millimeter.x,local_candidate_workerThread_owned_point_value_input_center_millimeter.y,2*parameter_candidate_workerThread_owned_double_value_input_halfWidth_x,2*parameter_candidate_workerThread_owned_double_value_input_halfHeight_x);
        if (local_candidate_workerThread_borrowed_unsignedInt_ptrConst_input_band_pixel) {
            parameter_candidate_workerThread_owned_double_value_input_left_pixel=fmax(parameter_candidate_workerThread_owned_double_value_input_left_pixel,local_candidate_workerThread_borrowed_unsignedInt_ptrConst_input_band_pixel[0]+local_candidate_workerThread_owned_double_value_length_horizontalPadding_pixel);
            parameter_candidate_workerThread_owned_double_value_input_top_pixel=fmax(parameter_candidate_workerThread_owned_double_value_input_top_pixel,local_candidate_workerThread_borrowed_unsignedInt_ptrConst_input_band_pixel[1]+local_candidate_workerThread_owned_double_value_length_verticalPadding_pixel);
            parameter_candidate_workerThread_owned_double_value_input_right_pixel=fmin(parameter_candidate_workerThread_owned_double_value_input_right_pixel,local_candidate_workerThread_borrowed_unsignedInt_ptrConst_input_band_pixel[2]-local_candidate_workerThread_owned_double_value_length_horizontalPadding_pixel);
            parameter_candidate_workerThread_owned_double_value_input_bottom_pixel=fmin(parameter_candidate_workerThread_owned_double_value_input_bottom_pixel,local_candidate_workerThread_borrowed_unsignedInt_ptrConst_input_band_pixel[3]-local_candidate_workerThread_owned_double_value_length_verticalPadding_pixel);
        }
    }
    double local_candidate_workerThread_owned_double_value_offset_left_pixel=fmax(0.,floor(parameter_candidate_workerThread_owned_double_value_input_left_pixel-source_x-local_candidate_workerThread_owned_double_value_length_horizontalPadding_pixel));
    double local_candidate_workerThread_owned_double_value_offset_top_pixel=fmax(0.,floor(parameter_candidate_workerThread_owned_double_value_input_top_pixel-source_y-local_candidate_workerThread_owned_double_value_length_verticalPadding_pixel));
    double local_candidate_workerThread_owned_double_value_length_width_pixel=fmin(width,ceil(parameter_candidate_workerThread_owned_double_value_input_right_pixel-source_x+local_candidate_workerThread_owned_double_value_length_horizontalPadding_pixel))-local_candidate_workerThread_owned_double_value_offset_left_pixel;
    double local_candidate_workerThread_owned_double_value_length_height_pixel=fmin(height,ceil(parameter_candidate_workerThread_owned_double_value_input_bottom_pixel-source_y+local_candidate_workerThread_owned_double_value_length_verticalPadding_pixel))-local_candidate_workerThread_owned_double_value_offset_top_pixel;
    if (!(local_candidate_workerThread_owned_double_value_length_width_pixel>=2 && local_candidate_workerThread_owned_double_value_length_height_pixel>=2)) return;
    unsigned local_candidate_workerThread_owned_unsignedInt_value_offset_left_pixel=(unsigned)local_candidate_workerThread_owned_double_value_offset_left_pixel, local_candidate_workerThread_owned_unsignedInt_value_offset_top_pixel=(unsigned)local_candidate_workerThread_owned_double_value_offset_top_pixel;
    Point local_candidate_workerThread_owned_point_value_state_origin_pixel={local_candidate_workerThread_owned_double_value_offset_left_pixel+source_x,local_candidate_workerThread_owned_double_value_offset_top_pixel+source_y};
    int local_candidate_workerThread_owned_int_value_flag_small_x=local_candidate_workerThread_owned_double_value_length_width_pixel<320 || local_candidate_workerThread_owned_double_value_length_height_pixel<320;
    int local_candidate_workerThread_owned_int_value_flag_large_x=!local_candidate_workerThread_owned_int_value_flag_small_x && fmax(local_candidate_workerThread_owned_double_value_length_width_pixel,local_candidate_workerThread_owned_double_value_length_height_pixel)>=640;
    unsigned local_candidate_workerThread_owned_unsignedInt_value_state_cornerMask_x=count;
    for (int local_candidate_workerThread_owned_int_value_index_scale_element=0;local_candidate_workerThread_owned_int_value_index_scale_element<2+local_candidate_workerThread_owned_int_value_flag_small_x;local_candidate_workerThread_owned_int_value_index_scale_element++) {
        double local_candidate_workerThread_owned_double_value_state_step_pixel=local_candidate_workerThread_owned_int_value_flag_small_x && local_candidate_workerThread_owned_int_value_index_scale_element==1?.5:(local_candidate_workerThread_owned_int_value_index_scale_element==0)!=local_candidate_workerThread_owned_int_value_flag_large_x?1.:2.;
        if (fmax(local_candidate_workerThread_owned_double_value_length_width_pixel,local_candidate_workerThread_owned_double_value_length_height_pixel)>(local_candidate_workerThread_owned_double_value_state_step_pixel*MAX_SAMPLING_SIDE+(local_candidate_workerThread_owned_double_value_state_step_pixel==.5))) continue;
        int local_candidate_workerThread_owned_int_value_length_width_pixel=(int)floor(local_candidate_workerThread_owned_double_value_length_width_pixel/local_candidate_workerThread_owned_double_value_state_step_pixel)-(local_candidate_workerThread_owned_double_value_state_step_pixel==.5);
        int local_candidate_workerThread_owned_int_value_length_height_pixel=(int)floor(local_candidate_workerThread_owned_double_value_length_height_pixel/local_candidate_workerThread_owned_double_value_state_step_pixel)-(local_candidate_workerThread_owned_double_value_state_step_pixel==.5);
        if (!valid_region(local_candidate_workerThread_owned_int_value_length_width_pixel,local_candidate_workerThread_owned_int_value_length_height_pixel)) continue;
        uint8_t *local_candidate_workerThread_borrowed_uint8T_ptr_inputOutput_image_pixel=prepare(local_candidate_workerThread_owned_int_value_length_width_pixel,local_candidate_workerThread_owned_int_value_length_height_pixel,1);
        if (!local_candidate_workerThread_borrowed_uint8T_ptr_inputOutput_image_pixel) continue;
        if (local_candidate_workerThread_owned_double_value_state_step_pixel==.5 && local_candidate_workerThread_owned_double_value_length_width_pixel*local_candidate_workerThread_owned_double_value_length_height_pixel<160*160) {
            /* qr->image holds the packed input. Only after inference
               does the decoder reuse it for thresholding. */
            for (unsigned local_candidate_workerThread_owned_unsignedInt_value_index_row_element=0;local_candidate_workerThread_owned_unsignedInt_value_index_row_element<(unsigned)local_candidate_workerThread_owned_double_value_length_height_pixel;local_candidate_workerThread_owned_unsignedInt_value_index_row_element++)
                memcpy(local_candidate_workerThread_borrowed_uint8T_ptr_inputOutput_image_pixel+local_candidate_workerThread_owned_unsignedInt_value_index_row_element*(unsigned)local_candidate_workerThread_owned_double_value_length_width_pixel,gray+(local_candidate_workerThread_owned_unsignedInt_value_offset_top_pixel+local_candidate_workerThread_owned_unsignedInt_value_index_row_element)*width+local_candidate_workerThread_owned_unsignedInt_value_offset_left_pixel,(unsigned)local_candidate_workerThread_owned_double_value_length_width_pixel);
            if (!internal_wechatSuperResolution_anyThread_x_int_function_result_enhance_x(
                    local_candidate_workerThread_borrowed_uint8T_ptr_inputOutput_image_pixel,(int)local_candidate_workerThread_owned_double_value_length_width_pixel,(int)local_candidate_workerThread_owned_double_value_length_height_pixel,work)) continue;
        } else if (local_candidate_workerThread_owned_double_value_state_step_pixel==2.) {
            for (int local_candidate_workerThread_owned_int_value_index_row_element=0;local_candidate_workerThread_owned_int_value_index_row_element<local_candidate_workerThread_owned_int_value_length_height_pixel;local_candidate_workerThread_owned_int_value_index_row_element++) {
                const uint8_t *local_candidate_workerThread_borrowed_uint8T_ptrConst_input_row_pixel=gray+(local_candidate_workerThread_owned_unsignedInt_value_offset_top_pixel+2*local_candidate_workerThread_owned_int_value_index_row_element)*width+local_candidate_workerThread_owned_unsignedInt_value_offset_left_pixel;
                for (int local_candidate_workerThread_owned_int_value_index_column_element=0;local_candidate_workerThread_owned_int_value_index_column_element<local_candidate_workerThread_owned_int_value_length_width_pixel;local_candidate_workerThread_owned_int_value_index_column_element++) {
                    const uint8_t *local_candidate_workerThread_borrowed_uint8T_ptrConst_input_sample_pixel=local_candidate_workerThread_borrowed_uint8T_ptrConst_input_row_pixel+2*local_candidate_workerThread_owned_int_value_index_column_element;
                    work[local_candidate_workerThread_owned_int_value_index_row_element*local_candidate_workerThread_owned_int_value_length_width_pixel+local_candidate_workerThread_owned_int_value_index_column_element]=(uint8_t)((local_candidate_workerThread_borrowed_uint8T_ptrConst_input_sample_pixel[0]+local_candidate_workerThread_borrowed_uint8T_ptrConst_input_sample_pixel[1]+local_candidate_workerThread_borrowed_uint8T_ptrConst_input_sample_pixel[width]+local_candidate_workerThread_borrowed_uint8T_ptrConst_input_sample_pixel[width+1]+2)/4);
                }
            }
        } else extract(work,local_candidate_workerThread_owned_unsignedInt_value_offset_left_pixel,local_candidate_workerThread_owned_unsignedInt_value_offset_top_pixel,local_candidate_workerThread_owned_double_value_state_step_pixel);
        if (parameter_candidate_workerThread_owned_int_value_flag_marker_x) {
            memcpy(local_candidate_workerThread_borrowed_uint8T_ptr_inputOutput_image_pixel,work,qw*qh);
            scan_markers(local_candidate_workerThread_borrowed_uint8T_ptr_inputOutput_image_pixel,ORIGINAL,local_candidate_workerThread_owned_unsignedInt_value_offset_left_pixel,local_candidate_workerThread_owned_unsignedInt_value_offset_top_pixel,local_candidate_workerThread_owned_double_value_state_step_pixel);
            if (!fatal) scan_markers(quirc_begin(qr,NULL,NULL),file_hybrid_workerThread_x_enumFilter_value_input_hybrid_x,local_candidate_workerThread_owned_unsignedInt_value_offset_left_pixel,local_candidate_workerThread_owned_unsignedInt_value_offset_top_pixel,local_candidate_workerThread_owned_double_value_state_step_pixel);
            if (!fatal) scan_markers(quirc_begin(qr,NULL,NULL),LOCAL,local_candidate_workerThread_owned_unsignedInt_value_offset_left_pixel,local_candidate_workerThread_owned_unsignedInt_value_offset_top_pixel,local_candidate_workerThread_owned_double_value_state_step_pixel);
            if (fatal || count!=local_candidate_workerThread_owned_unsignedInt_value_state_cornerMask_x) return;
        } else {
            read_area(work,ORIGINAL,local_candidate_workerThread_owned_double_value_state_step_pixel,parameter_candidate_workerThread_owned_double_value_input_halfWidth_x,parameter_candidate_workerThread_owned_double_value_input_halfHeight_x,0,&local_candidate_workerThread_owned_point_value_state_origin_pixel);
            if (!ambiguity) read_area(quirc_begin(qr,NULL,NULL),file_hybrid_workerThread_x_enumFilter_value_input_hybrid_x,local_candidate_workerThread_owned_double_value_state_step_pixel,parameter_candidate_workerThread_owned_double_value_input_halfWidth_x,parameter_candidate_workerThread_owned_double_value_input_halfHeight_x,0,&local_candidate_workerThread_owned_point_value_state_origin_pixel);
            if (!ambiguity) read_area(quirc_begin(qr,NULL,NULL),LOCAL,local_candidate_workerThread_owned_double_value_state_step_pixel,parameter_candidate_workerThread_owned_double_value_input_halfWidth_x,parameter_candidate_workerThread_owned_double_value_input_halfHeight_x,0,&local_candidate_workerThread_owned_point_value_state_origin_pixel);
            if (ambiguity || *payload) return;
        }
    }
}

static void internal_candidate_workerThread_x_void_function_result_restore_x(double parameter_candidate_workerThread_owned_double_value_input_halfWidth_x,double parameter_candidate_workerThread_owned_double_value_input_halfHeight_x) {
    if (!*payload && !ambiguity && internal_candidate_workerThread_owned_int_value_count_support_element) {
        double local_candidate_workerThread_owned_double_value_length_reach_pixel=(internal_candidate_workerThread_owned_int_value_count_support_element==1?4.:internal_candidate_workerThread_owned_int_value_count_support_element==2?2.5:2.)*internal_candidate_workerThread_owned_detection_value_state_proposal_pixel.radius;
        internal_candidate_workerThread_x_void_function_result_retry_x(internal_candidate_workerThread_owned_detection_value_state_proposal_pixel.x-local_candidate_workerThread_owned_double_value_length_reach_pixel,internal_candidate_workerThread_owned_detection_value_state_proposal_pixel.y-local_candidate_workerThread_owned_double_value_length_reach_pixel,internal_candidate_workerThread_owned_detection_value_state_proposal_pixel.x+local_candidate_workerThread_owned_double_value_length_reach_pixel,internal_candidate_workerThread_owned_detection_value_state_proposal_pixel.y+local_candidate_workerThread_owned_double_value_length_reach_pixel,parameter_candidate_workerThread_owned_double_value_input_halfWidth_x,parameter_candidate_workerThread_owned_double_value_input_halfHeight_x,0);
    }
    if (*payload || ambiguity) internal_candidate_workerThread_x_void_function_result_clear_x();
}

/* The full-frame network runs once, only if the ordinary marker sweep
   or close-up could not read the frame. A box never counts as a marker.
   Check every proposal through the same QR and identity checks. */
#include "wechat_detector.h"
static void internal_candidate_workerThread_x_void_function_result_detect_x(int parameter_candidate_workerThread_owned_int_value_flag_marker_x) {
    float local_candidate_workerThread_owned_float_array100Array5_result_box_pixel[100][5];
    int local_candidate_workerThread_owned_int_value_count_proposal_element=internal_wechatDetection_anyThread_x_int_function_result_detect_x(gray,(int)width,(int)height,local_candidate_workerThread_owned_float_array100Array5_result_box_pixel);
    for (int local_candidate_workerThread_owned_int_value_index_box_element=0;local_candidate_workerThread_owned_int_value_index_box_element<local_candidate_workerThread_owned_int_value_count_proposal_element;local_candidate_workerThread_owned_int_value_index_box_element++) {
        const float *local_candidate_workerThread_borrowed_float_ptrConst_input_box_pixel=local_candidate_workerThread_owned_float_array100Array5_result_box_pixel[local_candidate_workerThread_owned_int_value_index_box_element];
        Detection local_candidate_workerThread_owned_detection_value_state_candidate_pixel={.5*(local_candidate_workerThread_borrowed_float_ptrConst_input_box_pixel[0]+local_candidate_workerThread_borrowed_float_ptrConst_input_box_pixel[2]),.5*(local_candidate_workerThread_borrowed_float_ptrConst_input_box_pixel[1]+local_candidate_workerThread_borrowed_float_ptrConst_input_box_pixel[3]),
                              .25*hypot(local_candidate_workerThread_borrowed_float_ptrConst_input_box_pixel[2]-local_candidate_workerThread_borrowed_float_ptrConst_input_box_pixel[0],local_candidate_workerThread_borrowed_float_ptrConst_input_box_pixel[3]-local_candidate_workerThread_borrowed_float_ptrConst_input_box_pixel[1])};
        if (parameter_candidate_workerThread_owned_int_value_flag_marker_x) {
            int local_candidate_workerThread_owned_int_value_flag_known_x=0;
            for (int local_candidate_workerThread_owned_int_value_index_marker_element=0;local_candidate_workerThread_owned_int_value_index_marker_element<4;local_candidate_workerThread_owned_int_value_index_marker_element++)
                if ((count & corner_flag(local_candidate_workerThread_owned_int_value_index_marker_element)) && hypot(corner[local_candidate_workerThread_owned_int_value_index_marker_element].x-local_candidate_workerThread_owned_detection_value_state_candidate_pixel.x,corner[local_candidate_workerThread_owned_int_value_index_marker_element].y-local_candidate_workerThread_owned_detection_value_state_candidate_pixel.y)<local_candidate_workerThread_owned_detection_value_state_candidate_pixel.radius)
                    local_candidate_workerThread_owned_int_value_flag_known_x=1;
            if (local_candidate_workerThread_owned_int_value_flag_known_x) continue;
        }
        unsigned local_candidate_workerThread_owned_unsignedInt_value_state_cornerMask_x=count;
        internal_candidate_workerThread_x_void_function_result_retry_x(local_candidate_workerThread_borrowed_float_ptrConst_input_box_pixel[0],local_candidate_workerThread_borrowed_float_ptrConst_input_box_pixel[1],local_candidate_workerThread_borrowed_float_ptrConst_input_box_pixel[2],local_candidate_workerThread_borrowed_float_ptrConst_input_box_pixel[3],width,height,parameter_candidate_workerThread_owned_int_value_flag_marker_x);
        if (parameter_candidate_workerThread_owned_int_value_flag_marker_x?fatal:ambiguity) {
            internal_candidate_workerThread_x_void_function_result_clear_x();
            return;
        }
        if (local_candidate_workerThread_owned_unsignedInt_value_state_cornerMask_x==count && internal_candidate_workerThread_owned_int_value_count_support_element<4) {
            internal_candidate_workerThread_owned_detection_value_state_proposal_pixel=local_candidate_workerThread_owned_detection_value_state_candidate_pixel;
            internal_candidate_workerThread_owned_int_value_count_support_element=4;
        }
    }
    if (parameter_candidate_workerThread_owned_int_value_flag_marker_x?__builtin_popcount(count)>=3:*payload) internal_candidate_workerThread_x_void_function_result_clear_x();
}
