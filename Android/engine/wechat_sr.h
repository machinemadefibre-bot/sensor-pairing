#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "convolution.h"
#include "wechat_sr_weights.h"

/* The model uses a 0.05 negative slope after each learned spatial or
   channel projection except the final residual reconstruction. */
static inline float int_weChatSuperResolution_any_activate_feature_x_x_flt_x(float prm_weChatSuperResolution_call_x_flt_val_in_activation_x) {
    return prm_weChatSuperResolution_call_x_flt_val_in_activation_x < 0.0f ? prm_weChatSuperResolution_call_x_flt_val_in_activation_x * 0.05f : prm_weChatSuperResolution_call_x_flt_val_in_activation_x;
}

#if defined(__wasm_simd128__)
static inline void int_weChatSuperResolution_any_project_channel_x_x_void_x(
    const float *prm_convolution_call_bor_flt_ptrC_in_feature_x, int prm_convolution_call_x_int_val_cnt_inputChannel_elem,
    float *restrict prm_convolution_call_bor_flt_rPtr_out_feature_x, int prm_convolution_call_x_int_val_cnt_outputChannel_elem,
    const float *prm_convolution_call_bor_flt_ptrC_in_weight_x, const float *prm_convolution_call_bor_flt_ptrC_in_bias_x) {
    if (prm_convolution_call_x_int_val_cnt_outputChannel_elem == 8) {
        int_convolution_any_project_tile_x_x_void_x(
            prm_convolution_call_bor_flt_ptrC_in_feature_x, prm_convolution_call_x_int_val_cnt_inputChannel_elem,
            prm_convolution_call_bor_flt_rPtr_out_feature_x, prm_convolution_call_x_int_val_cnt_outputChannel_elem,
            prm_convolution_call_bor_flt_ptrC_in_weight_x, prm_convolution_call_bor_flt_ptrC_in_bias_x, 2);
        return;
    }
    for (int loc_convolution_call_x_int_val_idx_outputChannel_elem = 0; loc_convolution_call_x_int_val_idx_outputChannel_elem < prm_convolution_call_x_int_val_cnt_outputChannel_elem; loc_convolution_call_x_int_val_idx_outputChannel_elem += 16)
        int_convolution_any_project_tile_x_x_void_x(
            prm_convolution_call_bor_flt_ptrC_in_feature_x, prm_convolution_call_x_int_val_cnt_inputChannel_elem,
            prm_convolution_call_bor_flt_rPtr_out_feature_x + loc_convolution_call_x_int_val_idx_outputChannel_elem, prm_convolution_call_x_int_val_cnt_outputChannel_elem,
            prm_convolution_call_bor_flt_ptrC_in_weight_x + loc_convolution_call_x_int_val_idx_outputChannel_elem,
            prm_convolution_call_bor_flt_ptrC_in_bias_x + loc_convolution_call_x_int_val_idx_outputChannel_elem, 4);
}
#endif

