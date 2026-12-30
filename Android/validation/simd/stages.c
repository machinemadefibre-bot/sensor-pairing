/* Separate test translation unit. The measured kernels are the production
   functions, with their inputs and outputs resident in linear memory. */
#include "vision.c"
uint8_t *stage_gray(void) { return int_vision_wrk_own_u8_ptr_stat_grayscaleImage_px; }
void rewind_rows(void) { int_vision_wrk_x_uint_val_cnt_loadedRow_row=0; }
uint8_t *stage_prepare(int prm_testVector_call_x_int_val_dim_width_px, int prm_testVector_call_x_int_val_dim_height_px) {
    return int_vision_wrk_prepare_imageBuffer_x_bor_u8Ptr_px(
        prm_testVector_call_x_int_val_dim_width_px, prm_testVector_call_x_int_val_dim_height_px, 1);
}
uint8_t *stage_work(void) { return int_vision_wrk_own_u8_ptr_stat_work_px; }
void stage_smooth(void) { int_vision_wrk_denoise_image_x_x_void_x(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->image); }
void stage_filter(int prm_testVector_call_x_int_val_dim_radius_px, int prm_testVector_call_x_int_val_in_filterType_x) {
    int_vision_wrk_filter_localNeighborhood_x_x_void_x(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->image,
        prm_testVector_call_x_int_val_dim_radius_px,
        prm_testVector_call_x_int_val_in_filterType_x);
}
void stage_extract(unsigned prm_testVector_call_x_uint_val_off_horizontalCoordinate_px,
    unsigned prm_testVector_call_x_uint_val_off_verticalCoordinate_px,
    double prm_testVector_call_x_dbl_val_ratio_scale_x) {
    int_vision_wrk_extract_region_x_x_void_x(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->image,
        prm_testVector_call_x_uint_val_off_horizontalCoordinate_px,
        prm_testVector_call_x_uint_val_off_verticalCoordinate_px,
        prm_testVector_call_x_dbl_val_ratio_scale_x);
}
double *stage_matrix(void) { return int_vision_wrk_x_matrix_val_stat_projectionMatrix_x[0]; }
void stage_rectify(double prm_testVector_call_x_dbl_val_in_centerHorizontalCoordinate_mm,
    double prm_testVector_call_x_dbl_val_in_centerVerticalCoordinate_mm,
    double prm_testVector_call_x_dbl_val_rate_samplingDensity_pxPerMm) {
    int_vision_wrk_rectify_image_x_x_void_x(int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->image,
        prm_testVector_call_x_dbl_val_in_centerHorizontalCoordinate_mm,
        prm_testVector_call_x_dbl_val_in_centerVerticalCoordinate_mm,
        prm_testVector_call_x_dbl_val_rate_samplingDensity_pxPerMm);
}
