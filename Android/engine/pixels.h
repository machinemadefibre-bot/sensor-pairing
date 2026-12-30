#ifndef mac_pixel_any_x_x_x_flag_isHeaderIncluded_x
#define mac_pixel_any_x_x_x_flag_isHeaderIncluded_x

#include "binding.h"
#include <stdint.h>
#include <string.h>

#ifdef __wasm_simd128__
#include <wasm_simd128.h>

/* Separate the even and odd RGBA bytes into RB and GA pairs. Each
   weighted sum fits in one unsigned lane, including the rounding bias. */
static inline v128_t int_pixel_wrk_calculate_luminance8_x_x_v128T_x(const uint8_t *prm_pixel_wrk_bor_u8_ptrC_in_source_px) {
    v128_t loc_pixel_wrk_x_v128T_val_stat_firstPixelGroup_x=wasm_v128_load(prm_pixel_wrk_bor_u8_ptrC_in_source_px), loc_pixel_wrk_x_v128T_val_stat_secondPixelGroup_x=wasm_v128_load(prm_pixel_wrk_bor_u8_ptrC_in_source_px+16);
    v128_t loc_pixel_wrk_x_v128T_val_stat_redBluePair_x=wasm_i8x16_shuffle(loc_pixel_wrk_x_v128T_val_stat_firstPixelGroup_x,loc_pixel_wrk_x_v128T_val_stat_secondPixelGroup_x,0,2,4,6,8,10,12,14,16,18,20,22,24,26,28,30);
    v128_t loc_pixel_wrk_x_v128T_val_stat_greenAlphaPair_x=wasm_i8x16_shuffle(loc_pixel_wrk_x_v128T_val_stat_firstPixelGroup_x,loc_pixel_wrk_x_v128T_val_stat_secondPixelGroup_x,1,3,5,7,9,11,13,15,17,19,21,23,25,27,29,31);
    v128_t loc_pixel_wrk_x_v128T_val_mask_mask_x=wasm_i16x8_splat(255);
    v128_t loc_pixel_wrk_x_v128T_val_stat_red_x=wasm_i16x8_mul(wasm_v128_and(loc_pixel_wrk_x_v128T_val_stat_redBluePair_x,loc_pixel_wrk_x_v128T_val_mask_mask_x),wasm_i16x8_splat(77));
    v128_t loc_pixel_wrk_x_v128T_val_stat_green_x=wasm_i16x8_mul(wasm_v128_and(loc_pixel_wrk_x_v128T_val_stat_greenAlphaPair_x,loc_pixel_wrk_x_v128T_val_mask_mask_x),wasm_i16x8_splat(150));
    v128_t loc_pixel_wrk_x_v128T_val_stat_blue_x=wasm_i16x8_mul(wasm_u16x8_shr(loc_pixel_wrk_x_v128T_val_stat_redBluePair_x,8),wasm_i16x8_splat(29));
    return wasm_i16x8_add(wasm_i16x8_add(loc_pixel_wrk_x_v128T_val_stat_red_x,loc_pixel_wrk_x_v128T_val_stat_green_x),wasm_i16x8_add(loc_pixel_wrk_x_v128T_val_stat_blue_x,wasm_i16x8_splat(128)));
}

static inline v128_t int_pixel_wrk_calculate_binomialSum8_x_x_v128T_x(const uint8_t *prm_pixel_wrk_bor_u8_ptrC_in_pixel_px) {
    v128_t loc_pixel_wrk_x_v128T_val_stat_middle_x=wasm_u16x8_load8x8(prm_pixel_wrk_bor_u8_ptrC_in_pixel_px);
    v128_t loc_pixel_wrk_x_v128T_val_stat_neighborSum_x=wasm_i16x8_add(wasm_u16x8_load8x8(prm_pixel_wrk_bor_u8_ptrC_in_pixel_px-1),wasm_u16x8_load8x8(prm_pixel_wrk_bor_u8_ptrC_in_pixel_px+1));
    return wasm_i16x8_add(loc_pixel_wrk_x_v128T_val_stat_neighborSum_x,wasm_i16x8_add(loc_pixel_wrk_x_v128T_val_stat_middle_x,loc_pixel_wrk_x_v128T_val_stat_middle_x));
}
#endif