/* Input-major weights make all output lanes independent. */
static inline void int_weChatSuperResolution_any_project_feature_x_x_void_x(
    const float *prm_weChatSuperResolution_call_bor_flt_ptrC_in_feature_x, int prm_weChatSuperResolution_call_x_int_val_cnt_inputChannel_elem,
    float *restrict prm_weChatSuperResolution_call_bor_flt_rPtr_out_feature_x, int prm_weChatSuperResolution_call_x_int_val_cnt_outputChannel_elem,
    const float *prm_weChatSuperResolution_call_bor_flt_ptrC_in_weight_x, const float *prm_weChatSuperResolution_call_bor_flt_ptrC_in_bias_x) {
#if defined(__wasm_simd128__)
    int_weChatSuperResolution_any_project_channel_x_x_void_x(
        prm_weChatSuperResolution_call_bor_flt_ptrC_in_feature_x,
        prm_weChatSuperResolution_call_x_int_val_cnt_inputChannel_elem,
        prm_weChatSuperResolution_call_bor_flt_rPtr_out_feature_x,
        prm_weChatSuperResolution_call_x_int_val_cnt_outputChannel_elem,
        prm_weChatSuperResolution_call_bor_flt_ptrC_in_weight_x,
        prm_weChatSuperResolution_call_bor_flt_ptrC_in_bias_x);
#else
    memcpy(prm_weChatSuperResolution_call_bor_flt_rPtr_out_feature_x, prm_weChatSuperResolution_call_bor_flt_ptrC_in_bias_x, sizeof(float) * prm_weChatSuperResolution_call_x_int_val_cnt_outputChannel_elem);
    for (int loc_weChatSuperResolution_call_x_int_val_idx_inputChannel_elem = 0; loc_weChatSuperResolution_call_x_int_val_idx_inputChannel_elem < prm_weChatSuperResolution_call_x_int_val_cnt_inputChannel_elem; ++loc_weChatSuperResolution_call_x_int_val_idx_inputChannel_elem) {
        for (int loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem = 0; loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem < prm_weChatSuperResolution_call_x_int_val_cnt_outputChannel_elem; ++loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem)
            prm_weChatSuperResolution_call_bor_flt_rPtr_out_feature_x[loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem] += prm_weChatSuperResolution_call_bor_flt_ptrC_in_feature_x[loc_weChatSuperResolution_call_x_int_val_idx_inputChannel_elem] * prm_weChatSuperResolution_call_bor_flt_ptrC_in_weight_x[loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem];
        prm_weChatSuperResolution_call_bor_flt_ptrC_in_weight_x += prm_weChatSuperResolution_call_x_int_val_cnt_outputChannel_elem;
    }
#endif
    for (int loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem = 0; loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem < prm_weChatSuperResolution_call_x_int_val_cnt_outputChannel_elem; ++loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem)
        prm_weChatSuperResolution_call_bor_flt_rPtr_out_feature_x[loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem] = int_weChatSuperResolution_any_activate_feature_x_x_flt_x(prm_weChatSuperResolution_call_bor_flt_rPtr_out_feature_x[loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem]);
}

struct tag_weChatSuperResolution_any_x_recFeature_val_type_feature_x {
    float fld_weChatSuperResolution_call_own_flt_arr96_stat_concatenation_x[96];
    float fld_weChatSuperResolution_call_own_flt_arr2Arr8_stat_reduction_x[2][8];
    float fld_weChatSuperResolution_call_own_flt_arr32_stat_projection_x[32];
};

