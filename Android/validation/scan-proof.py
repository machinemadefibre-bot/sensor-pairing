"""Check the actual marker, slot and close-up schedules with abstract pixel work."""
from pathlib import Path
import subprocess as sp
import sys, tempfile

home = Path(__file__).resolve().parents[1]
out = Path(sys.argv[1]).resolve() if len(sys.argv)>1 else home/'out'/'scan-proof'
out.mkdir(exist_ok=True, parents=True)
src = (home/'engine/vision.c').read_text(encoding='utf8')

def part(a, b='\n}', text=src):
    start = text.index(a)
    return text[start:text.index(b, start)]

# Keep the production branching, modelling successful pixel operations and arbitrary
# failures/ambiguities. Simulate the main slot pass without a detected payload.
facade = r'''
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#include "binding.h"
#include "quirc_internal.h"
@FILTERS@;
@POINT@
@REJECTED@
static unsigned int_proofScan_call_generate_choice_x_x_uint_x(void){unsigned loc_proofScan_call_x_uint_val_res_choice_x; __CPROVER_havoc_object(&loc_proofScan_call_x_uint_val_res_choice_x); return loc_proofScan_call_x_uint_val_res_choice_x;}
static int int_vision_wrk_x_int_val_err_fatalError_x,int_vision_wrk_x_int_val_flag_isCalibrated_x,int_vision_wrk_x_int_val_stat_issue_x,int_vision_wrk_x_int_val_flag_isAmbiguous_x;
static int int_proofScan_call_x_int_val_cnt_step_elem,int_proofScan_call_x_int_val_dim_side_px,int_proofScan_call_x_int_val_idx_tile_elem,int_proofScan_call_x_int_val_cnt_pass_elem,int_proofScan_call_x_int_val_cnt_sharpenPass_elem,int_proofScan_call_x_int_val_cnt_frame_frm;
static int int_proofScan_call_x_int_val_flag_isCalibrated_x,int_proofScan_call_x_int_val_flag_isCloseUp_x,int_proofScan_call_x_int_val_idx_lastScale_elem,int_proofScan_call_x_int_val_flag_hasFailed_x;
static unsigned int_vision_wrk_x_uint_val_dim_width_px,int_vision_wrk_x_uint_val_dim_height_px=400,int_vision_wrk_x_uint_val_cnt_loadedRow_row=400,int_vision_wrk_x_uint_val_mask_cornerPresence_bit;
static unsigned int_proofScan_call_x_uint_val_idx_fullScale_elem;
static char int_vision_wrk_own_char_arr8897_stat_payload_byte[QUIRC_MAX_PAYLOAD+1];
static uint8_t int_proofScan_call_x_u8_val_stat_sourcePixel_px,*int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px=&int_proofScan_call_x_u8_val_stat_sourcePixel_px,*int_vision_wrk_own_u8_ptr_stat_work_px=&int_proofScan_call_x_u8_val_stat_sourcePixel_px;
static struct quirc int_proofScan_call_x_recQuirc_val_stat_decoder_x,*int_vision_wrk_own_recQuirc_ptr_stat_decoder_x=&int_proofScan_call_x_recQuirc_val_stat_decoder_x;
static int int_tray_wrk_x_int_val_version_protocol_x,int_tray_wrk_x_int_val_flag_isCloseUp_x;
static char int_tray_wrk_own_char_arr8897_identity_door_byte[QUIRC_MAX_PAYLOAD+1];
static double int_motion_wrk_own_dbl_arr90_stat_projection_x[90];
static int int_tray_wrk_x_int_val_cnt_faceSlot_elem;
uint8_t *quirc_begin(struct quirc *prm_proofScan_call_bor_recQuirc_ptr_io_decoder_x,int *prm_proofScan_call_bor_int_ptr_out_width_px,int *prm_proofScan_call_bor_int_ptr_out_height_px){return &int_proofScan_call_x_u8_val_stat_sourcePixel_px;}
static void int_vision_wrk_extract_region_x_x_void_x(uint8_t *prm_proofScan_call_bor_u8_ptr_io_buffer_px,unsigned prm_proofScan_call_x_uint_val_off_horizontalCoordinate_px,unsigned prm_proofScan_call_x_uint_val_off_verticalCoordinate_px,double prm_proofScan_call_x_dbl_val_ratio_scale_x){int_proofScan_call_x_int_val_cnt_frame_frm++;}
static void int_vision_wrk_denoise_image_x_x_void_x(uint8_t *prm_proofScan_call_bor_u8_ptr_io_buffer_px){}
static void int_candidate_wrk_clear_state_x_x_void_x(void){}
static void int_assist_wrk_clear_state_x_x_void_x(void){}
static void int_candidate_wrk_scan_polarity_x_x_void_x(void){}
static void int_motion_wrk_search_region_x_x_void_x(void){}
static void int_tray_wrk_search_neighbor_x_x_void_x(void){}
static void int_candidate_wrk_detect_code_x_x_void_x(int prm_proofScan_call_x_int_val_in_mode_x){}
static void int_candidate_wrk_restore_region_x_x_void_x(double prm_proofScan_call_x_dbl_val_dim_halfWidth_mm,double prm_proofScan_call_x_dbl_val_dim_halfHeight_mm){}
static void int_hybrid_wrk_invert_image_x_x_void_x(void){}
static void int_assist_wrk_begin_pass_x_x_void_x(int prm_proofScan_call_x_int_val_idx_slot_elem,double prm_proofScan_call_x_dbl_val_in_horizontalCenter_mm,double prm_proofScan_call_x_dbl_val_in_verticalCenter_mm,double prm_proofScan_call_x_dbl_val_dim_halfWidth_mm,double prm_proofScan_call_x_dbl_val_dim_halfHeight_mm){}
static int int_tray_wrk_calibrate_tray_x_x_int_x(void){return int_vision_wrk_x_uint_val_mask_cornerPresence_bit==15 ? int_proofScan_call_x_int_val_flag_isCalibrated_x : -1;}
static uint8_t *int_vision_wrk_prepare_imageBuffer_x_bor_u8Ptr_px(int prm_proofScan_call_x_int_val_dim_width_px,int prm_proofScan_call_x_int_val_dim_height_px,int prm_proofScan_call_x_int_val_in_mode_x) {
    int_proofScan_call_x_int_val_flag_hasFailed_x=int_proofScan_call_generate_choice_x_x_uint_x()==0;
    return int_proofScan_call_x_int_val_flag_hasFailed_x?NULL:&int_proofScan_call_x_u8_val_stat_sourcePixel_px;
}
static void int_vision_wrk_scan_marker_x_x_void_x(uint8_t *prm_proofScan_call_bor_u8_ptr_io_buffer_px,enum tag_pixel_any_x_enumFilter_val_type_filter_x prm_proofScan_call_x_enumFilter_val_in_filter_x,unsigned prm_proofScan_call_x_uint_val_off_horizontalCoordinate_px,unsigned prm_proofScan_call_x_uint_val_off_verticalCoordinate_px,double prm_proofScan_call_x_dbl_val_ratio_scale_x) {
    static const int loc_proofScan_call_own_int_arr18C_in_side_px[]={4096,4096,4096,4096,1750,2160,2160,1920,960,1280,1536,1536,2560,2560,1800,1800,1800,1800};
    static const int loc_proofScan_call_own_int_arr18C_in_filter_x[]={file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_local_x,file_pixel_any_x_int_val_cnst_unbiased_x,
        file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_local_x,file_pixel_any_x_int_val_cnst_unbiased_x,file_pixel_any_x_int_val_cnst_filtered_x,file_pixel_any_x_int_val_cnst_lowContrast_x,file_pixel_any_x_int_val_cnst_filtered_x,file_pixel_any_x_int_val_cnst_filtered_x,file_pixel_any_x_int_val_cnst_filtered_x,file_pixel_any_x_int_val_cnst_filtered_x};
    /* Repeated native-resolution searches can be skipped.
       Too few markers can trigger double-resolution retries. */
    static const int loc_proofScan_call_own_int_arr9C_in_reducedPass_elem[]={4,5,6,12,13,14,15,16,17};
    assert(!int_vision_wrk_x_int_val_err_fatalError_x);
    if (int_vision_wrk_x_uint_val_dim_width_px==300 && int_proofScan_call_x_int_val_cnt_step_elem==9) {
        assert(prm_proofScan_call_x_enumFilter_val_in_filter_x==file_pixel_any_x_int_val_cnst_local_x && prm_proofScan_call_x_dbl_val_ratio_scale_x==0.5 && __builtin_popcount(int_vision_wrk_x_uint_val_mask_cornerPresence_bit)<3);
    } else {
        assert(int_proofScan_call_x_int_val_cnt_step_elem>=0 && int_proofScan_call_x_int_val_cnt_step_elem<(int_vision_wrk_x_uint_val_dim_width_px==300?9:18));
        int loc_proofScan_call_x_int_val_idx_pass_elem=int_vision_wrk_x_uint_val_dim_width_px==300?loc_proofScan_call_own_int_arr9C_in_reducedPass_elem[int_proofScan_call_x_int_val_cnt_step_elem]:int_proofScan_call_x_int_val_cnt_step_elem;
        assert(int_proofScan_call_x_int_val_dim_side_px==loc_proofScan_call_own_int_arr18C_in_side_px[loc_proofScan_call_x_int_val_idx_pass_elem] && prm_proofScan_call_x_enumFilter_val_in_filter_x==loc_proofScan_call_own_int_arr18C_in_filter_x[loc_proofScan_call_x_int_val_idx_pass_elem]);
        assert(int_proofScan_call_x_int_val_idx_tile_elem==(loc_proofScan_call_x_int_val_idx_pass_elem<4?loc_proofScan_call_x_int_val_idx_pass_elem:loc_proofScan_call_x_int_val_idx_pass_elem<14?-1:loc_proofScan_call_x_int_val_idx_pass_elem-14));
    }
    int_vision_wrk_x_uint_val_mask_cornerPresence_bit|=int_proofScan_call_generate_choice_x_x_uint_x()&15;
    if(int_proofScan_call_generate_choice_x_x_uint_x()==1) int_vision_wrk_x_int_val_err_fatalError_x=-2;
    int_proofScan_call_x_int_val_cnt_step_elem++;
}
static void int_vision_wrk_find_marker_x_x_void_x(enum tag_pixel_any_x_enumFilter_val_type_filter_x prm_vision_wrk_x_enumFilter_val_in_attempt_x,int prm_vision_wrk_x_int_val_dim_maximumSide_px,int prm_vision_wrk_x_int_val_in_split_x) {
    int_proofScan_call_x_int_val_dim_side_px=prm_vision_wrk_x_int_val_dim_maximumSide_px; int_proofScan_call_x_int_val_idx_tile_elem=prm_vision_wrk_x_int_val_in_split_x;
    unsigned loc_vision_wrk_x_uint_val_stat_horizontalOrigin_px=0,loc_vision_wrk_x_uint_val_stat_verticalOrigin_px=0; double loc_vision_wrk_x_dbl_val_stat_scale_x=1;
    uint8_t *loc_vision_wrk_bor_u8_ptr_stat_buffer_px=int_proofScan_call_generate_choice_x_x_uint_x()?&int_proofScan_call_x_u8_val_stat_sourcePixel_px:NULL;
@FIND@
}
@LOCATE@
static void int_vision_wrk_read_area_x_x_void_x(file_recovery_any_x_recRejectedGridList_val_als_rejectedGridList_x *prm_proofScan_call_bor_rejectedGridList_ptr_io_failureList_x, uint8_t *prm_proofScan_call_bor_u8_ptr_io_buffer_px,enum tag_pixel_any_x_enumFilter_val_type_filter_x prm_proofScan_call_x_enumFilter_val_in_filter_x,double prm_proofScan_call_x_dbl_val_ratio_scale_x,double prm_proofScan_call_x_dbl_val_dim_halfWidth_mm,double prm_proofScan_call_x_dbl_val_dim_halfHeight_mm,double prm_proofScan_call_x_dbl_val_off_phase_px,const void *prm_proofScan_call_bor_void_ptrC_in_origin_px){
    static const int loc_proofScan_call_own_int_arr30C_in_slotFilter_x[]={file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_unbiased_x,file_pixel_any_x_int_val_cnst_local_x,file_hybrid_any_x_int_val_cnst_hybrid_x,file_pixel_any_x_int_val_cnst_original_x,file_hybrid_any_x_int_val_cnst_hybrid_x,
        file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_unbiased_x,file_pixel_any_x_int_val_cnst_local_x,file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_unbiased_x,file_pixel_any_x_int_val_cnst_local_x,
        file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_local_x,file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_local_x,file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_local_x,
        file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_local_x,file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_local_x,file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_local_x,file_pixel_any_x_int_val_cnst_original_x,file_pixel_any_x_int_val_cnst_original_x};
    assert(!int_vision_wrk_x_int_val_flag_isAmbiguous_x);
    if (int_proofScan_call_x_int_val_flag_isCloseUp_x) {
        int loc_proofScan_call_x_int_val_idx_localPass_elem=2*int_proofScan_call_x_int_val_idx_lastScale_elem+1;
        assert(int_proofScan_call_x_int_val_cnt_pass_elem<loc_proofScan_call_x_int_val_idx_localPass_elem+5);
        assert(prm_proofScan_call_x_enumFilter_val_in_filter_x==(int_proofScan_call_x_int_val_cnt_pass_elem==loc_proofScan_call_x_int_val_idx_localPass_elem?file_pixel_any_x_int_val_cnst_local_x:int_proofScan_call_x_int_val_cnt_pass_elem==loc_proofScan_call_x_int_val_idx_localPass_elem+2||int_proofScan_call_x_int_val_cnt_pass_elem==loc_proofScan_call_x_int_val_idx_localPass_elem+4?file_hybrid_any_x_int_val_cnst_hybrid_x:
               int_proofScan_call_x_int_val_cnt_pass_elem==loc_proofScan_call_x_int_val_idx_localPass_elem+3||(int_proofScan_call_x_int_val_cnt_pass_elem<loc_proofScan_call_x_int_val_idx_localPass_elem && !(int_proofScan_call_x_int_val_cnt_pass_elem%2))?file_pixel_any_x_int_val_cnst_original_x:file_pixel_any_x_int_val_cnst_unbiased_x));
    } else assert(int_proofScan_call_x_int_val_cnt_pass_elem<30 && prm_proofScan_call_x_enumFilter_val_in_filter_x==loc_proofScan_call_own_int_arr30C_in_slotFilter_x[int_proofScan_call_x_int_val_cnt_pass_elem]);
    if(int_proofScan_call_generate_choice_x_x_uint_x()==2) int_vision_wrk_x_int_val_flag_isAmbiguous_x=1;
    int_proofScan_call_x_int_val_cnt_pass_elem++;
}
static void int_vision_wrk_filter_localNeighborhood_x_x_void_x(uint8_t *prm_proofScan_call_bor_u8_ptr_io_buffer_px,int prm_proofScan_call_x_int_val_dim_radius_px,enum tag_pixel_any_x_enumFilter_val_type_filter_x prm_proofScan_call_x_enumFilter_val_in_filter_x){
    assert(!int_vision_wrk_x_int_val_flag_isAmbiguous_x && int_proofScan_call_x_int_val_cnt_pass_elem==20+4*(int_proofScan_call_x_int_val_cnt_sharpenPass_elem/2)+int_proofScan_call_x_int_val_cnt_sharpenPass_elem%2 && prm_proofScan_call_x_int_val_dim_radius_px==(int_proofScan_call_x_int_val_cnt_sharpenPass_elem%2?7:5) && prm_proofScan_call_x_enumFilter_val_in_filter_x==file_pixel_any_x_int_val_cnst_sharpen_x);
    int_proofScan_call_x_int_val_cnt_sharpenPass_elem++;
}
static void int_proofScan_call_validate_slotSchedule_x_x_void_x(void){
@SLOT1@
            assert(loc_vision_wrk_x_size_val_idx_pitchIndex_elem<3 && int_proofScan_call_x_int_val_cnt_pass_elem==(loc_vision_wrk_x_size_val_idx_pitchIndex_elem?loc_vision_wrk_x_size_val_idx_pitchIndex_elem==1?12:18:0));
            assert(int_vision_wrk_own_dbl_arr3C_rate_samplingPitch_pxPerMm[loc_vision_wrk_x_size_val_idx_pitchIndex_elem]==(loc_vision_wrk_x_size_val_idx_pitchIndex_elem==0?8.:loc_vision_wrk_x_size_val_idx_pitchIndex_elem==1?16.:12.));
            double loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm=int_vision_wrk_own_dbl_arr3C_rate_samplingPitch_pxPerMm[loc_vision_wrk_x_size_val_idx_pitchIndex_elem];
            double loc_vision_wrk_x_dbl_val_stat_halfWidth_mm=1,loc_vision_wrk_x_dbl_val_stat_halfHeight_mm=1;
            uint8_t *loc_vision_wrk_bor_u8_ptr_out_destination_px=&int_proofScan_call_x_u8_val_stat_sourcePixel_px;
            for (int loc_regionOfInterest_wrk_x_int_val_mode_detail_x=0; loc_regionOfInterest_wrk_x_int_val_mode_detail_x<3 && !int_vision_wrk_x_int_val_flag_isAmbiguous_x; loc_regionOfInterest_wrk_x_int_val_mode_detail_x++) {
                double loc_regionOfInterest_wrk_x_dbl_val_off_phase_px=loc_regionOfInterest_wrk_x_int_val_mode_detail_x==2 ? .5 : 0;
@SLOT2@
}
static void int_vision_wrk_start_area_x_x_void_x(void){int_vision_wrk_x_int_val_flag_isAmbiguous_x=0;}
@SINGLE@
static void int_proofScan_call_validate_singleSchedule_x_x_void_x(unsigned prm_proofScan_call_x_uint_val_idx_fullScale_elem) {
    int_proofScan_call_x_uint_val_idx_fullScale_elem=prm_proofScan_call_x_uint_val_idx_fullScale_elem;
    int_proofScan_call_x_int_val_flag_isCloseUp_x=1; int_proofScan_call_x_int_val_cnt_pass_elem=int_vision_wrk_x_int_val_flag_isAmbiguous_x=0;
    int_proofScan_call_x_int_val_idx_lastScale_elem=prm_proofScan_call_x_uint_val_idx_fullScale_elem<3?prm_proofScan_call_x_uint_val_idx_fullScale_elem:2;
    const char *loc_proofScan_call_bor_char_ptrC_res_payload_byte=single();
    assert(loc_proofScan_call_bor_char_ptrC_res_payload_byte==(int_proofScan_call_x_int_val_flag_hasFailed_x?NULL:int_vision_wrk_own_char_arr8897_stat_payload_byte));
    if(loc_proofScan_call_bor_char_ptrC_res_payload_byte&&!int_vision_wrk_x_int_val_flag_isAmbiguous_x)assert(int_proofScan_call_x_int_val_cnt_pass_elem==2*int_proofScan_call_x_int_val_idx_lastScale_elem+6);
}
void ext_proofScan_call_validate_schedule_x_x_void_x(_Bool prm_proofScan_call_x_bool_val_flag_isLarge_x,_Bool prm_proofScan_call_x_bool_val_flag_isValid_x,_Bool prm_proofScan_call_x_bool_val_flag_isReady_x,unsigned prm_proofScan_call_x_uint_val_idx_fullScale_elem) {
    __CPROVER_assume(prm_proofScan_call_x_uint_val_idx_fullScale_elem<=3);
    int_vision_wrk_x_uint_val_dim_width_px=prm_proofScan_call_x_bool_val_flag_isLarge_x?3000:300;
    int_proofScan_call_x_int_val_flag_isCalibrated_x=prm_proofScan_call_x_bool_val_flag_isValid_x;
    if(!prm_proofScan_call_x_bool_val_flag_isReady_x)int_vision_wrk_x_uint_val_cnt_loadedRow_row=0;
    int loc_proofScan_call_x_int_val_stat_location_x=locate();
    if(!prm_proofScan_call_x_bool_val_flag_isReady_x){assert(loc_proofScan_call_x_int_val_stat_location_x==-3);assert(!int_proofScan_call_x_int_val_cnt_step_elem);assert(single()==NULL);return;}
    assert(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->finder_span==0);
    if(!int_vision_wrk_x_int_val_err_fatalError_x && !int_proofScan_call_x_int_val_flag_hasFailed_x) {
        assert(prm_proofScan_call_x_bool_val_flag_isLarge_x?int_proofScan_call_x_int_val_cnt_step_elem==18:int_proofScan_call_x_int_val_cnt_step_elem==9||int_proofScan_call_x_int_val_cnt_step_elem==10);
        assert(int_proofScan_call_x_int_val_cnt_frame_frm==int_proofScan_call_x_int_val_cnt_step_elem-(prm_proofScan_call_x_bool_val_flag_isLarge_x?3:2));
    }
    if(int_vision_wrk_x_int_val_err_fatalError_x)assert(loc_proofScan_call_x_int_val_stat_location_x==int_vision_wrk_x_int_val_err_fatalError_x);
    if(!int_vision_wrk_x_int_val_err_fatalError_x && !int_proofScan_call_x_int_val_flag_hasFailed_x && int_vision_wrk_x_uint_val_mask_cornerPresence_bit<15)assert(loc_proofScan_call_x_int_val_stat_location_x==-1);
    if(int_proofScan_call_x_int_val_flag_hasFailed_x)assert(loc_proofScan_call_x_int_val_stat_location_x==-3);
    assert((loc_proofScan_call_x_int_val_stat_location_x==1)==(!int_vision_wrk_x_int_val_err_fatalError_x && !int_proofScan_call_x_int_val_flag_hasFailed_x && int_vision_wrk_x_uint_val_mask_cornerPresence_bit==15 && int_proofScan_call_x_int_val_flag_isCalibrated_x));
    int_proofScan_call_validate_slotSchedule_x_x_void_x();
    if(!int_vision_wrk_x_int_val_flag_isAmbiguous_x)assert(int_proofScan_call_x_int_val_cnt_pass_elem==30 && int_proofScan_call_x_int_val_cnt_sharpenPass_elem==6);
    int_proofScan_call_validate_singleSchedule_x_x_void_x(prm_proofScan_call_x_uint_val_idx_fullScale_elem);
}
'''
pieces = dict(
    POINT=part('typedef struct { double fld_vision_wrk_x_dbl_val_stat_horizontalCoordinate_x', '\n'),
    REJECTED=part('typedef struct {\n    unsigned fld_recovery_wrk_x_uint_val_cnt_rejectedGrid_elem;', '\n\n', (home/'engine/recover.h').read_text(encoding='utf8')),
    FILTERS=part('enum tag_pixel_any_x_enumFilter_val_type_filter_x {',';',(home/'engine/pixels.h').read_text(encoding='utf8')),
    FIND=part('    if (!loc_vision_wrk_bor_u8_ptr_stat_buffer_px) {int_vision_wrk_x_int_val_err_fatalError_x=-3;return;}'),
    LOCATE=part('int locate_step(')+'\n}\n'+part('int locate(void)')+'\n}',
    SINGLE=part('int single_step(','int multiple(void)').replace('fmax(1,fmax(int_vision_wrk_x_uint_val_dim_width_px,int_vision_wrk_x_uint_val_dim_height_px)/loc_vision_wrk_own_int_arr3C_stat_sideList_x[prm_vision_wrk_x_uint_val_idx_passIndex_elem])','(prm_vision_wrk_x_uint_val_idx_passIndex_elem==int_proofScan_call_x_uint_val_idx_fullScale_elem?1:2)'),
    SLOT1=part('const double int_vision_wrk_own_dbl_arr3C_rate_samplingPitch_pxPerMm[]=',';')+';\n'+part('    for (size_t loc_vision_wrk_x_size_val_idx_pitchIndex_elem=0;loc_vision_wrk_x_size_val_idx_pitchIndex_elem<sizeof int_vision_wrk_own_dbl_arr3C_rate_samplingPitch_pxPerMm','        double loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm=fmin'),
    SLOT2=part('                if (!loc_regionOfInterest_wrk_x_int_val_mode_detail_x || !*int_vision_wrk_own_char_arr8897_stat_payload_byte)', '\n    }\n    int_candidate_wrk_restore_region_x_x_void_x(loc_vision_wrk_x_dbl_val_stat_halfWidth_mm,loc_vision_wrk_x_dbl_val_stat_halfHeight_mm);').replace('lround(loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm*loc_vision_wrk_x_int_val_idx_secondIndex_elem/5)','(loc_vision_wrk_x_dbl_val_rate_samplingDensity_pxPerMm*loc_vision_wrk_x_int_val_idx_secondIndex_elem/5+0.5)'))