static inline void int_pixel_wrk_convert_colorToGrayscale_x_x_void_x(uint8_t *prm_pixel_wrk_bor_u8_ptr_out_destination_px,const uint8_t *prm_pixel_wrk_bor_u8_ptrC_in_source_px,unsigned prm_pixel_wrk_x_uint_val_cnt_pixelCount_elem) {
    unsigned loc_pixel_wrk_x_uint_val_idx_pixelIndex_elem=0;
#ifdef __wasm_simd128__
    for (;loc_pixel_wrk_x_uint_val_idx_pixelIndex_elem+16<=prm_pixel_wrk_x_uint_val_cnt_pixelCount_elem;loc_pixel_wrk_x_uint_val_idx_pixelIndex_elem+=16) {
        v128_t loc_pixel_wrk_x_v128T_val_stat_firstLuminance_x=int_pixel_wrk_calculate_luminance8_x_x_v128T_x(prm_pixel_wrk_bor_u8_ptrC_in_source_px+4*loc_pixel_wrk_x_uint_val_idx_pixelIndex_elem), loc_pixel_wrk_x_v128T_val_stat_secondLuminance_x=int_pixel_wrk_calculate_luminance8_x_x_v128T_x(prm_pixel_wrk_bor_u8_ptrC_in_source_px+4*loc_pixel_wrk_x_uint_val_idx_pixelIndex_elem+32);
        wasm_v128_store(prm_pixel_wrk_bor_u8_ptr_out_destination_px+loc_pixel_wrk_x_uint_val_idx_pixelIndex_elem,wasm_i8x16_shuffle(loc_pixel_wrk_x_v128T_val_stat_firstLuminance_x,loc_pixel_wrk_x_v128T_val_stat_secondLuminance_x,1,3,5,7,9,11,13,15,17,19,21,23,25,27,29,31));
    }
#endif
    for (;loc_pixel_wrk_x_uint_val_idx_pixelIndex_elem<prm_pixel_wrk_x_uint_val_cnt_pixelCount_elem;loc_pixel_wrk_x_uint_val_idx_pixelIndex_elem++) {
        const uint8_t *loc_pixel_wrk_bor_u8_ptrC_stat_sourcePixel_px=prm_pixel_wrk_bor_u8_ptrC_in_source_px+4*loc_pixel_wrk_x_uint_val_idx_pixelIndex_elem;
        prm_pixel_wrk_bor_u8_ptr_out_destination_px[loc_pixel_wrk_x_uint_val_idx_pixelIndex_elem]=(77*loc_pixel_wrk_bor_u8_ptrC_stat_sourcePixel_px[0]+150*loc_pixel_wrk_bor_u8_ptrC_stat_sourcePixel_px[1]+29*loc_pixel_wrk_bor_u8_ptrC_stat_sourcePixel_px[2]+128)>>8;
    }
}

/* Preserve the border. Compute both [1 2 1] passes before rounding. */
static inline void int_pixel_wrk_smooth_neighborhood3_x_x_void_x(uint8_t *prm_pixel_wrk_bor_u8_ptr_out_destination_px,const uint8_t *prm_pixel_wrk_bor_u8_ptrC_in_source_px,int prm_pixel_wrk_x_int_val_dim_width_px,int prm_pixel_wrk_x_int_val_dim_height_px) {
    memcpy(prm_pixel_wrk_bor_u8_ptr_out_destination_px,prm_pixel_wrk_bor_u8_ptrC_in_source_px,prm_pixel_wrk_x_int_val_dim_width_px);
    memcpy(prm_pixel_wrk_bor_u8_ptr_out_destination_px+(prm_pixel_wrk_x_int_val_dim_height_px-1)*prm_pixel_wrk_x_int_val_dim_width_px,prm_pixel_wrk_bor_u8_ptrC_in_source_px+(prm_pixel_wrk_x_int_val_dim_height_px-1)*prm_pixel_wrk_x_int_val_dim_width_px,prm_pixel_wrk_x_int_val_dim_width_px);
    for (int loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px=1;loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px<prm_pixel_wrk_x_int_val_dim_height_px-1;loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px++) {
        const uint8_t *loc_pixel_wrk_bor_u8_ptrC_in_sourceRow_px=prm_pixel_wrk_bor_u8_ptrC_in_source_px+loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px*prm_pixel_wrk_x_int_val_dim_width_px;
        uint8_t *loc_pixel_wrk_bor_u8_ptr_out_destinationRow_px=prm_pixel_wrk_bor_u8_ptr_out_destination_px+loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px*prm_pixel_wrk_x_int_val_dim_width_px;
        loc_pixel_wrk_bor_u8_ptr_out_destinationRow_px[0]=loc_pixel_wrk_bor_u8_ptrC_in_sourceRow_px[0]; loc_pixel_wrk_bor_u8_ptr_out_destinationRow_px[prm_pixel_wrk_x_int_val_dim_width_px-1]=loc_pixel_wrk_bor_u8_ptrC_in_sourceRow_px[prm_pixel_wrk_x_int_val_dim_width_px-1];
        int loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px=1;
#ifdef __wasm_simd128__
        for (;loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px+8<=prm_pixel_wrk_x_int_val_dim_width_px-1;loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px+=8) {
            const uint8_t *loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px=loc_pixel_wrk_bor_u8_ptrC_in_sourceRow_px+loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px;
            v128_t loc_pixel_wrk_x_v128T_val_stat_middle_x=int_pixel_wrk_calculate_binomialSum8_x_x_v128T_x(loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px);
            v128_t loc_pixel_wrk_x_v128T_val_stat_neighborSum_x=wasm_i16x8_add(int_pixel_wrk_calculate_binomialSum8_x_x_v128T_x(loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px-prm_pixel_wrk_x_int_val_dim_width_px),int_pixel_wrk_calculate_binomialSum8_x_x_v128T_x(loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px+prm_pixel_wrk_x_int_val_dim_width_px));
            v128_t loc_pixel_wrk_x_v128T_val_stat_sum_x=wasm_i16x8_add(loc_pixel_wrk_x_v128T_val_stat_neighborSum_x,wasm_i16x8_add(loc_pixel_wrk_x_v128T_val_stat_middle_x,loc_pixel_wrk_x_v128T_val_stat_middle_x));
            v128_t loc_pixel_wrk_x_v128T_val_stat_intensity_x=wasm_u16x8_shr(wasm_i16x8_add(loc_pixel_wrk_x_v128T_val_stat_sum_x,wasm_i16x8_splat(8)),4);
            wasm_v128_store64_lane(loc_pixel_wrk_bor_u8_ptr_out_destinationRow_px+loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px,wasm_u8x16_narrow_i16x8(loc_pixel_wrk_x_v128T_val_stat_intensity_x,loc_pixel_wrk_x_v128T_val_stat_intensity_x),0);
        }
#endif
        for (;loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px<prm_pixel_wrk_x_int_val_dim_width_px-1;loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px++) {
            const uint8_t *loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px=loc_pixel_wrk_bor_u8_ptrC_in_sourceRow_px+loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px;
            int loc_pixel_wrk_x_int_val_stat_above_x=loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px[-prm_pixel_wrk_x_int_val_dim_width_px-1]+2*loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px[-prm_pixel_wrk_x_int_val_dim_width_px]+loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px[-prm_pixel_wrk_x_int_val_dim_width_px+1];
            int loc_pixel_wrk_x_int_val_stat_currentRowSum_x=loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px[-1]+2*loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px[0]+loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px[1];
            int loc_pixel_wrk_x_int_val_stat_below_x=loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px[prm_pixel_wrk_x_int_val_dim_width_px-1]+2*loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px[prm_pixel_wrk_x_int_val_dim_width_px]+loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px[prm_pixel_wrk_x_int_val_dim_width_px+1];
            loc_pixel_wrk_bor_u8_ptr_out_destinationRow_px[loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px]=(loc_pixel_wrk_x_int_val_stat_above_x+2*loc_pixel_wrk_x_int_val_stat_currentRowSum_x+loc_pixel_wrk_x_int_val_stat_below_x+8)>>4;
        }
    }
}