/* Each dense block appends 32 planes to the running concatenation. */
static inline void int_weChatSuperResolution_any_expand_feature_x_x_void_x(
    struct tag_weChatSuperResolution_any_x_recFeature_val_type_feature_x *prm_weChatSuperResolution_call_bor_recFeature_ptr_io_feature_x,
    const struct tag_weChatSuperResolution_any_x_recFeature_val_type_feature_x *prm_weChatSuperResolution_call_bor_recFeature_ptrC_in_upperRow_x,
    const struct tag_weChatSuperResolution_any_x_recFeature_val_type_feature_x *prm_weChatSuperResolution_call_bor_recFeature_ptrC_in_lowerRow_x,
    int prm_weChatSuperResolution_call_x_int_val_idx_block_elem,
    const float *prm_weChatSuperResolution_call_bor_flt_ptrC_in_weight_x, const float *prm_weChatSuperResolution_call_bor_flt_ptrC_in_bias_x,
    const float *prm_weChatSuperResolution_call_bor_flt_ptrC_in_expansionWeight_x, const float *prm_weChatSuperResolution_call_bor_flt_ptrC_in_expansionBias_x) {
    float loc_weChatSuperResolution_call_own_flt_arr8_stat_response_x[8];
    memcpy(loc_weChatSuperResolution_call_own_flt_arr8_stat_response_x, prm_weChatSuperResolution_call_bor_flt_ptrC_in_bias_x, sizeof loc_weChatSuperResolution_call_own_flt_arr8_stat_response_x);
    for (int loc_weChatSuperResolution_call_x_int_val_idx_kernelRow_elem = 0; loc_weChatSuperResolution_call_x_int_val_idx_kernelRow_elem < 3; ++loc_weChatSuperResolution_call_x_int_val_idx_kernelRow_elem) {
        const struct tag_weChatSuperResolution_any_x_recFeature_val_type_feature_x *loc_weChatSuperResolution_call_bor_recFeature_ptrC_in_row_x =
            loc_weChatSuperResolution_call_x_int_val_idx_kernelRow_elem == 0 ? prm_weChatSuperResolution_call_bor_recFeature_ptrC_in_upperRow_x : (loc_weChatSuperResolution_call_x_int_val_idx_kernelRow_elem == 1 ? prm_weChatSuperResolution_call_bor_recFeature_ptr_io_feature_x : prm_weChatSuperResolution_call_bor_recFeature_ptrC_in_lowerRow_x);
        for (int loc_weChatSuperResolution_call_x_int_val_idx_kernelColumn_elem = -1; loc_weChatSuperResolution_call_x_int_val_idx_kernelColumn_elem <= 1; ++loc_weChatSuperResolution_call_x_int_val_idx_kernelColumn_elem) {
            const float *loc_weChatSuperResolution_call_bor_flt_ptrC_in_kernel_x = loc_weChatSuperResolution_call_bor_recFeature_ptrC_in_row_x[loc_weChatSuperResolution_call_x_int_val_idx_kernelColumn_elem].fld_weChatSuperResolution_call_own_flt_arr2Arr8_stat_reduction_x[prm_weChatSuperResolution_call_x_int_val_idx_block_elem];
#if defined(__wasm_simd128__)
            int_convolution_any_update_depthwiseResponse_inPl_x_void_x(
                loc_weChatSuperResolution_call_bor_flt_ptrC_in_kernel_x,
                prm_weChatSuperResolution_call_bor_flt_ptrC_in_weight_x,
                loc_weChatSuperResolution_call_own_flt_arr8_stat_response_x,
                8);
#else
            for (int loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem = 0; loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem < 8; ++loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem)
                loc_weChatSuperResolution_call_own_flt_arr8_stat_response_x[loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem] += loc_weChatSuperResolution_call_bor_flt_ptrC_in_kernel_x[loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem] * prm_weChatSuperResolution_call_bor_flt_ptrC_in_weight_x[loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem];
#endif
            prm_weChatSuperResolution_call_bor_flt_ptrC_in_weight_x += 8;
        }
    }
    for (int loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem = 0; loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem < 8; ++loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem)
        loc_weChatSuperResolution_call_own_flt_arr8_stat_response_x[loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem] = int_weChatSuperResolution_any_activate_feature_x_x_flt_x(loc_weChatSuperResolution_call_own_flt_arr8_stat_response_x[loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem]);
    int_weChatSuperResolution_any_project_feature_x_x_void_x(loc_weChatSuperResolution_call_own_flt_arr8_stat_response_x, 8,
        prm_weChatSuperResolution_call_bor_recFeature_ptr_io_feature_x->fld_weChatSuperResolution_call_own_flt_arr96_stat_concatenation_x + 32 * (1 + prm_weChatSuperResolution_call_x_int_val_idx_block_elem), 32,
        prm_weChatSuperResolution_call_bor_flt_ptrC_in_expansionWeight_x, prm_weChatSuperResolution_call_bor_flt_ptrC_in_expansionBias_x);
}

/* The caller supplies positive W,H with W*H < 160*160, as in WeChat's
   small-patch branch. Borrow two separate packed grayscale arrays of
   W*H and (2W-1)*(2H-1) bytes. Return zero on allocation failure, leaving
   the destination untouched. Four rows include an immutable zero halo. */