for key,value in pieces.items():
    facade=facade.replace('@'+key+'@',value)
(out/'scan.c').write_text(facade,encoding='utf8')
with tempfile.TemporaryDirectory() as tmp:
    work=Path(tmp)
    (work/'scan.c').write_text(facade,encoding='utf8')
    for unit in ('engine/binding.h','vendor/quirc/quirc.h','vendor/quirc/quirc_internal.h'):
        (work/Path(unit).name).write_bytes((home/unit).read_bytes())
    vc=r'C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat'
    # Reachability runs only after the assertions and loop bounds have been
    # proved. Avoid duplicating those assertions as path constraints.
    for name,opts in [('proof','--unwinding-assertions --bounds-check --pointer-check --signed-overflow-check --unsigned-overflow-check --undefined-shift-check --trace'),('reach','--cover location --slice-formula --cover-failed-assertions')]:
        cmd='cbmc --32 scan.c --function '+'ext_proofScan_call_validate_schedule_x_x_void_x'+' --unwind 19 --drop-unused-functions '+opts
        (work/'verify.cmd').write_text('@echo off\ncall "'+vc+'" >nul\n'+cmd+'\n',encoding='ascii')
        log=out/('scan-'+name+'.txt')
        with log.open('wb') as output:
            sp.run(['cmd.exe','/d','/c','verify.cmd'],cwd=work,stdout=output,stderr=sp.STDOUT,check=True)
        print(log.read_text(errors='replace').splitlines()[-1])