enum tag_pixel_any_x_enumFilter_val_type_filter_x { file_pixel_any_x_int_val_cnst_original_x, file_pixel_any_x_int_val_cnst_local_x, file_pixel_any_x_int_val_cnst_filtered_x, file_pixel_any_x_int_val_cnst_lowContrast_x, file_pixel_any_x_int_val_cnst_sharpen_x, file_pixel_any_x_int_val_cnst_unbiased_x, file_hybrid_any_x_int_val_cnst_hybrid_x };

static inline uint8_t int_pixel_wrk_sharpen_pixel_x_x_u8_x(int prm_pixel_wrk_x_int_val_in_value_x,int prm_pixel_wrk_x_int_val_in_mean_x) {
    int loc_pixel_wrk_x_int_val_stat_level_x=3*prm_pixel_wrk_x_int_val_in_value_x-2*prm_pixel_wrk_x_int_val_in_mean_x;
    return loc_pixel_wrk_x_int_val_stat_level_x<0?0:loc_pixel_wrk_x_int_val_stat_level_x>255?255:(uint8_t)loc_pixel_wrk_x_int_val_stat_level_x;
}

/* Even before the outgoing row is removed, a column has at most
   (2 * 20 + 2) * 255 = 10710 units. Widen before summing a window. */
static inline void int_pixel_wrk_update_columnSum_x_x_void_x(uint16_t *prm_pixel_wrk_bor_u16_ptr_io_columnSum_x,const uint8_t *prm_pixel_wrk_bor_u8_ptrC_in_sourceRow_px,int prm_pixel_wrk_x_int_val_dim_width_px,int prm_pixel_wrk_x_int_val_flag_shouldAdd_x) {
    int loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px=0;
#ifdef __wasm_simd128__
    for (;loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px+8<=prm_pixel_wrk_x_int_val_dim_width_px;loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px+=8) {
        v128_t loc_pixel_wrk_x_v128T_val_stat_pixel_x=wasm_u16x8_load8x8(prm_pixel_wrk_bor_u8_ptrC_in_sourceRow_px+loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px);
        v128_t loc_pixel_wrk_x_v128T_val_stat_accumulator_x=wasm_v128_load(prm_pixel_wrk_bor_u16_ptr_io_columnSum_x+loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px);
        wasm_v128_store(prm_pixel_wrk_bor_u16_ptr_io_columnSum_x+loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px,prm_pixel_wrk_x_int_val_flag_shouldAdd_x?wasm_i16x8_add(loc_pixel_wrk_x_v128T_val_stat_accumulator_x,loc_pixel_wrk_x_v128T_val_stat_pixel_x):wasm_i16x8_sub(loc_pixel_wrk_x_v128T_val_stat_accumulator_x,loc_pixel_wrk_x_v128T_val_stat_pixel_x));
    }
#endif
    for (;loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px<prm_pixel_wrk_x_int_val_dim_width_px;loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px++) prm_pixel_wrk_bor_u16_ptr_io_columnSum_x[loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px]+=prm_pixel_wrk_x_int_val_flag_shouldAdd_x?prm_pixel_wrk_bor_u8_ptrC_in_sourceRow_px[loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px]:-prm_pixel_wrk_bor_u8_ptrC_in_sourceRow_px[loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px];
}