static int int_weChatSuperResolution_any_enhance_image_x_x_int_x(
    const uint8_t *prm_weChatSuperResolution_call_bor_u8_ptrC_in_grayscale_byte, int prm_weChatSuperResolution_call_x_int_val_len_width_px, int prm_weChatSuperResolution_call_x_int_val_len_height_px,
    uint8_t *prm_weChatSuperResolution_call_bor_u8_ptr_out_grayscale_byte) {
    const int loc_weChatSuperResolution_call_x_int_cnst_len_stride_px = prm_weChatSuperResolution_call_x_int_val_len_width_px + 2;
    struct tag_weChatSuperResolution_any_x_recFeature_val_type_feature_x *loc_weChatSuperResolution_call_own_recFeature_ptr_stat_buffer_x = calloc(4 * loc_weChatSuperResolution_call_x_int_cnst_len_stride_px, sizeof *loc_weChatSuperResolution_call_own_recFeature_ptr_stat_buffer_x);
    if (!loc_weChatSuperResolution_call_own_recFeature_ptr_stat_buffer_x) return 0;
    struct tag_weChatSuperResolution_any_x_recFeature_val_type_feature_x *loc_weChatSuperResolution_call_bor_recFeature_ptr_in_zeroRow_x = loc_weChatSuperResolution_call_own_recFeature_ptr_stat_buffer_x + 3 * loc_weChatSuperResolution_call_x_int_cnst_len_stride_px + 1;

    /* Pipeline one initial convolution, two spatial blocks and one
       residual output. Each block lags the preceding one by one row. */
    for (int loc_weChatSuperResolution_call_x_int_val_idx_scanRow_px = 0; loc_weChatSuperResolution_call_x_int_val_idx_scanRow_px < prm_weChatSuperResolution_call_x_int_val_len_height_px + 2; ++loc_weChatSuperResolution_call_x_int_val_idx_scanRow_px) {
        struct tag_weChatSuperResolution_any_x_recFeature_val_type_feature_x *loc_weChatSuperResolution_call_bor_recFeature_ptr_io_oldestRow_x = loc_weChatSuperResolution_call_own_recFeature_ptr_stat_buffer_x + (loc_weChatSuperResolution_call_x_int_val_idx_scanRow_px % 3) * loc_weChatSuperResolution_call_x_int_cnst_len_stride_px + 1;
        struct tag_weChatSuperResolution_any_x_recFeature_val_type_feature_x *loc_weChatSuperResolution_call_bor_recFeature_ptr_io_currentRow_x = loc_weChatSuperResolution_call_x_int_val_idx_scanRow_px < prm_weChatSuperResolution_call_x_int_val_len_height_px ? loc_weChatSuperResolution_call_bor_recFeature_ptr_io_oldestRow_x : loc_weChatSuperResolution_call_bor_recFeature_ptr_in_zeroRow_x;
        struct tag_weChatSuperResolution_any_x_recFeature_val_type_feature_x *loc_weChatSuperResolution_call_bor_recFeature_ptr_io_previousRow_x =
            loc_weChatSuperResolution_call_x_int_val_idx_scanRow_px > 0 && loc_weChatSuperResolution_call_x_int_val_idx_scanRow_px <= prm_weChatSuperResolution_call_x_int_val_len_height_px ?
            loc_weChatSuperResolution_call_own_recFeature_ptr_stat_buffer_x + ((loc_weChatSuperResolution_call_x_int_val_idx_scanRow_px + 2) % 3) * loc_weChatSuperResolution_call_x_int_cnst_len_stride_px + 1 : loc_weChatSuperResolution_call_bor_recFeature_ptr_in_zeroRow_x;
        struct tag_weChatSuperResolution_any_x_recFeature_val_type_feature_x *loc_weChatSuperResolution_call_bor_recFeature_ptr_io_earlierRow_x =
            loc_weChatSuperResolution_call_x_int_val_idx_scanRow_px >= 2 ? loc_weChatSuperResolution_call_own_recFeature_ptr_stat_buffer_x + ((loc_weChatSuperResolution_call_x_int_val_idx_scanRow_px + 1) % 3) * loc_weChatSuperResolution_call_x_int_cnst_len_stride_px + 1 : loc_weChatSuperResolution_call_bor_recFeature_ptr_in_zeroRow_x;

        if (loc_weChatSuperResolution_call_x_int_val_idx_scanRow_px < prm_weChatSuperResolution_call_x_int_val_len_height_px) {
            for (int loc_weChatSuperResolution_call_x_int_val_idx_column_px = 0; loc_weChatSuperResolution_call_x_int_val_idx_column_px < prm_weChatSuperResolution_call_x_int_val_len_width_px; ++loc_weChatSuperResolution_call_x_int_val_idx_column_px) {
                float loc_weChatSuperResolution_call_own_flt_arr9_stat_neighborhood_x[9] = {0};
                for (int loc_weChatSuperResolution_call_x_int_val_idx_kernelRow_elem = 0; loc_weChatSuperResolution_call_x_int_val_idx_kernelRow_elem < 3; ++loc_weChatSuperResolution_call_x_int_val_idx_kernelRow_elem) {
                    const int loc_weChatSuperResolution_call_x_int_cnst_idx_inputRow_px = loc_weChatSuperResolution_call_x_int_val_idx_scanRow_px + loc_weChatSuperResolution_call_x_int_val_idx_kernelRow_elem - 1;
                    if ((unsigned)loc_weChatSuperResolution_call_x_int_cnst_idx_inputRow_px >= (unsigned)prm_weChatSuperResolution_call_x_int_val_len_height_px) continue;
                    for (int loc_weChatSuperResolution_call_x_int_val_idx_kernelColumn_elem = 0; loc_weChatSuperResolution_call_x_int_val_idx_kernelColumn_elem < 3; ++loc_weChatSuperResolution_call_x_int_val_idx_kernelColumn_elem) {
                        const int loc_weChatSuperResolution_call_x_int_cnst_idx_inputColumn_px = loc_weChatSuperResolution_call_x_int_val_idx_column_px + loc_weChatSuperResolution_call_x_int_val_idx_kernelColumn_elem - 1;
                        if ((unsigned)loc_weChatSuperResolution_call_x_int_cnst_idx_inputColumn_px < (unsigned)prm_weChatSuperResolution_call_x_int_val_len_width_px)
                            loc_weChatSuperResolution_call_own_flt_arr9_stat_neighborhood_x[3 * loc_weChatSuperResolution_call_x_int_val_idx_kernelRow_elem + loc_weChatSuperResolution_call_x_int_val_idx_kernelColumn_elem] =
                                prm_weChatSuperResolution_call_bor_u8_ptrC_in_grayscale_byte[loc_weChatSuperResolution_call_x_int_cnst_idx_inputRow_px * prm_weChatSuperResolution_call_x_int_val_len_width_px + loc_weChatSuperResolution_call_x_int_cnst_idx_inputColumn_px] * (1.0f / 255.0f);
                    }
                }
                int_weChatSuperResolution_any_project_feature_x_x_void_x(loc_weChatSuperResolution_call_own_flt_arr9_stat_neighborhood_x, 9,
                    loc_weChatSuperResolution_call_bor_recFeature_ptr_io_currentRow_x[loc_weChatSuperResolution_call_x_int_val_idx_column_px].fld_weChatSuperResolution_call_own_flt_arr96_stat_concatenation_x, 32,
                    internal_wechatSuperResolution_anyThread_owned_float_array288Const_input_initialWeight_x,
                    internal_wechatSuperResolution_anyThread_owned_float_array32Const_input_initialBias_x);
                int_weChatSuperResolution_any_project_feature_x_x_void_x(
                    loc_weChatSuperResolution_call_bor_recFeature_ptr_io_currentRow_x[loc_weChatSuperResolution_call_x_int_val_idx_column_px].fld_weChatSuperResolution_call_own_flt_arr96_stat_concatenation_x, 32,
                    loc_weChatSuperResolution_call_bor_recFeature_ptr_io_currentRow_x[loc_weChatSuperResolution_call_x_int_val_idx_column_px].fld_weChatSuperResolution_call_own_flt_arr2Arr8_stat_reduction_x[0], 8,
                    internal_wechatSuperResolution_anyThread_owned_float_array256Const_input_firstReductionWeight_x,
                    internal_wechatSuperResolution_anyThread_owned_float_array8Const_input_firstReductionBias_x);
            }
        }

        if (loc_weChatSuperResolution_call_x_int_val_idx_scanRow_px > 0 && loc_weChatSuperResolution_call_x_int_val_idx_scanRow_px <= prm_weChatSuperResolution_call_x_int_val_len_height_px) {
            for (int loc_weChatSuperResolution_call_x_int_val_idx_column_px = 0; loc_weChatSuperResolution_call_x_int_val_idx_column_px < prm_weChatSuperResolution_call_x_int_val_len_width_px; ++loc_weChatSuperResolution_call_x_int_val_idx_column_px) {
                int_weChatSuperResolution_any_expand_feature_x_x_void_x(
                    loc_weChatSuperResolution_call_bor_recFeature_ptr_io_previousRow_x + loc_weChatSuperResolution_call_x_int_val_idx_column_px, loc_weChatSuperResolution_call_bor_recFeature_ptr_io_earlierRow_x + loc_weChatSuperResolution_call_x_int_val_idx_column_px, loc_weChatSuperResolution_call_bor_recFeature_ptr_io_currentRow_x + loc_weChatSuperResolution_call_x_int_val_idx_column_px, 0,
                    internal_wechatSuperResolution_anyThread_owned_float_array72Const_input_firstSpatialWeight_x,
                    internal_wechatSuperResolution_anyThread_owned_float_array8Const_input_firstSpatialBias_x,
                    internal_wechatSuperResolution_anyThread_owned_float_array256Const_input_firstExpansionWeight_x,
                    internal_wechatSuperResolution_anyThread_owned_float_array32Const_input_firstExpansionBias_x);
                int_weChatSuperResolution_any_project_feature_x_x_void_x(
                    loc_weChatSuperResolution_call_bor_recFeature_ptr_io_previousRow_x[loc_weChatSuperResolution_call_x_int_val_idx_column_px].fld_weChatSuperResolution_call_own_flt_arr96_stat_concatenation_x, 64,
                    loc_weChatSuperResolution_call_bor_recFeature_ptr_io_previousRow_x[loc_weChatSuperResolution_call_x_int_val_idx_column_px].fld_weChatSuperResolution_call_own_flt_arr2Arr8_stat_reduction_x[1], 8,
                    internal_wechatSuperResolution_anyThread_owned_float_array512Const_input_secondReductionWeight_x,
                    internal_wechatSuperResolution_anyThread_owned_float_array8Const_input_secondReductionBias_x);
            }
        }

        if (loc_weChatSuperResolution_call_x_int_val_idx_scanRow_px < 2) continue;
        for (int loc_weChatSuperResolution_call_x_int_val_idx_column_px = 0; loc_weChatSuperResolution_call_x_int_val_idx_column_px < prm_weChatSuperResolution_call_x_int_val_len_width_px; ++loc_weChatSuperResolution_call_x_int_val_idx_column_px) {
            int_weChatSuperResolution_any_expand_feature_x_x_void_x(
                loc_weChatSuperResolution_call_bor_recFeature_ptr_io_earlierRow_x + loc_weChatSuperResolution_call_x_int_val_idx_column_px,
                (loc_weChatSuperResolution_call_x_int_val_idx_scanRow_px == 2 ? loc_weChatSuperResolution_call_bor_recFeature_ptr_in_zeroRow_x : loc_weChatSuperResolution_call_bor_recFeature_ptr_io_oldestRow_x) + loc_weChatSuperResolution_call_x_int_val_idx_column_px,
                loc_weChatSuperResolution_call_bor_recFeature_ptr_io_previousRow_x + loc_weChatSuperResolution_call_x_int_val_idx_column_px, 1,
                internal_wechatSuperResolution_anyThread_owned_float_array72Const_input_secondSpatialWeight_x,
                internal_wechatSuperResolution_anyThread_owned_float_array8Const_input_secondSpatialBias_x,
                internal_wechatSuperResolution_anyThread_owned_float_array256Const_input_secondExpansionWeight_x,
                internal_wechatSuperResolution_anyThread_owned_float_array32Const_input_secondExpansionBias_x);
            int_weChatSuperResolution_any_project_feature_x_x_void_x(
                loc_weChatSuperResolution_call_bor_recFeature_ptr_io_earlierRow_x[loc_weChatSuperResolution_call_x_int_val_idx_column_px].fld_weChatSuperResolution_call_own_flt_arr96_stat_concatenation_x, 96,
                loc_weChatSuperResolution_call_bor_recFeature_ptr_io_earlierRow_x[loc_weChatSuperResolution_call_x_int_val_idx_column_px].fld_weChatSuperResolution_call_own_flt_arr32_stat_projection_x, 32,
                internal_wechatSuperResolution_anyThread_owned_float_array3072Const_input_projectionWeight_x,
                internal_wechatSuperResolution_anyThread_owned_float_array32Const_input_projectionBias_x);
        }

        /* Transposed 3x3, stride 2, padding 1. Only taps of matching
           parity contribute. The second branch is cropped top-left
           nearest-neighbor replication of the original input. */
        const int loc_weChatSuperResolution_call_x_int_cnst_idx_row_px = loc_weChatSuperResolution_call_x_int_val_idx_scanRow_px - 2;
        for (int loc_weChatSuperResolution_call_x_int_val_idx_outputRow_px = 2 * loc_weChatSuperResolution_call_x_int_cnst_idx_row_px - (loc_weChatSuperResolution_call_x_int_cnst_idx_row_px != 0); loc_weChatSuperResolution_call_x_int_val_idx_outputRow_px <= 2 * loc_weChatSuperResolution_call_x_int_cnst_idx_row_px; ++loc_weChatSuperResolution_call_x_int_val_idx_outputRow_px) {
            for (int loc_weChatSuperResolution_call_x_int_val_idx_outputColumn_px = 0; loc_weChatSuperResolution_call_x_int_val_idx_outputColumn_px < 2 * prm_weChatSuperResolution_call_x_int_val_len_width_px - 1; ++loc_weChatSuperResolution_call_x_int_val_idx_outputColumn_px) {
                float loc_weChatSuperResolution_call_own_flt_arr32_stat_upsampling_x[32];
                memcpy(loc_weChatSuperResolution_call_own_flt_arr32_stat_upsampling_x, internal_wechatSuperResolution_anyThread_owned_float_array32Const_input_upsamplingBias_x, sizeof loc_weChatSuperResolution_call_own_flt_arr32_stat_upsampling_x);
                for (int loc_weChatSuperResolution_call_x_int_val_idx_kernelRow_elem = 1 - (loc_weChatSuperResolution_call_x_int_val_idx_outputRow_px & 1); loc_weChatSuperResolution_call_x_int_val_idx_kernelRow_elem <= 2; loc_weChatSuperResolution_call_x_int_val_idx_kernelRow_elem += 2) {
                    const struct tag_weChatSuperResolution_any_x_recFeature_val_type_feature_x *loc_weChatSuperResolution_call_bor_recFeature_ptrC_in_row_x =
                        loc_weChatSuperResolution_call_x_int_val_idx_kernelRow_elem == 2 ? loc_weChatSuperResolution_call_bor_recFeature_ptr_io_oldestRow_x : loc_weChatSuperResolution_call_bor_recFeature_ptr_io_earlierRow_x;
                    for (int loc_weChatSuperResolution_call_x_int_val_idx_kernelColumn_elem = 1 - (loc_weChatSuperResolution_call_x_int_val_idx_outputColumn_px & 1); loc_weChatSuperResolution_call_x_int_val_idx_kernelColumn_elem <= 2; loc_weChatSuperResolution_call_x_int_val_idx_kernelColumn_elem += 2) {
                        const float *loc_weChatSuperResolution_call_bor_flt_ptrC_in_projection_x =
                            loc_weChatSuperResolution_call_bor_recFeature_ptrC_in_row_x[(loc_weChatSuperResolution_call_x_int_val_idx_outputColumn_px + 1 - loc_weChatSuperResolution_call_x_int_val_idx_kernelColumn_elem) / 2].fld_weChatSuperResolution_call_own_flt_arr32_stat_projection_x;
                        const float *loc_weChatSuperResolution_call_bor_flt_ptrC_in_upsamplingWeight_x =
                            internal_wechatSuperResolution_anyThread_owned_float_array288Const_input_upsamplingWeight_x + (3 * loc_weChatSuperResolution_call_x_int_val_idx_kernelRow_elem + loc_weChatSuperResolution_call_x_int_val_idx_kernelColumn_elem) * 32;
#if defined(__wasm_simd128__)
                        int_convolution_any_update_depthwiseResponse_inPl_x_void_x(
                            loc_weChatSuperResolution_call_bor_flt_ptrC_in_projection_x,
                            loc_weChatSuperResolution_call_bor_flt_ptrC_in_upsamplingWeight_x,
                            loc_weChatSuperResolution_call_own_flt_arr32_stat_upsampling_x,
                            32);
#else
                        for (int loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem = 0; loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem < 32; ++loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem)
                            loc_weChatSuperResolution_call_own_flt_arr32_stat_upsampling_x[loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem] += loc_weChatSuperResolution_call_bor_flt_ptrC_in_projection_x[loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem] * loc_weChatSuperResolution_call_bor_flt_ptrC_in_upsamplingWeight_x[loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem];
#endif
                    }
                }
                float loc_weChatSuperResolution_call_x_flt_val_res_residual_x = internal_wechatSuperResolution_anyThread_owned_float_array1Const_input_reconstructionBias_x[0];
#if defined(__wasm_simd128__)
                /* Pseudo-maximum retains the original value for ties, including -0.
                   Multiply in parallel but add the products in channel order. */
                for (int loc_reconstruction_call_x_int_val_idx_channel_elem = 0;
                     loc_reconstruction_call_x_int_val_idx_channel_elem < 32;
                     loc_reconstruction_call_x_int_val_idx_channel_elem += 4) {
                    const v128_t loc_reconstruction_call_x_v128T_cnst_stat_response_x = wasm_v128_load(
                        loc_weChatSuperResolution_call_own_flt_arr32_stat_upsampling_x + loc_reconstruction_call_x_int_val_idx_channel_elem);
                    const v128_t loc_reconstruction_call_x_v128T_cnst_stat_activation_x = wasm_f32x4_pmax(
                        loc_reconstruction_call_x_v128T_cnst_stat_response_x,
                        wasm_f32x4_mul(loc_reconstruction_call_x_v128T_cnst_stat_response_x, wasm_f32x4_splat(0.05f)));
                    const v128_t loc_reconstruction_call_x_v128T_cnst_stat_product_x = wasm_f32x4_mul(
                        loc_reconstruction_call_x_v128T_cnst_stat_activation_x, wasm_v128_load(
                            internal_wechatSuperResolution_anyThread_owned_float_array32Const_input_reconstructionWeight_x +
                            loc_reconstruction_call_x_int_val_idx_channel_elem));
                    loc_weChatSuperResolution_call_x_flt_val_res_residual_x += wasm_f32x4_extract_lane(loc_reconstruction_call_x_v128T_cnst_stat_product_x, 0);
                    loc_weChatSuperResolution_call_x_flt_val_res_residual_x += wasm_f32x4_extract_lane(loc_reconstruction_call_x_v128T_cnst_stat_product_x, 1);
                    loc_weChatSuperResolution_call_x_flt_val_res_residual_x += wasm_f32x4_extract_lane(loc_reconstruction_call_x_v128T_cnst_stat_product_x, 2);
                    loc_weChatSuperResolution_call_x_flt_val_res_residual_x += wasm_f32x4_extract_lane(loc_reconstruction_call_x_v128T_cnst_stat_product_x, 3);
                }
#else
                for (int loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem = 0; loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem < 32; ++loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem)
                    loc_weChatSuperResolution_call_x_flt_val_res_residual_x += int_weChatSuperResolution_any_activate_feature_x_x_flt_x(loc_weChatSuperResolution_call_own_flt_arr32_stat_upsampling_x[loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem]) *
                        internal_wechatSuperResolution_anyThread_owned_float_array32Const_input_reconstructionWeight_x[loc_weChatSuperResolution_call_x_int_val_idx_outputChannel_elem];
#endif
                const float loc_weChatSuperResolution_call_x_flt_cnst_in_source_x =
                    prm_weChatSuperResolution_call_bor_u8_ptrC_in_grayscale_byte[(loc_weChatSuperResolution_call_x_int_val_idx_outputRow_px / 2) * prm_weChatSuperResolution_call_x_int_val_len_width_px + loc_weChatSuperResolution_call_x_int_val_idx_outputColumn_px / 2] * (1.0f / 255.0f);
                const float loc_weChatSuperResolution_call_x_flt_cnst_res_grayscale_x = (loc_weChatSuperResolution_call_x_flt_cnst_in_source_x + loc_weChatSuperResolution_call_x_flt_val_res_residual_x) * 255.0f;
                *prm_weChatSuperResolution_call_bor_u8_ptr_out_grayscale_byte++ = loc_weChatSuperResolution_call_x_flt_cnst_res_grayscale_x <= 0.0f ? 0 :
                    (loc_weChatSuperResolution_call_x_flt_cnst_res_grayscale_x >= 255.0f ? 255 : (uint8_t)loc_weChatSuperResolution_call_x_flt_cnst_res_grayscale_x);
            }
        }
    }
    free(loc_weChatSuperResolution_call_own_recFeature_ptr_stat_buffer_x);
    return 1;
}