#ifdef __wasm_simd128__
/* Four successive window sums from the inclusive prefix of the deltas. */
static inline v128_t int_pixel_wrk_calculate_windowSum4_x_x_v128T_x(const uint16_t *prm_pixel_wrk_bor_u16_ptrC_in_enteringColumn_x,const uint16_t *prm_pixel_wrk_bor_u16_ptrC_in_leavingColumn_x,int prm_pixel_wrk_x_int_val_in_sum_x) {
    v128_t loc_pixel_wrk_x_v128T_val_stat_difference_x=wasm_i32x4_sub(wasm_u32x4_load16x4(prm_pixel_wrk_bor_u16_ptrC_in_enteringColumn_x),wasm_u32x4_load16x4(prm_pixel_wrk_bor_u16_ptrC_in_leavingColumn_x));
    v128_t loc_pixel_wrk_x_v128T_val_stat_zero_x=wasm_i32x4_splat(0);
    loc_pixel_wrk_x_v128T_val_stat_difference_x=wasm_i32x4_add(loc_pixel_wrk_x_v128T_val_stat_difference_x,wasm_i32x4_shuffle(loc_pixel_wrk_x_v128T_val_stat_zero_x,loc_pixel_wrk_x_v128T_val_stat_difference_x,3,4,5,6));
    loc_pixel_wrk_x_v128T_val_stat_difference_x=wasm_i32x4_add(loc_pixel_wrk_x_v128T_val_stat_difference_x,wasm_i32x4_shuffle(loc_pixel_wrk_x_v128T_val_stat_zero_x,loc_pixel_wrk_x_v128T_val_stat_difference_x,2,3,4,5));
    return wasm_i32x4_add(loc_pixel_wrk_x_v128T_val_stat_difference_x,wasm_i32x4_splat(prm_pixel_wrk_x_int_val_in_sum_x));
}

static inline void int_pixel_wrk_enhance_pixel4_x_x_void_x(uint8_t *prm_pixel_wrk_bor_u8_ptr_out_output_x,const uint8_t *prm_pixel_wrk_bor_u8_ptrC_in_source_px,v128_t prm_pixel_wrk_x_v128T_val_in_sumList_x,int prm_pixel_wrk_x_int_val_in_area_x,int prm_pixel_wrk_x_int_val_in_bias_x,int prm_pixel_wrk_x_int_val_in_shouldSharpen_x) {
    v128_t loc_pixel_wrk_x_v128T_val_stat_intensity_x=wasm_u32x4_extend_low_u16x8(wasm_u16x8_extend_low_u8x16(wasm_v128_load32_zero(prm_pixel_wrk_bor_u8_ptrC_in_source_px)));
    v128_t loc_pixel_wrk_x_v128T_val_stat_result_x;
    if (prm_pixel_wrk_x_int_val_in_shouldSharpen_x) {
        /* At most 41x41 taps. The numerator is an exact binary32 integer,
           and a noninteger quotient is at least 1/1681 from an integer. */
        v128_t loc_pixel_wrk_x_v128T_val_stat_numerator_x=wasm_i32x4_add(prm_pixel_wrk_x_v128T_val_in_sumList_x,wasm_i32x4_splat(prm_pixel_wrk_x_int_val_in_area_x/2));
        v128_t loc_pixel_wrk_x_v128T_val_stat_quotient_x=wasm_f32x4_div(wasm_f32x4_convert_i32x4(loc_pixel_wrk_x_v128T_val_stat_numerator_x),wasm_f32x4_splat((float)prm_pixel_wrk_x_int_val_in_area_x));
        v128_t loc_pixel_wrk_x_v128T_val_stat_mean_x=wasm_i32x4_trunc_sat_f32x4(loc_pixel_wrk_x_v128T_val_stat_quotient_x);
        loc_pixel_wrk_x_v128T_val_stat_result_x=wasm_i32x4_add(loc_pixel_wrk_x_v128T_val_stat_intensity_x,wasm_i32x4_shl(wasm_i32x4_sub(loc_pixel_wrk_x_v128T_val_stat_intensity_x,loc_pixel_wrk_x_v128T_val_stat_mean_x),1));
    } else {
        v128_t loc_pixel_wrk_x_v128T_val_stat_numerator_x=wasm_i32x4_add(loc_pixel_wrk_x_v128T_val_stat_intensity_x,wasm_i32x4_splat(prm_pixel_wrk_x_int_val_in_bias_x));
        loc_pixel_wrk_x_v128T_val_stat_result_x=wasm_i32x4_ge(wasm_i32x4_mul(loc_pixel_wrk_x_v128T_val_stat_numerator_x,wasm_i32x4_splat(prm_pixel_wrk_x_int_val_in_area_x)),prm_pixel_wrk_x_v128T_val_in_sumList_x);
        /* Comparison lanes are all ones or all zeros. */
        v128_t loc_pixel_wrk_x_v128T_val_stat_bitPattern_x=wasm_i8x16_shuffle(loc_pixel_wrk_x_v128T_val_stat_result_x,loc_pixel_wrk_x_v128T_val_stat_result_x,0,4,8,12,0,4,8,12,0,4,8,12,0,4,8,12);
        wasm_v128_store32_lane(prm_pixel_wrk_bor_u8_ptr_out_output_x,loc_pixel_wrk_x_v128T_val_stat_bitPattern_x,0);
        return;
    }
    v128_t loc_pixel_wrk_x_v128T_val_stat_halfWidthResult_x=wasm_i16x8_narrow_i32x4(loc_pixel_wrk_x_v128T_val_stat_result_x,loc_pixel_wrk_x_v128T_val_stat_result_x);
    wasm_v128_store32_lane(prm_pixel_wrk_bor_u8_ptr_out_output_x,wasm_u8x16_narrow_i16x8(loc_pixel_wrk_x_v128T_val_stat_halfWidthResult_x,loc_pixel_wrk_x_v128T_val_stat_halfWidthResult_x),0);
}
#endif

static inline void int_pixel_wrk_filter_window_x_x_void_x(uint8_t *prm_pixel_wrk_bor_u8_ptr_out_output_x,const uint8_t *prm_pixel_wrk_bor_u8_ptrC_in_source_px,int prm_pixel_wrk_x_int_val_dim_width_px,int prm_pixel_wrk_x_int_val_dim_height_px,int prm_pixel_wrk_x_int_val_dim_radius_px,enum tag_pixel_any_x_enumFilter_val_type_filter_x prm_pixel_wrk_x_enumFilter_val_in_kind_x) {
    const int loc_pixel_wrk_x_int_cnst_stat_bias_x=prm_pixel_wrk_x_enumFilter_val_in_kind_x==file_pixel_any_x_int_val_cnst_unbiased_x?0:prm_pixel_wrk_x_enumFilter_val_in_kind_x==file_pixel_any_x_int_val_cnst_lowContrast_x?2:8;
    uint16_t loc_pixel_wrk_own_u16_arr4096_stat_columnSum_x[file_binding_any_x_int_val_cnst_maximumSamplingSide_px]={0};
    for (int loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px=-prm_pixel_wrk_x_int_val_dim_radius_px;loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px<prm_pixel_wrk_x_int_val_dim_height_px;loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px++) {
        if (loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px+prm_pixel_wrk_x_int_val_dim_radius_px<prm_pixel_wrk_x_int_val_dim_height_px) int_pixel_wrk_update_columnSum_x_x_void_x(loc_pixel_wrk_own_u16_arr4096_stat_columnSum_x,prm_pixel_wrk_bor_u8_ptrC_in_source_px+(loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px+prm_pixel_wrk_x_int_val_dim_radius_px)*prm_pixel_wrk_x_int_val_dim_width_px,prm_pixel_wrk_x_int_val_dim_width_px,1);
        if (loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px>prm_pixel_wrk_x_int_val_dim_radius_px) int_pixel_wrk_update_columnSum_x_x_void_x(loc_pixel_wrk_own_u16_arr4096_stat_columnSum_x,prm_pixel_wrk_bor_u8_ptrC_in_source_px+(loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px-prm_pixel_wrk_x_int_val_dim_radius_px-1)*prm_pixel_wrk_x_int_val_dim_width_px,prm_pixel_wrk_x_int_val_dim_width_px,0);
        if (loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px<0) continue;
        int loc_pixel_wrk_x_int_val_dim_windowHeight_px=(loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px+prm_pixel_wrk_x_int_val_dim_radius_px<prm_pixel_wrk_x_int_val_dim_height_px?loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px+prm_pixel_wrk_x_int_val_dim_radius_px:prm_pixel_wrk_x_int_val_dim_height_px-1)-(loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px>prm_pixel_wrk_x_int_val_dim_radius_px?loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px-prm_pixel_wrk_x_int_val_dim_radius_px:0)+1, loc_pixel_wrk_x_int_val_stat_sum_x=0;
        for (int loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px=-prm_pixel_wrk_x_int_val_dim_radius_px;loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px<prm_pixel_wrk_x_int_val_dim_width_px;loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px++) {
#ifdef __wasm_simd128__
            if (loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px>prm_pixel_wrk_x_int_val_dim_radius_px && loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px+4<=prm_pixel_wrk_x_int_val_dim_width_px-prm_pixel_wrk_x_int_val_dim_radius_px) {
                v128_t loc_pixel_wrk_x_v128T_val_stat_windowSum_x=int_pixel_wrk_calculate_windowSum4_x_x_v128T_x(loc_pixel_wrk_own_u16_arr4096_stat_columnSum_x+loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px+prm_pixel_wrk_x_int_val_dim_radius_px,loc_pixel_wrk_own_u16_arr4096_stat_columnSum_x+loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px-prm_pixel_wrk_x_int_val_dim_radius_px-1,loc_pixel_wrk_x_int_val_stat_sum_x);
                int_pixel_wrk_enhance_pixel4_x_x_void_x(prm_pixel_wrk_bor_u8_ptr_out_output_x+loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px*prm_pixel_wrk_x_int_val_dim_width_px+loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px,prm_pixel_wrk_bor_u8_ptrC_in_source_px+loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px*prm_pixel_wrk_x_int_val_dim_width_px+loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px,loc_pixel_wrk_x_v128T_val_stat_windowSum_x,(2*prm_pixel_wrk_x_int_val_dim_radius_px+1)*loc_pixel_wrk_x_int_val_dim_windowHeight_px,loc_pixel_wrk_x_int_cnst_stat_bias_x,prm_pixel_wrk_x_enumFilter_val_in_kind_x==file_pixel_any_x_int_val_cnst_sharpen_x);
                loc_pixel_wrk_x_int_val_stat_sum_x=wasm_i32x4_extract_lane(loc_pixel_wrk_x_v128T_val_stat_windowSum_x,3);
                loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px+=3;
                continue;
            }
#endif
            if (loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px+prm_pixel_wrk_x_int_val_dim_radius_px<prm_pixel_wrk_x_int_val_dim_width_px) loc_pixel_wrk_x_int_val_stat_sum_x+=loc_pixel_wrk_own_u16_arr4096_stat_columnSum_x[loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px+prm_pixel_wrk_x_int_val_dim_radius_px];
            if (loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px>prm_pixel_wrk_x_int_val_dim_radius_px) loc_pixel_wrk_x_int_val_stat_sum_x-=loc_pixel_wrk_own_u16_arr4096_stat_columnSum_x[loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px-prm_pixel_wrk_x_int_val_dim_radius_px-1];
            if (loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px<0) continue;
            int loc_pixel_wrk_x_int_val_dim_windowWidth_px=(loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px+prm_pixel_wrk_x_int_val_dim_radius_px<prm_pixel_wrk_x_int_val_dim_width_px?loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px+prm_pixel_wrk_x_int_val_dim_radius_px:prm_pixel_wrk_x_int_val_dim_width_px-1)-(loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px>prm_pixel_wrk_x_int_val_dim_radius_px?loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px-prm_pixel_wrk_x_int_val_dim_radius_px:0)+1;
            int loc_pixel_wrk_x_int_val_stat_intensity_x=prm_pixel_wrk_bor_u8_ptrC_in_source_px[loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px*prm_pixel_wrk_x_int_val_dim_width_px+loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px], loc_pixel_wrk_x_int_val_stat_area_x=loc_pixel_wrk_x_int_val_dim_windowWidth_px*loc_pixel_wrk_x_int_val_dim_windowHeight_px;
            prm_pixel_wrk_bor_u8_ptr_out_output_x[loc_pixel_wrk_x_int_val_stat_verticalCoordinate_px*prm_pixel_wrk_x_int_val_dim_width_px+loc_pixel_wrk_x_int_val_stat_horizontalCoordinate_px]=prm_pixel_wrk_x_enumFilter_val_in_kind_x==file_pixel_any_x_int_val_cnst_sharpen_x ? int_pixel_wrk_sharpen_pixel_x_x_u8_x(loc_pixel_wrk_x_int_val_stat_intensity_x,(loc_pixel_wrk_x_int_val_stat_sum_x+loc_pixel_wrk_x_int_val_stat_area_x/2)/loc_pixel_wrk_x_int_val_stat_area_x) :
                (loc_pixel_wrk_x_int_val_stat_intensity_x+loc_pixel_wrk_x_int_cnst_stat_bias_x)*loc_pixel_wrk_x_int_val_stat_area_x < loc_pixel_wrk_x_int_val_stat_sum_x ? 0 : 255;
        }
    }
}

static inline uint8_t int_pixel_wrk_sample_grayscalePixel_x_x_u8_x(const uint8_t *prm_pixel_wrk_bor_u8_ptrC_in_source_px,unsigned prm_pixel_wrk_x_uint_val_dim_width_px,unsigned prm_pixel_wrk_x_uint_val_dim_height_px,double prm_pixel_wrk_x_dbl_val_in_horizontalCoordinate_px,double prm_pixel_wrk_x_dbl_val_in_verticalCoordinate_px) {
    if (!(prm_pixel_wrk_x_dbl_val_in_horizontalCoordinate_px>=0 && prm_pixel_wrk_x_dbl_val_in_horizontalCoordinate_px<prm_pixel_wrk_x_uint_val_dim_width_px-1 && prm_pixel_wrk_x_dbl_val_in_verticalCoordinate_px>=0 && prm_pixel_wrk_x_dbl_val_in_verticalCoordinate_px<prm_pixel_wrk_x_uint_val_dim_height_px-1)) return 255;
    unsigned loc_pixel_wrk_x_uint_val_idx_columnIndex_elem=(unsigned)prm_pixel_wrk_x_dbl_val_in_horizontalCoordinate_px, loc_pixel_wrk_x_uint_val_idx_rowIndex_elem=(unsigned)prm_pixel_wrk_x_dbl_val_in_verticalCoordinate_px;
    const uint8_t *loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px=prm_pixel_wrk_bor_u8_ptrC_in_source_px+loc_pixel_wrk_x_uint_val_idx_rowIndex_elem*prm_pixel_wrk_x_uint_val_dim_width_px+loc_pixel_wrk_x_uint_val_idx_columnIndex_elem;
    prm_pixel_wrk_x_dbl_val_in_horizontalCoordinate_px-=loc_pixel_wrk_x_uint_val_idx_columnIndex_elem; prm_pixel_wrk_x_dbl_val_in_verticalCoordinate_px-=loc_pixel_wrk_x_uint_val_idx_rowIndex_elem;
    double loc_pixel_wrk_x_dbl_val_stat_upperIntensity_x=loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px[0]+prm_pixel_wrk_x_dbl_val_in_horizontalCoordinate_px*(loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px[1]-loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px[0]), loc_pixel_wrk_x_dbl_val_stat_lowerIntensity_x=loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px[prm_pixel_wrk_x_uint_val_dim_width_px]+prm_pixel_wrk_x_dbl_val_in_horizontalCoordinate_px*(loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px[prm_pixel_wrk_x_uint_val_dim_width_px+1]-loc_pixel_wrk_bor_u8_ptrC_stat_pixel_px[prm_pixel_wrk_x_uint_val_dim_width_px]);
    return (uint8_t)(loc_pixel_wrk_x_dbl_val_stat_upperIntensity_x+prm_pixel_wrk_x_dbl_val_in_verticalCoordinate_px*(loc_pixel_wrk_x_dbl_val_stat_lowerIntensity_x-loc_pixel_wrk_x_dbl_val_stat_upperIntensity_x)+0.5);
}

#ifdef __wasm_simd128__
/* Each gather reads just the two horizontal neighbours, even at the
   last possible source column. Interpolate both points in binary64. */
static inline v128_t int_pixel_wrk_interpolate_pixel2_x_x_v128T_x(const uint8_t *prm_pixel_wrk_bor_u8_ptrC_in_firstPixel_x,const uint8_t *prm_pixel_wrk_bor_u8_ptrC_in_secondPixel_x,v128_t prm_pixel_wrk_x_v128T_val_in_horizontalCoordinate_px) {
    v128_t loc_pixel_wrk_x_v128T_val_stat_pairList_x=wasm_v128_load16_lane(prm_pixel_wrk_bor_u8_ptrC_in_firstPixel_x,wasm_i32x4_splat(0),0);
    loc_pixel_wrk_x_v128T_val_stat_pairList_x=wasm_v128_load16_lane(prm_pixel_wrk_bor_u8_ptrC_in_secondPixel_x,loc_pixel_wrk_x_v128T_val_stat_pairList_x,2);
    v128_t loc_pixel_wrk_x_v128T_val_stat_left_x=wasm_f64x2_convert_low_i32x4(wasm_v128_and(loc_pixel_wrk_x_v128T_val_stat_pairList_x,wasm_i32x4_splat(255)));
    v128_t loc_pixel_wrk_x_v128T_val_stat_right_x=wasm_f64x2_convert_low_i32x4(wasm_u32x4_shr(loc_pixel_wrk_x_v128T_val_stat_pairList_x,8));
    return wasm_f64x2_add(loc_pixel_wrk_x_v128T_val_stat_left_x,wasm_f64x2_mul(prm_pixel_wrk_x_v128T_val_in_horizontalCoordinate_px,wasm_f64x2_sub(loc_pixel_wrk_x_v128T_val_stat_right_x,loc_pixel_wrk_x_v128T_val_stat_left_x)));
}

/* For a nonnegative integer < 2^32, adding 2^52 leaves that integer
   exactly in the low word of the binary64 significand. */
static inline v128_t int_pixel_wrk_convert_integerBit_x_x_v128T_x(v128_t prm_pixel_wrk_x_v128T_val_in_integral_x) {
    return wasm_f64x2_add(prm_pixel_wrk_x_v128T_val_in_integral_x,wasm_f64x2_splat(0x1p52));
}

static inline v128_t int_pixel_wrk_blend_pixel2_x_x_v128T_x(const uint8_t *prm_pixel_wrk_bor_u8_ptrC_in_firstPixel_x,const uint8_t *prm_pixel_wrk_bor_u8_ptrC_in_secondPixel_x,unsigned prm_pixel_wrk_x_uint_val_dim_width_px,v128_t prm_pixel_wrk_x_v128T_val_in_horizontalCoordinate_px,v128_t prm_pixel_wrk_x_v128T_val_in_verticalCoordinate_px) {
    v128_t loc_pixel_wrk_x_v128T_val_stat_upperIntensity_x=int_pixel_wrk_interpolate_pixel2_x_x_v128T_x(prm_pixel_wrk_bor_u8_ptrC_in_firstPixel_x,prm_pixel_wrk_bor_u8_ptrC_in_secondPixel_x,prm_pixel_wrk_x_v128T_val_in_horizontalCoordinate_px), loc_pixel_wrk_x_v128T_val_stat_lowerIntensity_x=int_pixel_wrk_interpolate_pixel2_x_x_v128T_x(prm_pixel_wrk_bor_u8_ptrC_in_firstPixel_x+prm_pixel_wrk_x_uint_val_dim_width_px,prm_pixel_wrk_bor_u8_ptrC_in_secondPixel_x+prm_pixel_wrk_x_uint_val_dim_width_px,prm_pixel_wrk_x_v128T_val_in_horizontalCoordinate_px);
    v128_t loc_pixel_wrk_x_v128T_val_stat_blendValue_x=wasm_f64x2_add(loc_pixel_wrk_x_v128T_val_stat_upperIntensity_x,wasm_f64x2_mul(prm_pixel_wrk_x_v128T_val_in_verticalCoordinate_px,wasm_f64x2_sub(loc_pixel_wrk_x_v128T_val_stat_lowerIntensity_x,loc_pixel_wrk_x_v128T_val_stat_upperIntensity_x)));
    return int_pixel_wrk_convert_integerBit_x_x_v128T_x(wasm_f64x2_floor(wasm_f64x2_add(loc_pixel_wrk_x_v128T_val_stat_blendValue_x,wasm_f64x2_splat(0.5))));
}

static inline void int_pixel_wrk_sample_pixel2_x_x_void_x(uint8_t *prm_pixel_wrk_bor_u8_ptr_out_output_x,const uint8_t *prm_pixel_wrk_bor_u8_ptrC_in_source_px,unsigned prm_pixel_wrk_x_uint_val_dim_width_px,unsigned prm_pixel_wrk_x_uint_val_dim_height_px,v128_t prm_pixel_wrk_x_v128T_val_in_horizontalCoordinate_px,v128_t prm_pixel_wrk_x_v128T_val_in_verticalCoordinate_px) {
    v128_t loc_pixel_wrk_x_v128T_val_stat_zero_x=wasm_f64x2_splat(0);
    v128_t loc_pixel_wrk_x_v128T_val_stat_isHorizontalValid_x=wasm_v128_and(wasm_f64x2_ge(prm_pixel_wrk_x_v128T_val_in_horizontalCoordinate_px,loc_pixel_wrk_x_v128T_val_stat_zero_x),wasm_f64x2_lt(prm_pixel_wrk_x_v128T_val_in_horizontalCoordinate_px,wasm_f64x2_splat(prm_pixel_wrk_x_uint_val_dim_width_px-1)));
    v128_t loc_pixel_wrk_x_v128T_val_stat_isVerticalValid_x=wasm_v128_and(wasm_f64x2_ge(prm_pixel_wrk_x_v128T_val_in_verticalCoordinate_px,loc_pixel_wrk_x_v128T_val_stat_zero_x),wasm_f64x2_lt(prm_pixel_wrk_x_v128T_val_in_verticalCoordinate_px,wasm_f64x2_splat(prm_pixel_wrk_x_uint_val_dim_height_px-1)));
    v128_t loc_pixel_wrk_x_v128T_val_mask_valid_bit=wasm_v128_and(loc_pixel_wrk_x_v128T_val_stat_isHorizontalValid_x,loc_pixel_wrk_x_v128T_val_stat_isVerticalValid_x);
    if (!wasm_v128_any_true(loc_pixel_wrk_x_v128T_val_mask_valid_bit)) {
        prm_pixel_wrk_bor_u8_ptr_out_output_x[0]=prm_pixel_wrk_bor_u8_ptr_out_output_x[1]=255;
        return;
    }
    /* A valid lane guarantees at least 2x2 source pixels. Mask the
       other lane to (0,0) before loading and then whiten its result. */
    prm_pixel_wrk_x_v128T_val_in_horizontalCoordinate_px=wasm_v128_and(prm_pixel_wrk_x_v128T_val_in_horizontalCoordinate_px,loc_pixel_wrk_x_v128T_val_mask_valid_bit); prm_pixel_wrk_x_v128T_val_in_verticalCoordinate_px=wasm_v128_and(prm_pixel_wrk_x_v128T_val_in_verticalCoordinate_px,loc_pixel_wrk_x_v128T_val_mask_valid_bit);
    v128_t loc_pixel_wrk_x_v128T_val_idx_columnIndex_elem=wasm_f64x2_floor(prm_pixel_wrk_x_v128T_val_in_horizontalCoordinate_px), loc_pixel_wrk_x_v128T_val_idx_rowIndex_elem=wasm_f64x2_floor(prm_pixel_wrk_x_v128T_val_in_verticalCoordinate_px);
    v128_t loc_pixel_wrk_x_v128T_val_stat_offsetList_x=wasm_i32x4_add(int_pixel_wrk_convert_integerBit_x_x_v128T_x(loc_pixel_wrk_x_v128T_val_idx_columnIndex_elem),wasm_i32x4_mul(int_pixel_wrk_convert_integerBit_x_x_v128T_x(loc_pixel_wrk_x_v128T_val_idx_rowIndex_elem),wasm_i32x4_splat(prm_pixel_wrk_x_uint_val_dim_width_px)));
    const uint8_t *loc_pixel_wrk_bor_u8_ptrC_stat_firstPixel_x=prm_pixel_wrk_bor_u8_ptrC_in_source_px+wasm_i32x4_extract_lane(loc_pixel_wrk_x_v128T_val_stat_offsetList_x,0);
    const uint8_t *loc_pixel_wrk_bor_u8_ptrC_stat_secondPixel_x=prm_pixel_wrk_bor_u8_ptrC_in_source_px+wasm_i32x4_extract_lane(loc_pixel_wrk_x_v128T_val_stat_offsetList_x,2);
    prm_pixel_wrk_x_v128T_val_in_horizontalCoordinate_px=wasm_f64x2_sub(prm_pixel_wrk_x_v128T_val_in_horizontalCoordinate_px,loc_pixel_wrk_x_v128T_val_idx_columnIndex_elem); prm_pixel_wrk_x_v128T_val_in_verticalCoordinate_px=wasm_f64x2_sub(prm_pixel_wrk_x_v128T_val_in_verticalCoordinate_px,loc_pixel_wrk_x_v128T_val_idx_rowIndex_elem);
    v128_t loc_pixel_wrk_x_v128T_val_stat_result_x=wasm_v128_or(int_pixel_wrk_blend_pixel2_x_x_v128T_x(loc_pixel_wrk_bor_u8_ptrC_stat_firstPixel_x,loc_pixel_wrk_bor_u8_ptrC_stat_secondPixel_x,prm_pixel_wrk_x_uint_val_dim_width_px,prm_pixel_wrk_x_v128T_val_in_horizontalCoordinate_px,prm_pixel_wrk_x_v128T_val_in_verticalCoordinate_px),wasm_v128_not(loc_pixel_wrk_x_v128T_val_mask_valid_bit));
    prm_pixel_wrk_bor_u8_ptr_out_output_x[0]=wasm_u8x16_extract_lane(loc_pixel_wrk_x_v128T_val_stat_result_x,0);
    prm_pixel_wrk_bor_u8_ptr_out_output_x[1]=wasm_u8x16_extract_lane(loc_pixel_wrk_x_v128T_val_stat_result_x,8);
}

static inline v128_t int_pixel_wrk_apply_affineTransform2_x_x_v128T_x(const double *prm_pixel_wrk_bor_dbl_ptrC_in_coefficient_x,v128_t prm_pixel_wrk_x_v128T_val_in_horizontalCoordinate_mm,double prm_pixel_wrk_x_dbl_val_in_verticalCoordinate_mm) {
    v128_t loc_pixel_wrk_x_v128T_val_stat_horizontalProduct_x=wasm_f64x2_mul(prm_pixel_wrk_x_v128T_val_in_horizontalCoordinate_mm,wasm_f64x2_splat(prm_pixel_wrk_bor_dbl_ptrC_in_coefficient_x[0]));
    return wasm_f64x2_add(wasm_f64x2_add(loc_pixel_wrk_x_v128T_val_stat_horizontalProduct_x,wasm_f64x2_splat(prm_pixel_wrk_x_dbl_val_in_verticalCoordinate_mm*prm_pixel_wrk_bor_dbl_ptrC_in_coefficient_x[1])),wasm_f64x2_splat(prm_pixel_wrk_bor_dbl_ptrC_in_coefficient_x[2]));
}
#endif

#endif
