#pragma once
#include <stdint.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "convolution.h"
#include "wechat_detector_weights.h"

#if defined(__wasm_simd128__)
/* Detector output widths are 12, 16, 24, 32, 64 and 128. Dispatch before
   the reduction so each inner loop has a constant accumulator count. */
static inline void int_weChatDetection_any_project_channel_x_x_void_x(
    const float *prm_convolution_call_bor_flt_ptrC_in_feature_x, int prm_convolution_call_x_int_val_cnt_inputChannel_elem,
    float *restrict prm_convolution_call_bor_flt_rPtr_out_feature_x, int prm_convolution_call_x_int_val_cnt_outputChannel_elem,
    const float *prm_convolution_call_bor_flt_ptrC_in_weight_x, const float *prm_convolution_call_bor_flt_ptrC_in_bias_x) {
    if (prm_convolution_call_x_int_val_cnt_outputChannel_elem == 12) {
        int_convolution_any_project_tile_x_x_void_x(
            prm_convolution_call_bor_flt_ptrC_in_feature_x, prm_convolution_call_x_int_val_cnt_inputChannel_elem,
            prm_convolution_call_bor_flt_rPtr_out_feature_x, prm_convolution_call_x_int_val_cnt_outputChannel_elem,
            prm_convolution_call_bor_flt_ptrC_in_weight_x, prm_convolution_call_bor_flt_ptrC_in_bias_x, 3);
        return;
    }
    if (prm_convolution_call_x_int_val_cnt_outputChannel_elem == 16) {
        int_convolution_any_project_tile_x_x_void_x(
            prm_convolution_call_bor_flt_ptrC_in_feature_x, prm_convolution_call_x_int_val_cnt_inputChannel_elem,
            prm_convolution_call_bor_flt_rPtr_out_feature_x, prm_convolution_call_x_int_val_cnt_outputChannel_elem,
            prm_convolution_call_bor_flt_ptrC_in_weight_x, prm_convolution_call_bor_flt_ptrC_in_bias_x, 4);
        return;
    }
    if (prm_convolution_call_x_int_val_cnt_outputChannel_elem == 24) {
        int_convolution_any_project_tile_x_x_void_x(
            prm_convolution_call_bor_flt_ptrC_in_feature_x, prm_convolution_call_x_int_val_cnt_inputChannel_elem,
            prm_convolution_call_bor_flt_rPtr_out_feature_x, prm_convolution_call_x_int_val_cnt_outputChannel_elem,
            prm_convolution_call_bor_flt_ptrC_in_weight_x, prm_convolution_call_bor_flt_ptrC_in_bias_x, 6);
        return;
    }
    for (int loc_convolution_call_x_int_val_idx_outputChannel_elem = 0; loc_convolution_call_x_int_val_idx_outputChannel_elem < prm_convolution_call_x_int_val_cnt_outputChannel_elem; loc_convolution_call_x_int_val_idx_outputChannel_elem += 32)
        int_convolution_any_project_tile_x_x_void_x(
            prm_convolution_call_bor_flt_ptrC_in_feature_x, prm_convolution_call_x_int_val_cnt_inputChannel_elem,
            prm_convolution_call_bor_flt_rPtr_out_feature_x + loc_convolution_call_x_int_val_idx_outputChannel_elem, prm_convolution_call_x_int_val_cnt_outputChannel_elem,
            prm_convolution_call_bor_flt_ptrC_in_weight_x + loc_convolution_call_x_int_val_idx_outputChannel_elem,
            prm_convolution_call_bor_flt_ptrC_in_bias_x + loc_convolution_call_x_int_val_idx_outputChannel_elem, 8);
}
#endif

/* Input-major channel mixing. The bias immediately follows the kernel. */
static inline void int_weChatDetection_any_project_point_x_x_void_x(
    const float *prm_weChatDetection_call_bor_flt_ptrC_in_feature_x, int prm_weChatDetection_call_x_int_val_cnt_inputChannel_elem,
    float *restrict prm_weChatDetection_call_bor_flt_rPtr_out_feature_x, int prm_weChatDetection_call_x_int_val_cnt_outputChannel_elem,
    const float *prm_weChatDetection_call_bor_flt_ptrC_in_weight_x) {
#if defined(__wasm_simd128__)
    int_weChatDetection_any_project_channel_x_x_void_x(
        prm_weChatDetection_call_bor_flt_ptrC_in_feature_x,
        prm_weChatDetection_call_x_int_val_cnt_inputChannel_elem,
        prm_weChatDetection_call_bor_flt_rPtr_out_feature_x,
        prm_weChatDetection_call_x_int_val_cnt_outputChannel_elem,
        prm_weChatDetection_call_bor_flt_ptrC_in_weight_x,
        prm_weChatDetection_call_bor_flt_ptrC_in_weight_x +
            prm_weChatDetection_call_x_int_val_cnt_inputChannel_elem * prm_weChatDetection_call_x_int_val_cnt_outputChannel_elem);
#else
    memcpy(prm_weChatDetection_call_bor_flt_rPtr_out_feature_x, prm_weChatDetection_call_bor_flt_ptrC_in_weight_x + prm_weChatDetection_call_x_int_val_cnt_inputChannel_elem * prm_weChatDetection_call_x_int_val_cnt_outputChannel_elem, sizeof(float) * prm_weChatDetection_call_x_int_val_cnt_outputChannel_elem);
    for (int loc_weChatDetection_call_x_int_val_idx_inputChannel_elem = 0; loc_weChatDetection_call_x_int_val_idx_inputChannel_elem < prm_weChatDetection_call_x_int_val_cnt_inputChannel_elem; ++loc_weChatDetection_call_x_int_val_idx_inputChannel_elem) {
        for (int loc_weChatDetection_call_x_int_val_idx_outputChannel_elem = 0; loc_weChatDetection_call_x_int_val_idx_outputChannel_elem < prm_weChatDetection_call_x_int_val_cnt_outputChannel_elem; ++loc_weChatDetection_call_x_int_val_idx_outputChannel_elem)
            prm_weChatDetection_call_bor_flt_rPtr_out_feature_x[loc_weChatDetection_call_x_int_val_idx_outputChannel_elem] += prm_weChatDetection_call_bor_flt_ptrC_in_feature_x[loc_weChatDetection_call_x_int_val_idx_inputChannel_elem] * prm_weChatDetection_call_bor_flt_ptrC_in_weight_x[loc_weChatDetection_call_x_int_val_idx_outputChannel_elem];
        prm_weChatDetection_call_bor_flt_ptrC_in_weight_x += prm_weChatDetection_call_x_int_val_cnt_outputChannel_elem;
    }
#endif
}

static inline void int_weChatDetection_any_rectify_image_x_x_void_x(float *prm_weChatDetection_call_bor_flt_ptr_io_feature_x, int prm_weChatDetection_call_x_int_val_cnt_element_elem) {
    for (int loc_weChatDetection_call_x_int_val_idx_outputChannel_elem = 0; loc_weChatDetection_call_x_int_val_idx_outputChannel_elem < prm_weChatDetection_call_x_int_val_cnt_element_elem; ++loc_weChatDetection_call_x_int_val_idx_outputChannel_elem)
        prm_weChatDetection_call_bor_flt_ptr_io_feature_x[loc_weChatDetection_call_x_int_val_idx_outputChannel_elem] = prm_weChatDetection_call_bor_flt_ptr_io_feature_x[loc_weChatDetection_call_x_int_val_idx_outputChannel_elem] > 0.0f ? prm_weChatDetection_call_bor_flt_ptr_io_feature_x[loc_weChatDetection_call_x_int_val_idx_outputChannel_elem] : 0.0f;
}

/* Cubic convolution with a = -0.75, half-pixel centers, replicated
   borders and 11-bit interpolation coefficients as for 8-bit images. */
static inline int int_weChatDetection_any_interpolate_feature_x_x_int_px(
    int prm_weChatDetection_call_x_int_val_idx_destination_px, int prm_weChatDetection_call_x_int_val_len_source_px, int prm_weChatDetection_call_x_int_val_len_destination_px, int *prm_weChatDetection_call_bor_int_ptr_out_coefficient_x) {
    const float loc_weChatDetection_call_x_flt_cnst_stat_location_px = (float)((prm_weChatDetection_call_x_int_val_idx_destination_px + 0.5) * prm_weChatDetection_call_x_int_val_len_source_px / prm_weChatDetection_call_x_int_val_len_destination_px - 0.5);
    const int loc_weChatDetection_call_x_int_cnst_idx_origin_px = (int)floorf(loc_weChatDetection_call_x_flt_cnst_stat_location_px);
    const float loc_weChatDetection_call_x_flt_cnst_stat_fraction_x = loc_weChatDetection_call_x_flt_cnst_stat_location_px - loc_weChatDetection_call_x_int_cnst_idx_origin_px;
    const float loc_weChatDetection_call_x_flt_cnst_stat_complement_x = 1.0f - loc_weChatDetection_call_x_flt_cnst_stat_fraction_x;
    const float loc_weChatDetection_call_x_flt_cnst_stat_firstCoefficient_x = -0.75f * loc_weChatDetection_call_x_flt_cnst_stat_fraction_x * loc_weChatDetection_call_x_flt_cnst_stat_complement_x * loc_weChatDetection_call_x_flt_cnst_stat_complement_x;
    const float loc_weChatDetection_call_x_flt_cnst_stat_secondCoefficient_x = 1.0f + (1.25f * loc_weChatDetection_call_x_flt_cnst_stat_fraction_x - 2.25f) * loc_weChatDetection_call_x_flt_cnst_stat_fraction_x * loc_weChatDetection_call_x_flt_cnst_stat_fraction_x;
    const float loc_weChatDetection_call_x_flt_cnst_stat_thirdCoefficient_x = 1.0f + (1.25f * loc_weChatDetection_call_x_flt_cnst_stat_complement_x - 2.25f) * loc_weChatDetection_call_x_flt_cnst_stat_complement_x * loc_weChatDetection_call_x_flt_cnst_stat_complement_x;
    prm_weChatDetection_call_bor_int_ptr_out_coefficient_x[0] = (int)nearbyintf(2048.0f * loc_weChatDetection_call_x_flt_cnst_stat_firstCoefficient_x);
    prm_weChatDetection_call_bor_int_ptr_out_coefficient_x[1] = (int)nearbyintf(2048.0f * loc_weChatDetection_call_x_flt_cnst_stat_secondCoefficient_x);
    prm_weChatDetection_call_bor_int_ptr_out_coefficient_x[2] = (int)nearbyintf(2048.0f * loc_weChatDetection_call_x_flt_cnst_stat_thirdCoefficient_x);
    prm_weChatDetection_call_bor_int_ptr_out_coefficient_x[3] = (int)nearbyintf(2048.0f * (1.0f - loc_weChatDetection_call_x_flt_cnst_stat_firstCoefficient_x - loc_weChatDetection_call_x_flt_cnst_stat_secondCoefficient_x - loc_weChatDetection_call_x_flt_cnst_stat_thirdCoefficient_x));
    return loc_weChatDetection_call_x_int_cnst_idx_origin_px - 1;
}

static inline int int_weChatDetection_any_clamp_coordinate_x_x_int_px(int prm_weChatDetection_call_x_int_val_idx_coordinate_px, int prm_weChatDetection_call_x_int_val_len_axis_px) {
    return prm_weChatDetection_call_x_int_val_idx_coordinate_px < 0 ? 0 : (prm_weChatDetection_call_x_int_val_idx_coordinate_px < prm_weChatDetection_call_x_int_val_len_axis_px ? prm_weChatDetection_call_x_int_val_idx_coordinate_px : prm_weChatDetection_call_x_int_val_len_axis_px - 1);
}

static void int_weChatDetection_any_resize_image_x_x_void_x(
    const uint8_t *prm_weChatDetection_call_bor_u8_ptrC_in_grayscale_byte, int prm_weChatDetection_call_x_int_val_len_width_px, int prm_weChatDetection_call_x_int_val_len_height_px,
    float *prm_weChatDetection_call_bor_flt_ptr_out_grayscale_x, int prm_weChatDetection_call_x_int_val_len_sampleWidth_px, int prm_weChatDetection_call_x_int_val_len_sampleHeight_px) {
    if (prm_weChatDetection_call_x_int_val_len_width_px == prm_weChatDetection_call_x_int_val_len_sampleWidth_px && prm_weChatDetection_call_x_int_val_len_height_px == prm_weChatDetection_call_x_int_val_len_sampleHeight_px) {
        for (int loc_weChatDetection_call_x_int_val_idx_inputChannel_elem = 0; loc_weChatDetection_call_x_int_val_idx_inputChannel_elem < prm_weChatDetection_call_x_int_val_len_sampleWidth_px * prm_weChatDetection_call_x_int_val_len_sampleHeight_px; ++loc_weChatDetection_call_x_int_val_idx_inputChannel_elem)
            prm_weChatDetection_call_bor_flt_ptr_out_grayscale_x[loc_weChatDetection_call_x_int_val_idx_inputChannel_elem] = prm_weChatDetection_call_bor_u8_ptrC_in_grayscale_byte[loc_weChatDetection_call_x_int_val_idx_inputChannel_elem] * (1.0f / 255.0f);
        return;
    }
    for (int loc_weChatDetection_call_x_int_val_idx_row_px = 0; loc_weChatDetection_call_x_int_val_idx_row_px < prm_weChatDetection_call_x_int_val_len_sampleHeight_px; ++loc_weChatDetection_call_x_int_val_idx_row_px) {
        int loc_weChatDetection_call_own_int_arr4_stat_verticalCoefficient_x[4];
        const int loc_weChatDetection_call_x_int_cnst_idx_top_px = int_weChatDetection_any_interpolate_feature_x_x_int_px(loc_weChatDetection_call_x_int_val_idx_row_px, prm_weChatDetection_call_x_int_val_len_height_px, prm_weChatDetection_call_x_int_val_len_sampleHeight_px, loc_weChatDetection_call_own_int_arr4_stat_verticalCoefficient_x);
        for (int loc_weChatDetection_call_x_int_val_idx_column_px = 0; loc_weChatDetection_call_x_int_val_idx_column_px < prm_weChatDetection_call_x_int_val_len_sampleWidth_px; ++loc_weChatDetection_call_x_int_val_idx_column_px) {
            int loc_weChatDetection_call_own_int_arr4_stat_horizontalCoefficient_x[4];
            const int loc_weChatDetection_call_x_int_cnst_idx_left_px = int_weChatDetection_any_interpolate_feature_x_x_int_px(loc_weChatDetection_call_x_int_val_idx_column_px, prm_weChatDetection_call_x_int_val_len_width_px, prm_weChatDetection_call_x_int_val_len_sampleWidth_px, loc_weChatDetection_call_own_int_arr4_stat_horizontalCoefficient_x);
            int64_t loc_weChatDetection_call_x_i64_val_stat_accumulator_x = 1 << 21;
            for (int loc_weChatDetection_call_x_int_val_idx_kernelRow_elem = 0; loc_weChatDetection_call_x_int_val_idx_kernelRow_elem < 4; ++loc_weChatDetection_call_x_int_val_idx_kernelRow_elem) {
                const int loc_weChatDetection_call_x_int_cnst_idx_sourceRow_px = int_weChatDetection_any_clamp_coordinate_x_x_int_px(loc_weChatDetection_call_x_int_cnst_idx_top_px + loc_weChatDetection_call_x_int_val_idx_kernelRow_elem, prm_weChatDetection_call_x_int_val_len_height_px);
                int loc_weChatDetection_call_x_int_val_stat_horizontalResponse_x = 0;
                for (int loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem = 0; loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem < 4; ++loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem) {
                    const int loc_weChatDetection_call_x_int_cnst_idx_sourceColumn_px = int_weChatDetection_any_clamp_coordinate_x_x_int_px(loc_weChatDetection_call_x_int_cnst_idx_left_px + loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem, prm_weChatDetection_call_x_int_val_len_width_px);
                    loc_weChatDetection_call_x_int_val_stat_horizontalResponse_x += prm_weChatDetection_call_bor_u8_ptrC_in_grayscale_byte[loc_weChatDetection_call_x_int_cnst_idx_sourceRow_px * prm_weChatDetection_call_x_int_val_len_width_px + loc_weChatDetection_call_x_int_cnst_idx_sourceColumn_px] * loc_weChatDetection_call_own_int_arr4_stat_horizontalCoefficient_x[loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem];
                }
                loc_weChatDetection_call_x_i64_val_stat_accumulator_x += (int64_t)loc_weChatDetection_call_x_int_val_stat_horizontalResponse_x * loc_weChatDetection_call_own_int_arr4_stat_verticalCoefficient_x[loc_weChatDetection_call_x_int_val_idx_kernelRow_elem];
            }
            const int loc_weChatDetection_call_x_int_cnst_res_intensity_x = int_weChatDetection_any_clamp_coordinate_x_x_int_px((int)(loc_weChatDetection_call_x_i64_val_stat_accumulator_x / (1 << 22)), 256);
            *prm_weChatDetection_call_bor_flt_ptr_out_grayscale_x++ = loc_weChatDetection_call_x_int_cnst_res_intensity_x * (1.0f / 255.0f);
        }
    }
}

/* Stages 1 and 2. The source is dead as soon as the first convolution
   finishes and its storage becomes the max-pool output. */
static void int_weChatDetection_any_extract_feature_x_x_void_x(
    float *prm_weChatDetection_call_bor_flt_ptr_io_pooledFeature_x, int prm_weChatDetection_call_x_int_val_len_sampleWidth_px, int prm_weChatDetection_call_x_int_val_len_sampleHeight_px,
    float *prm_weChatDetection_call_bor_flt_ptr_out_firstFeature_x, int prm_weChatDetection_call_x_int_val_len_convolutionWidth_px, int prm_weChatDetection_call_x_int_val_len_convolutionHeight_px) {
    for (int loc_weChatDetection_call_x_int_val_idx_row_px = 0; loc_weChatDetection_call_x_int_val_idx_row_px < prm_weChatDetection_call_x_int_val_len_convolutionHeight_px; ++loc_weChatDetection_call_x_int_val_idx_row_px) {
        for (int loc_weChatDetection_call_x_int_val_idx_column_px = 0; loc_weChatDetection_call_x_int_val_idx_column_px < prm_weChatDetection_call_x_int_val_len_convolutionWidth_px; ++loc_weChatDetection_call_x_int_val_idx_column_px) {
            float loc_weChatDetection_call_own_flt_arr9_stat_neighborhood_x[9] = {0};
            for (int loc_weChatDetection_call_x_int_val_idx_kernelRow_elem = 0; loc_weChatDetection_call_x_int_val_idx_kernelRow_elem < 3; ++loc_weChatDetection_call_x_int_val_idx_kernelRow_elem) {
                const int loc_weChatDetection_call_x_int_cnst_idx_sourceRow_px = 2 * loc_weChatDetection_call_x_int_val_idx_row_px + loc_weChatDetection_call_x_int_val_idx_kernelRow_elem - 1;
                if ((unsigned)loc_weChatDetection_call_x_int_cnst_idx_sourceRow_px >= (unsigned)prm_weChatDetection_call_x_int_val_len_sampleHeight_px) continue;
                for (int loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem = 0; loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem < 3; ++loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem) {
                    const int loc_weChatDetection_call_x_int_cnst_idx_sourceColumn_px = 2 * loc_weChatDetection_call_x_int_val_idx_column_px + loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem - 1;
                    if ((unsigned)loc_weChatDetection_call_x_int_cnst_idx_sourceColumn_px < (unsigned)prm_weChatDetection_call_x_int_val_len_sampleWidth_px)
                        loc_weChatDetection_call_own_flt_arr9_stat_neighborhood_x[3 * loc_weChatDetection_call_x_int_val_idx_kernelRow_elem + loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem] = prm_weChatDetection_call_bor_flt_ptr_io_pooledFeature_x[loc_weChatDetection_call_x_int_cnst_idx_sourceRow_px * prm_weChatDetection_call_x_int_val_len_sampleWidth_px + loc_weChatDetection_call_x_int_cnst_idx_sourceColumn_px];
                }
            }
            int_weChatDetection_any_project_point_x_x_void_x(loc_weChatDetection_call_own_flt_arr9_stat_neighborhood_x, 9,
                prm_weChatDetection_call_bor_flt_ptr_out_firstFeature_x + 24 * (loc_weChatDetection_call_x_int_val_idx_row_px * prm_weChatDetection_call_x_int_val_len_convolutionWidth_px + loc_weChatDetection_call_x_int_val_idx_column_px), 24, internal_wechatDetection_anyThread_owned_float_array212336Const_input_network_x);
        }
    }
    /* The zero initial maximum fuses ReLU. */
    for (int loc_weChatDetection_call_x_int_val_idx_row_px = 0; loc_weChatDetection_call_x_int_val_idx_row_px < prm_weChatDetection_call_x_int_val_len_convolutionHeight_px / 2; ++loc_weChatDetection_call_x_int_val_idx_row_px) {
        for (int loc_weChatDetection_call_x_int_val_idx_column_px = 0; loc_weChatDetection_call_x_int_val_idx_column_px < prm_weChatDetection_call_x_int_val_len_convolutionWidth_px / 2; ++loc_weChatDetection_call_x_int_val_idx_column_px) {
            float *loc_weChatDetection_call_bor_flt_ptr_out_feature_x = prm_weChatDetection_call_bor_flt_ptr_io_pooledFeature_x + 24 * (loc_weChatDetection_call_x_int_val_idx_row_px * (prm_weChatDetection_call_x_int_val_len_convolutionWidth_px / 2) + loc_weChatDetection_call_x_int_val_idx_column_px);
            memset(loc_weChatDetection_call_bor_flt_ptr_out_feature_x, 0, 24 * sizeof(float));
            for (int loc_weChatDetection_call_x_int_val_idx_kernelRow_elem = 0; loc_weChatDetection_call_x_int_val_idx_kernelRow_elem < 3 && 2 * loc_weChatDetection_call_x_int_val_idx_row_px + loc_weChatDetection_call_x_int_val_idx_kernelRow_elem < prm_weChatDetection_call_x_int_val_len_convolutionHeight_px; ++loc_weChatDetection_call_x_int_val_idx_kernelRow_elem) {
                for (int loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem = 0; loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem < 3 && 2 * loc_weChatDetection_call_x_int_val_idx_column_px + loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem < prm_weChatDetection_call_x_int_val_len_convolutionWidth_px; ++loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem) {
                    const float *loc_weChatDetection_call_bor_flt_ptrC_in_cell_x =
                        prm_weChatDetection_call_bor_flt_ptr_out_firstFeature_x + 24 * ((2 * loc_weChatDetection_call_x_int_val_idx_row_px + loc_weChatDetection_call_x_int_val_idx_kernelRow_elem) * prm_weChatDetection_call_x_int_val_len_convolutionWidth_px + 2 * loc_weChatDetection_call_x_int_val_idx_column_px + loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem);
#if defined(__wasm_simd128__)
                    for (int loc_pooling_call_x_int_val_idx_channel_elem = 0;
                         loc_pooling_call_x_int_val_idx_channel_elem < 24;
                         loc_pooling_call_x_int_val_idx_channel_elem += 4) {
                        float *loc_pooling_call_bor_flt_ptr_io_maximum_x =
                            loc_weChatDetection_call_bor_flt_ptr_out_feature_x + loc_pooling_call_x_int_val_idx_channel_elem;
                        wasm_v128_store(loc_pooling_call_bor_flt_ptr_io_maximum_x,
                            wasm_f32x4_pmax(wasm_v128_load(loc_pooling_call_bor_flt_ptr_io_maximum_x),
                                wasm_v128_load(loc_weChatDetection_call_bor_flt_ptrC_in_cell_x + loc_pooling_call_x_int_val_idx_channel_elem)));
                    }
#else
                    for (int loc_weChatDetection_call_x_int_val_idx_outputChannel_elem = 0; loc_weChatDetection_call_x_int_val_idx_outputChannel_elem < 24; ++loc_weChatDetection_call_x_int_val_idx_outputChannel_elem)
                        if (loc_weChatDetection_call_bor_flt_ptrC_in_cell_x[loc_weChatDetection_call_x_int_val_idx_outputChannel_elem] > loc_weChatDetection_call_bor_flt_ptr_out_feature_x[loc_weChatDetection_call_x_int_val_idx_outputChannel_elem]) loc_weChatDetection_call_bor_flt_ptr_out_feature_x[loc_weChatDetection_call_x_int_val_idx_outputChannel_elem] = loc_weChatDetection_call_bor_flt_ptrC_in_cell_x[loc_weChatDetection_call_x_int_val_idx_outputChannel_elem];
#endif
                }
            }
        }
    }
}

/* Per-channel 3x3 with matching zero padding for either dilation. */
static inline void int_weChatDetection_any_filter_feature_x_x_void_x(
    const float *prm_weChatDetection_call_bor_flt_ptrC_in_feature_x, int prm_weChatDetection_call_x_int_val_len_width_px, int prm_weChatDetection_call_x_int_val_len_height_px,
    int prm_weChatDetection_call_x_int_val_idx_centerColumn_px, int prm_weChatDetection_call_x_int_val_idx_centerRow_px, int prm_weChatDetection_call_x_int_val_cnt_channel_elem,
    int prm_weChatDetection_call_x_int_val_len_dilation_px, const float *prm_weChatDetection_call_bor_flt_ptrC_in_weight_x, float *restrict prm_weChatDetection_call_bor_flt_rPtr_out_feature_x) {
    memcpy(prm_weChatDetection_call_bor_flt_rPtr_out_feature_x, prm_weChatDetection_call_bor_flt_ptrC_in_weight_x + 9 * prm_weChatDetection_call_x_int_val_cnt_channel_elem, sizeof(float) * prm_weChatDetection_call_x_int_val_cnt_channel_elem);
    for (int loc_weChatDetection_call_x_int_val_idx_kernelRow_elem = -1; loc_weChatDetection_call_x_int_val_idx_kernelRow_elem <= 1; ++loc_weChatDetection_call_x_int_val_idx_kernelRow_elem) {
        const int loc_weChatDetection_call_x_int_cnst_idx_sourceRow_px = prm_weChatDetection_call_x_int_val_idx_centerRow_px + loc_weChatDetection_call_x_int_val_idx_kernelRow_elem * prm_weChatDetection_call_x_int_val_len_dilation_px;
        if ((unsigned)loc_weChatDetection_call_x_int_cnst_idx_sourceRow_px >= (unsigned)prm_weChatDetection_call_x_int_val_len_height_px) continue;
        for (int loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem = -1; loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem <= 1; ++loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem) {
            const int loc_weChatDetection_call_x_int_cnst_idx_sourceColumn_px = prm_weChatDetection_call_x_int_val_idx_centerColumn_px + loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem * prm_weChatDetection_call_x_int_val_len_dilation_px;
            if ((unsigned)loc_weChatDetection_call_x_int_cnst_idx_sourceColumn_px >= (unsigned)prm_weChatDetection_call_x_int_val_len_width_px) continue;
            const float *loc_weChatDetection_call_bor_flt_ptrC_in_cell_x = prm_weChatDetection_call_bor_flt_ptrC_in_feature_x + (loc_weChatDetection_call_x_int_cnst_idx_sourceRow_px * prm_weChatDetection_call_x_int_val_len_width_px + loc_weChatDetection_call_x_int_cnst_idx_sourceColumn_px) * prm_weChatDetection_call_x_int_val_cnt_channel_elem;
            const float *loc_weChatDetection_call_bor_flt_ptrC_in_kernel_x = prm_weChatDetection_call_bor_flt_ptrC_in_weight_x + ((loc_weChatDetection_call_x_int_val_idx_kernelRow_elem + 1) * 3 + loc_weChatDetection_call_x_int_val_idx_kernelColumn_elem + 1) * prm_weChatDetection_call_x_int_val_cnt_channel_elem;
#if defined(__wasm_simd128__)
            int_convolution_any_update_depthwiseResponse_inPl_x_void_x(
                loc_weChatDetection_call_bor_flt_ptrC_in_cell_x,
                loc_weChatDetection_call_bor_flt_ptrC_in_kernel_x,
                prm_weChatDetection_call_bor_flt_rPtr_out_feature_x,
                prm_weChatDetection_call_x_int_val_cnt_channel_elem);
#else
            for (int loc_weChatDetection_call_x_int_val_idx_outputChannel_elem = 0; loc_weChatDetection_call_x_int_val_idx_outputChannel_elem < prm_weChatDetection_call_x_int_val_cnt_channel_elem; ++loc_weChatDetection_call_x_int_val_idx_outputChannel_elem)
                prm_weChatDetection_call_bor_flt_rPtr_out_feature_x[loc_weChatDetection_call_x_int_val_idx_outputChannel_elem] += loc_weChatDetection_call_bor_flt_ptrC_in_cell_x[loc_weChatDetection_call_x_int_val_idx_outputChannel_elem] * loc_weChatDetection_call_bor_flt_ptrC_in_kernel_x[loc_weChatDetection_call_x_int_val_idx_outputChannel_elem];
#endif
        }
    }
}

/* Five SSD prediction levels. Each grid point has six priors with
   confidence and center/size offsets. Maintain the model's best 100
   before suppression, preserving generation order for equal scores. */
static int int_weChatDetection_any_classify_candidate_x_x_int_elem(
    const float *prm_weChatDetection_call_bor_flt_ptrC_in_feature_x, int prm_weChatDetection_call_x_int_val_len_width_px, int prm_weChatDetection_call_x_int_val_len_height_px, int prm_weChatDetection_call_x_int_val_idx_scale_elem,
    float prm_weChatDetection_call_bor_flt_ptrArr5_out_candidate_x[100][5], int prm_weChatDetection_call_x_int_val_cnt_candidate_elem) {
    static const float loc_weChatDetection_any_own_flt_arr6C_in_priorSize_px[6] = {50, 100, 150, 200, 300, 400};
    static const float loc_weChatDetection_any_own_flt_arr6C_in_aspectRatio_x[6] = {1, 1, 2, 0.5f, 3, 1.0f / 3.0f};
    const float loc_weChatDetection_call_x_flt_cnst_len_minimum_px = loc_weChatDetection_any_own_flt_arr6C_in_priorSize_px[prm_weChatDetection_call_x_int_val_idx_scale_elem];
    const int loc_weChatDetection_call_x_int_cnst_len_step_px = prm_weChatDetection_call_x_int_val_idx_scale_elem ? 32 : 16;
    const float *loc_weChatDetection_call_bor_flt_ptrC_in_kernel_x = internal_wechatDetection_anyThread_owned_float_array23220Const_input_head_x + prm_weChatDetection_call_x_int_val_idx_scale_elem * (128 + 1) * (12 + 24);
    float loc_weChatDetection_call_own_flt_arr6_stat_priorWidth_px[6], loc_weChatDetection_call_own_flt_arr6_stat_priorHeight_px[6];
    for (int loc_weChatDetection_call_x_int_val_idx_prior_elem = 0; loc_weChatDetection_call_x_int_val_idx_prior_elem < 6; ++loc_weChatDetection_call_x_int_val_idx_prior_elem) {
        const float loc_weChatDetection_call_x_flt_cnst_stat_ratioRoot_x = sqrtf(loc_weChatDetection_any_own_flt_arr6C_in_aspectRatio_x[loc_weChatDetection_call_x_int_val_idx_prior_elem]);
        loc_weChatDetection_call_own_flt_arr6_stat_priorWidth_px[loc_weChatDetection_call_x_int_val_idx_prior_elem] = loc_weChatDetection_call_x_flt_cnst_len_minimum_px * loc_weChatDetection_call_x_flt_cnst_stat_ratioRoot_x;
        loc_weChatDetection_call_own_flt_arr6_stat_priorHeight_px[loc_weChatDetection_call_x_int_val_idx_prior_elem] = loc_weChatDetection_call_x_flt_cnst_len_minimum_px / loc_weChatDetection_call_x_flt_cnst_stat_ratioRoot_x;
    }
    loc_weChatDetection_call_own_flt_arr6_stat_priorWidth_px[1] = loc_weChatDetection_call_own_flt_arr6_stat_priorHeight_px[1] = sqrtf(loc_weChatDetection_call_x_flt_cnst_len_minimum_px * loc_weChatDetection_any_own_flt_arr6C_in_priorSize_px[prm_weChatDetection_call_x_int_val_idx_scale_elem + 1]);
    for (int loc_weChatDetection_call_x_int_val_idx_row_px = 0; loc_weChatDetection_call_x_int_val_idx_row_px < prm_weChatDetection_call_x_int_val_len_height_px; ++loc_weChatDetection_call_x_int_val_idx_row_px) {
        for (int loc_weChatDetection_call_x_int_val_idx_column_px = 0; loc_weChatDetection_call_x_int_val_idx_column_px < prm_weChatDetection_call_x_int_val_len_width_px; ++loc_weChatDetection_call_x_int_val_idx_column_px) {
            const float *loc_weChatDetection_call_bor_flt_ptrC_in_cell_x = prm_weChatDetection_call_bor_flt_ptrC_in_feature_x + (loc_weChatDetection_call_x_int_val_idx_row_px * prm_weChatDetection_call_x_int_val_len_width_px + loc_weChatDetection_call_x_int_val_idx_column_px) * 128;
            float loc_weChatDetection_call_own_flt_arr12_stat_confidence_x[12], loc_weChatDetection_call_own_flt_arr24_stat_location_x[24];
            int_weChatDetection_any_project_point_x_x_void_x(loc_weChatDetection_call_bor_flt_ptrC_in_cell_x, 128, loc_weChatDetection_call_own_flt_arr12_stat_confidence_x, 12, loc_weChatDetection_call_bor_flt_ptrC_in_kernel_x);
            int_weChatDetection_any_project_point_x_x_void_x(loc_weChatDetection_call_bor_flt_ptrC_in_cell_x, 128, loc_weChatDetection_call_own_flt_arr24_stat_location_x, 24, loc_weChatDetection_call_bor_flt_ptrC_in_kernel_x + 129 * 12);
            for (int loc_weChatDetection_call_x_int_val_idx_prior_elem = 0; loc_weChatDetection_call_x_int_val_idx_prior_elem < 6; ++loc_weChatDetection_call_x_int_val_idx_prior_elem) {
                const float loc_weChatDetection_call_x_flt_cnst_res_probability_x = 1.0f / (1.0f + expf(
                    loc_weChatDetection_call_own_flt_arr12_stat_confidence_x[2 * loc_weChatDetection_call_x_int_val_idx_prior_elem] - loc_weChatDetection_call_own_flt_arr12_stat_confidence_x[2 * loc_weChatDetection_call_x_int_val_idx_prior_elem + 1]));
                if (loc_weChatDetection_call_x_flt_cnst_res_probability_x <= 0.2f) continue;
                int loc_weChatDetection_call_x_int_val_idx_candidate_elem = prm_weChatDetection_call_x_int_val_cnt_candidate_elem;
                while (loc_weChatDetection_call_x_int_val_idx_candidate_elem > 0 && prm_weChatDetection_call_bor_flt_ptrArr5_out_candidate_x[loc_weChatDetection_call_x_int_val_idx_candidate_elem - 1][4] < loc_weChatDetection_call_x_flt_cnst_res_probability_x)
                    --loc_weChatDetection_call_x_int_val_idx_candidate_elem;
                if (loc_weChatDetection_call_x_int_val_idx_candidate_elem == 100) continue;
                if (prm_weChatDetection_call_x_int_val_cnt_candidate_elem < 100) ++prm_weChatDetection_call_x_int_val_cnt_candidate_elem;
                for (int loc_weChatDetection_call_x_int_val_idx_inputChannel_elem = prm_weChatDetection_call_x_int_val_cnt_candidate_elem - 1; loc_weChatDetection_call_x_int_val_idx_inputChannel_elem > loc_weChatDetection_call_x_int_val_idx_candidate_elem; --loc_weChatDetection_call_x_int_val_idx_inputChannel_elem)
                    memcpy(prm_weChatDetection_call_bor_flt_ptrArr5_out_candidate_x[loc_weChatDetection_call_x_int_val_idx_inputChannel_elem], prm_weChatDetection_call_bor_flt_ptrArr5_out_candidate_x[loc_weChatDetection_call_x_int_val_idx_inputChannel_elem - 1], sizeof *prm_weChatDetection_call_bor_flt_ptrArr5_out_candidate_x);
                const float *loc_weChatDetection_call_bor_flt_ptrC_in_offset_x = loc_weChatDetection_call_own_flt_arr24_stat_location_x + loc_weChatDetection_call_x_int_val_idx_prior_elem * 4;
                const float loc_weChatDetection_call_x_flt_cnst_res_centerColumn_px =
                    (loc_weChatDetection_call_x_int_val_idx_column_px + 0.5f) * loc_weChatDetection_call_x_int_cnst_len_step_px + 0.1f * loc_weChatDetection_call_bor_flt_ptrC_in_offset_x[0] * loc_weChatDetection_call_own_flt_arr6_stat_priorWidth_px[loc_weChatDetection_call_x_int_val_idx_prior_elem];
                const float loc_weChatDetection_call_x_flt_cnst_res_centerRow_px =
                    (loc_weChatDetection_call_x_int_val_idx_row_px + 0.5f) * loc_weChatDetection_call_x_int_cnst_len_step_px + 0.1f * loc_weChatDetection_call_bor_flt_ptrC_in_offset_x[1] * loc_weChatDetection_call_own_flt_arr6_stat_priorHeight_px[loc_weChatDetection_call_x_int_val_idx_prior_elem];
                const float loc_weChatDetection_call_x_flt_cnst_len_horizontalRadius_px = 0.5f * expf(0.2f * loc_weChatDetection_call_bor_flt_ptrC_in_offset_x[2]) * loc_weChatDetection_call_own_flt_arr6_stat_priorWidth_px[loc_weChatDetection_call_x_int_val_idx_prior_elem];
                const float loc_weChatDetection_call_x_flt_cnst_len_verticalRadius_px = 0.5f * expf(0.2f * loc_weChatDetection_call_bor_flt_ptrC_in_offset_x[3]) * loc_weChatDetection_call_own_flt_arr6_stat_priorHeight_px[loc_weChatDetection_call_x_int_val_idx_prior_elem];
                float *loc_weChatDetection_call_bor_flt_ptr_out_feature_x = prm_weChatDetection_call_bor_flt_ptrArr5_out_candidate_x[loc_weChatDetection_call_x_int_val_idx_candidate_elem];
                loc_weChatDetection_call_bor_flt_ptr_out_feature_x[0] = loc_weChatDetection_call_x_flt_cnst_res_centerColumn_px - loc_weChatDetection_call_x_flt_cnst_len_horizontalRadius_px;
                loc_weChatDetection_call_bor_flt_ptr_out_feature_x[1] = loc_weChatDetection_call_x_flt_cnst_res_centerRow_px - loc_weChatDetection_call_x_flt_cnst_len_verticalRadius_px;
                loc_weChatDetection_call_bor_flt_ptr_out_feature_x[2] = loc_weChatDetection_call_x_flt_cnst_res_centerColumn_px + loc_weChatDetection_call_x_flt_cnst_len_horizontalRadius_px;
                loc_weChatDetection_call_bor_flt_ptr_out_feature_x[3] = loc_weChatDetection_call_x_flt_cnst_res_centerRow_px + loc_weChatDetection_call_x_flt_cnst_len_verticalRadius_px;
                loc_weChatDetection_call_bor_flt_ptr_out_feature_x[4] = loc_weChatDetection_call_x_flt_cnst_res_probability_x;
            }
        }
    }
    return prm_weChatDetection_call_x_int_val_cnt_candidate_elem;
}

static inline int int_weChatDetection_any_calculate_overlap_x_x_int_x(
    const float *prm_weChatDetection_call_bor_flt_ptrC_in_firstBox_x, const float *prm_weChatDetection_call_bor_flt_ptrC_in_secondBox_x) {
    const float loc_weChatDetection_call_x_flt_cnst_len_intersectionWidth_px =
        fminf(prm_weChatDetection_call_bor_flt_ptrC_in_firstBox_x[2], prm_weChatDetection_call_bor_flt_ptrC_in_secondBox_x[2]) - fmaxf(prm_weChatDetection_call_bor_flt_ptrC_in_firstBox_x[0], prm_weChatDetection_call_bor_flt_ptrC_in_secondBox_x[0]);
    const float loc_weChatDetection_call_x_flt_cnst_len_intersectionHeight_px =
        fminf(prm_weChatDetection_call_bor_flt_ptrC_in_firstBox_x[3], prm_weChatDetection_call_bor_flt_ptrC_in_secondBox_x[3]) - fmaxf(prm_weChatDetection_call_bor_flt_ptrC_in_firstBox_x[1], prm_weChatDetection_call_bor_flt_ptrC_in_secondBox_x[1]);
    if (loc_weChatDetection_call_x_flt_cnst_len_intersectionWidth_px <= 0 || loc_weChatDetection_call_x_flt_cnst_len_intersectionHeight_px <= 0) return 0;
    const float loc_weChatDetection_call_x_flt_cnst_res_intersectionArea_squarePixel = loc_weChatDetection_call_x_flt_cnst_len_intersectionWidth_px * loc_weChatDetection_call_x_flt_cnst_len_intersectionHeight_px;
    const float loc_weChatDetection_call_x_flt_cnst_res_unionArea_squarePixel =
        (prm_weChatDetection_call_bor_flt_ptrC_in_firstBox_x[2] - prm_weChatDetection_call_bor_flt_ptrC_in_firstBox_x[0]) * (prm_weChatDetection_call_bor_flt_ptrC_in_firstBox_x[3] - prm_weChatDetection_call_bor_flt_ptrC_in_firstBox_x[1]) +
        (prm_weChatDetection_call_bor_flt_ptrC_in_secondBox_x[2] - prm_weChatDetection_call_bor_flt_ptrC_in_secondBox_x[0]) * (prm_weChatDetection_call_bor_flt_ptrC_in_secondBox_x[3] - prm_weChatDetection_call_bor_flt_ptrC_in_secondBox_x[1]) - loc_weChatDetection_call_x_flt_cnst_res_intersectionArea_squarePixel;
    return loc_weChatDetection_call_x_flt_cnst_res_intersectionArea_squarePixel > 0.45f * loc_weChatDetection_call_x_flt_cnst_res_unionArea_squarePixel;
}

static int int_weChatDetection_any_suppress_duplicate_x_x_int_elem(
    float prm_weChatDetection_call_bor_flt_ptrArr5_out_candidate_x[100][5], int prm_weChatDetection_call_x_int_val_cnt_candidate_elem, int prm_weChatDetection_call_x_int_val_len_width_px, int prm_weChatDetection_call_x_int_val_len_height_px, int prm_weChatDetection_call_x_int_val_len_sampleWidth_px, int prm_weChatDetection_call_x_int_val_len_sampleHeight_px) {
    int loc_weChatDetection_call_x_int_val_cnt_selection_elem = 0;
    for (int loc_weChatDetection_call_x_int_val_idx_candidate_elem = 0; loc_weChatDetection_call_x_int_val_idx_candidate_elem < prm_weChatDetection_call_x_int_val_cnt_candidate_elem; ++loc_weChatDetection_call_x_int_val_idx_candidate_elem) {
        int loc_weChatDetection_call_x_int_val_idx_accepted_elem = 0;
        while (loc_weChatDetection_call_x_int_val_idx_accepted_elem < loc_weChatDetection_call_x_int_val_cnt_selection_elem &&
               !int_weChatDetection_any_calculate_overlap_x_x_int_x(prm_weChatDetection_call_bor_flt_ptrArr5_out_candidate_x[loc_weChatDetection_call_x_int_val_idx_accepted_elem], prm_weChatDetection_call_bor_flt_ptrArr5_out_candidate_x[loc_weChatDetection_call_x_int_val_idx_candidate_elem]))
            ++loc_weChatDetection_call_x_int_val_idx_accepted_elem;
        if (loc_weChatDetection_call_x_int_val_idx_accepted_elem == loc_weChatDetection_call_x_int_val_cnt_selection_elem) {
            if (loc_weChatDetection_call_x_int_val_idx_candidate_elem != loc_weChatDetection_call_x_int_val_cnt_selection_elem)
                memcpy(prm_weChatDetection_call_bor_flt_ptrArr5_out_candidate_x[loc_weChatDetection_call_x_int_val_cnt_selection_elem], prm_weChatDetection_call_bor_flt_ptrArr5_out_candidate_x[loc_weChatDetection_call_x_int_val_idx_candidate_elem], sizeof *prm_weChatDetection_call_bor_flt_ptrArr5_out_candidate_x);
            ++loc_weChatDetection_call_x_int_val_cnt_selection_elem;
        }
    }
    for (int loc_weChatDetection_call_x_int_val_idx_coordinate_elem = 0; loc_weChatDetection_call_x_int_val_idx_coordinate_elem < 4; ++loc_weChatDetection_call_x_int_val_idx_coordinate_elem) {
        const int loc_weChatDetection_call_x_int_cnst_len_bound_px = loc_weChatDetection_call_x_int_val_idx_coordinate_elem & 1 ? prm_weChatDetection_call_x_int_val_len_height_px : prm_weChatDetection_call_x_int_val_len_width_px;
        const float loc_weChatDetection_call_x_flt_cnst_stat_scale_x = (float)loc_weChatDetection_call_x_int_cnst_len_bound_px / (loc_weChatDetection_call_x_int_val_idx_coordinate_elem & 1 ? prm_weChatDetection_call_x_int_val_len_sampleHeight_px : prm_weChatDetection_call_x_int_val_len_sampleWidth_px);
        for (int loc_weChatDetection_call_x_int_val_idx_inputChannel_elem = 0; loc_weChatDetection_call_x_int_val_idx_inputChannel_elem < loc_weChatDetection_call_x_int_val_cnt_selection_elem; ++loc_weChatDetection_call_x_int_val_idx_inputChannel_elem)
            prm_weChatDetection_call_bor_flt_ptrArr5_out_candidate_x[loc_weChatDetection_call_x_int_val_idx_inputChannel_elem][loc_weChatDetection_call_x_int_val_idx_coordinate_elem] =
                fminf((float)(loc_weChatDetection_call_x_int_cnst_len_bound_px - 1), fmaxf(0.0f, prm_weChatDetection_call_bor_flt_ptrArr5_out_candidate_x[loc_weChatDetection_call_x_int_val_idx_inputChannel_elem][loc_weChatDetection_call_x_int_val_idx_coordinate_elem] * loc_weChatDetection_call_x_flt_cnst_stat_scale_x));
    }
    return loc_weChatDetection_call_x_int_val_cnt_selection_elem;
}

static inline int int_weChatDetection_any_get_maximumValue_x_x_int_elem(int prm_weChatDetection_call_x_int_val_cnt_first_elem, int prm_weChatDetection_call_x_int_val_cnt_second_elem) {
    return prm_weChatDetection_call_x_int_val_cnt_first_elem > prm_weChatDetection_call_x_int_val_cnt_second_elem ? prm_weChatDetection_call_x_int_val_cnt_first_elem : prm_weChatDetection_call_x_int_val_cnt_second_elem;
}

/* Borrow a packed grayscale image already accepted by valid_photo and
   a disjoint 100-by-5 output. Return the count in [0,100], or -1 on
   allocation failure without modifying output. Each result contains
   original-image left, top, right, bottom and probability. The caller
   must independently decode candidates before accepting any payload. */
static int int_weChatDetection_any_detect_code_x_x_int_x(
    const uint8_t *prm_weChatDetection_call_bor_u8_ptrC_in_grayscale_byte, int prm_weChatDetection_call_x_int_val_len_width_px, int prm_weChatDetection_call_x_int_val_len_height_px, float prm_weChatDetection_call_bor_flt_ptrArr5_out_candidate_x[100][5]) {
    static const int loc_weChatDetection_any_own_int_arr6C_in_blockCount_elem[6] = {4, 8, 4, 2, 2, 2};
    const float loc_weChatDetection_call_x_flt_cnst_stat_imageScale_x = fminf(1.0f, sqrtf(160000.0f / (prm_weChatDetection_call_x_int_val_len_width_px * prm_weChatDetection_call_x_int_val_len_height_px)));
    const int loc_weChatDetection_call_x_int_cnst_len_sampleWidth_px = (int)(prm_weChatDetection_call_x_int_val_len_width_px * loc_weChatDetection_call_x_flt_cnst_stat_imageScale_x);
    const int loc_weChatDetection_call_x_int_cnst_len_sampleHeight_px = (int)(prm_weChatDetection_call_x_int_val_len_height_px * loc_weChatDetection_call_x_flt_cnst_stat_imageScale_x);
    const int loc_weChatDetection_call_x_int_cnst_len_convolutionWidth_px = (loc_weChatDetection_call_x_int_cnst_len_sampleWidth_px + 1) / 2;
    const int loc_weChatDetection_call_x_int_cnst_len_convolutionHeight_px = (loc_weChatDetection_call_x_int_cnst_len_sampleHeight_px + 1) / 2;
    int loc_weChatDetection_call_x_int_val_len_currentWidth_px = loc_weChatDetection_call_x_int_cnst_len_convolutionWidth_px / 2, loc_weChatDetection_call_x_int_val_len_currentHeight_px = loc_weChatDetection_call_x_int_cnst_len_convolutionHeight_px / 2;
    if (!loc_weChatDetection_call_x_int_val_len_currentWidth_px || !loc_weChatDetection_call_x_int_val_len_currentHeight_px) return 0; /* The pooling grid has no output. */

    /* Two alternating feature tensors and one reduced tensor. Each
       downsampling stage halves the grid, rounding up. */
    int loc_weChatDetection_call_x_int_val_len_featureWidth_px = loc_weChatDetection_call_x_int_val_len_currentWidth_px, loc_weChatDetection_call_x_int_val_len_featureHeight_px = loc_weChatDetection_call_x_int_val_len_currentHeight_px;
    int loc_weChatDetection_call_x_int_val_cap_feature_elem = loc_weChatDetection_call_x_int_val_len_currentWidth_px * loc_weChatDetection_call_x_int_val_len_currentHeight_px * 24;
    int loc_weChatDetection_call_x_int_val_cap_reduction_elem = loc_weChatDetection_call_x_int_val_len_currentWidth_px * loc_weChatDetection_call_x_int_val_len_currentHeight_px * 16;
    for (int loc_weChatDetection_call_x_int_val_idx_stage_elem = 3; loc_weChatDetection_call_x_int_val_idx_stage_elem <= 4; ++loc_weChatDetection_call_x_int_val_idx_stage_elem) {
        loc_weChatDetection_call_x_int_val_len_featureWidth_px = (loc_weChatDetection_call_x_int_val_len_featureWidth_px + 1) / 2;
        loc_weChatDetection_call_x_int_val_len_featureHeight_px = (loc_weChatDetection_call_x_int_val_len_featureHeight_px + 1) / 2;
        const int loc_weChatDetection_call_x_int_cnst_cap_block_elem = loc_weChatDetection_call_x_int_val_len_featureWidth_px * loc_weChatDetection_call_x_int_val_len_featureHeight_px;
        loc_weChatDetection_call_x_int_val_cap_feature_elem = int_weChatDetection_any_get_maximumValue_x_x_int_elem(loc_weChatDetection_call_x_int_val_cap_feature_elem, loc_weChatDetection_call_x_int_cnst_cap_block_elem * (loc_weChatDetection_call_x_int_val_idx_stage_elem == 3 ? 64 : 128));
        loc_weChatDetection_call_x_int_val_cap_reduction_elem = int_weChatDetection_any_get_maximumValue_x_x_int_elem(loc_weChatDetection_call_x_int_val_cap_reduction_elem, loc_weChatDetection_call_x_int_cnst_cap_block_elem * 32);
    }
    const int loc_weChatDetection_call_x_int_cnst_cap_workspace_elem =
        int_weChatDetection_any_get_maximumValue_x_x_int_elem(loc_weChatDetection_call_x_int_cnst_len_convolutionWidth_px * loc_weChatDetection_call_x_int_cnst_len_convolutionHeight_px * 24, loc_weChatDetection_call_x_int_val_cap_feature_elem + loc_weChatDetection_call_x_int_val_cap_reduction_elem);
    const int loc_weChatDetection_call_x_int_cnst_cap_tensor_elem = int_weChatDetection_any_get_maximumValue_x_x_int_elem(loc_weChatDetection_call_x_int_cnst_len_sampleWidth_px * loc_weChatDetection_call_x_int_cnst_len_sampleHeight_px, loc_weChatDetection_call_x_int_val_cap_feature_elem);
    float *loc_weChatDetection_call_own_flt_ptr_stat_workspace_x = malloc(sizeof(float) * (loc_weChatDetection_call_x_int_cnst_cap_workspace_elem + loc_weChatDetection_call_x_int_cnst_cap_tensor_elem));
    if (!loc_weChatDetection_call_own_flt_ptr_stat_workspace_x) return -1;
    float *loc_weChatDetection_call_bor_flt_ptr_io_currentFeature_x = loc_weChatDetection_call_own_flt_ptr_stat_workspace_x + loc_weChatDetection_call_x_int_cnst_cap_workspace_elem;
    float *loc_weChatDetection_call_bor_flt_ptr_io_nextFeature_x = loc_weChatDetection_call_own_flt_ptr_stat_workspace_x;
    float *loc_weChatDetection_call_bor_flt_ptr_io_reduction_x = loc_weChatDetection_call_own_flt_ptr_stat_workspace_x + loc_weChatDetection_call_x_int_val_cap_feature_elem;
    int_weChatDetection_any_resize_image_x_x_void_x(prm_weChatDetection_call_bor_u8_ptrC_in_grayscale_byte, prm_weChatDetection_call_x_int_val_len_width_px, prm_weChatDetection_call_x_int_val_len_height_px, loc_weChatDetection_call_bor_flt_ptr_io_currentFeature_x, loc_weChatDetection_call_x_int_cnst_len_sampleWidth_px, loc_weChatDetection_call_x_int_cnst_len_sampleHeight_px);
    int_weChatDetection_any_extract_feature_x_x_void_x(loc_weChatDetection_call_bor_flt_ptr_io_currentFeature_x, loc_weChatDetection_call_x_int_cnst_len_sampleWidth_px, loc_weChatDetection_call_x_int_cnst_len_sampleHeight_px, loc_weChatDetection_call_bor_flt_ptr_io_nextFeature_x, loc_weChatDetection_call_x_int_cnst_len_convolutionWidth_px, loc_weChatDetection_call_x_int_cnst_len_convolutionHeight_px);
    const float *loc_weChatDetection_call_bor_flt_ptrC_in_network_x = internal_wechatDetection_anyThread_owned_float_array212336Const_input_network_x + 10 * 24;
    int loc_weChatDetection_call_x_int_val_cnt_candidate_elem = 0;
    int loc_weChatDetection_call_x_int_val_cnt_currentChannel_elem = 24;

    /* Each residual block runs reduction, depthwise filtering, expansion
       and a shortcut. Stages 6 to 8 learn the first shortcut. */
    for (int loc_weChatDetection_call_x_int_val_idx_stage_elem = 3; loc_weChatDetection_call_x_int_val_idx_stage_elem <= 8; ++loc_weChatDetection_call_x_int_val_idx_stage_elem) {
        const int loc_weChatDetection_call_x_int_cnst_cnt_intermediateChannel_elem = loc_weChatDetection_call_x_int_val_idx_stage_elem == 3 ? 16 : 32;
        const int loc_weChatDetection_call_x_int_cnst_cnt_outputChannel_elem = 4 * loc_weChatDetection_call_x_int_cnst_cnt_intermediateChannel_elem;
        const int loc_weChatDetection_call_x_int_cnst_len_dilation_px = loc_weChatDetection_call_x_int_val_idx_stage_elem < 5 ? 1 : 2;
        for (int loc_weChatDetection_call_x_int_val_idx_block_elem = 0; loc_weChatDetection_call_x_int_val_idx_block_elem < loc_weChatDetection_any_own_int_arr6C_in_blockCount_elem[loc_weChatDetection_call_x_int_val_idx_stage_elem - 3]; ++loc_weChatDetection_call_x_int_val_idx_block_elem) {
            const int loc_weChatDetection_call_x_int_cnst_len_stride_px = loc_weChatDetection_call_x_int_val_idx_block_elem == 0 && loc_weChatDetection_call_x_int_val_idx_stage_elem <= 5 ? 2 : 1;
            const int loc_weChatDetection_call_x_int_cnst_len_outputWidth_px = (loc_weChatDetection_call_x_int_val_len_currentWidth_px + loc_weChatDetection_call_x_int_cnst_len_stride_px - 1) / loc_weChatDetection_call_x_int_cnst_len_stride_px;
            const int loc_weChatDetection_call_x_int_cnst_len_outputHeight_px = (loc_weChatDetection_call_x_int_val_len_currentHeight_px + loc_weChatDetection_call_x_int_cnst_len_stride_px - 1) / loc_weChatDetection_call_x_int_cnst_len_stride_px;
            const float *loc_weChatDetection_call_bor_flt_ptrC_in_reductionWeight_x = loc_weChatDetection_call_bor_flt_ptrC_in_network_x;
            const float *loc_weChatDetection_call_bor_flt_ptrC_in_spatialWeight_x = loc_weChatDetection_call_bor_flt_ptrC_in_reductionWeight_x + (loc_weChatDetection_call_x_int_val_cnt_currentChannel_elem + 1) * loc_weChatDetection_call_x_int_cnst_cnt_intermediateChannel_elem;
            const float *loc_weChatDetection_call_bor_flt_ptrC_in_expansionWeight_x = loc_weChatDetection_call_bor_flt_ptrC_in_spatialWeight_x + 10 * loc_weChatDetection_call_x_int_cnst_cnt_intermediateChannel_elem;
            const float *loc_weChatDetection_call_bor_flt_ptrC_in_shortcutWeight_x = loc_weChatDetection_call_bor_flt_ptrC_in_expansionWeight_x + (loc_weChatDetection_call_x_int_cnst_cnt_intermediateChannel_elem + 1) * loc_weChatDetection_call_x_int_cnst_cnt_outputChannel_elem;
            loc_weChatDetection_call_bor_flt_ptrC_in_network_x = loc_weChatDetection_call_bor_flt_ptrC_in_shortcutWeight_x;
            if (loc_weChatDetection_call_x_int_val_idx_block_elem == 0 && loc_weChatDetection_call_x_int_val_idx_stage_elem >= 6) loc_weChatDetection_call_bor_flt_ptrC_in_network_x += (loc_weChatDetection_call_x_int_val_cnt_currentChannel_elem + 1) * loc_weChatDetection_call_x_int_cnst_cnt_outputChannel_elem;
            for (int loc_weChatDetection_call_x_int_val_idx_inputChannel_elem = 0; loc_weChatDetection_call_x_int_val_idx_inputChannel_elem < loc_weChatDetection_call_x_int_val_len_currentWidth_px * loc_weChatDetection_call_x_int_val_len_currentHeight_px; ++loc_weChatDetection_call_x_int_val_idx_inputChannel_elem) {
                int_weChatDetection_any_project_point_x_x_void_x(
                    loc_weChatDetection_call_bor_flt_ptr_io_currentFeature_x + loc_weChatDetection_call_x_int_val_idx_inputChannel_elem * loc_weChatDetection_call_x_int_val_cnt_currentChannel_elem, loc_weChatDetection_call_x_int_val_cnt_currentChannel_elem,
                    loc_weChatDetection_call_bor_flt_ptr_io_reduction_x + loc_weChatDetection_call_x_int_val_idx_inputChannel_elem * loc_weChatDetection_call_x_int_cnst_cnt_intermediateChannel_elem, loc_weChatDetection_call_x_int_cnst_cnt_intermediateChannel_elem, loc_weChatDetection_call_bor_flt_ptrC_in_reductionWeight_x);
            }
            int_weChatDetection_any_rectify_image_x_x_void_x(loc_weChatDetection_call_bor_flt_ptr_io_reduction_x, loc_weChatDetection_call_x_int_val_len_currentWidth_px * loc_weChatDetection_call_x_int_val_len_currentHeight_px * loc_weChatDetection_call_x_int_cnst_cnt_intermediateChannel_elem);
            for (int loc_weChatDetection_call_x_int_val_idx_row_px = 0; loc_weChatDetection_call_x_int_val_idx_row_px < loc_weChatDetection_call_x_int_cnst_len_outputHeight_px; ++loc_weChatDetection_call_x_int_val_idx_row_px) {
                for (int loc_weChatDetection_call_x_int_val_idx_column_px = 0; loc_weChatDetection_call_x_int_val_idx_column_px < loc_weChatDetection_call_x_int_cnst_len_outputWidth_px; ++loc_weChatDetection_call_x_int_val_idx_column_px) {
                    float loc_weChatDetection_call_own_flt_arr32_stat_response_x[32];
                    int_weChatDetection_any_filter_feature_x_x_void_x(
                        loc_weChatDetection_call_bor_flt_ptr_io_reduction_x, loc_weChatDetection_call_x_int_val_len_currentWidth_px, loc_weChatDetection_call_x_int_val_len_currentHeight_px,
                        loc_weChatDetection_call_x_int_val_idx_column_px * loc_weChatDetection_call_x_int_cnst_len_stride_px, loc_weChatDetection_call_x_int_val_idx_row_px * loc_weChatDetection_call_x_int_cnst_len_stride_px,
                        loc_weChatDetection_call_x_int_cnst_cnt_intermediateChannel_elem, loc_weChatDetection_call_x_int_cnst_len_dilation_px, loc_weChatDetection_call_bor_flt_ptrC_in_spatialWeight_x, loc_weChatDetection_call_own_flt_arr32_stat_response_x);
                    float *loc_weChatDetection_call_bor_flt_ptr_out_feature_x = loc_weChatDetection_call_bor_flt_ptr_io_nextFeature_x + (loc_weChatDetection_call_x_int_val_idx_row_px * loc_weChatDetection_call_x_int_cnst_len_outputWidth_px + loc_weChatDetection_call_x_int_val_idx_column_px) * loc_weChatDetection_call_x_int_cnst_cnt_outputChannel_elem;
                    int_weChatDetection_any_project_point_x_x_void_x(loc_weChatDetection_call_own_flt_arr32_stat_response_x, loc_weChatDetection_call_x_int_cnst_cnt_intermediateChannel_elem, loc_weChatDetection_call_bor_flt_ptr_out_feature_x, loc_weChatDetection_call_x_int_cnst_cnt_outputChannel_elem, loc_weChatDetection_call_bor_flt_ptrC_in_expansionWeight_x);
                    if (loc_weChatDetection_call_x_int_cnst_len_stride_px == 1) {
                        float loc_weChatDetection_call_own_flt_arr128_stat_projection_x[128];
                        const float *loc_weChatDetection_call_bor_flt_ptrC_in_residual_x = loc_weChatDetection_call_bor_flt_ptr_io_currentFeature_x + (loc_weChatDetection_call_x_int_val_idx_row_px * loc_weChatDetection_call_x_int_val_len_currentWidth_px + loc_weChatDetection_call_x_int_val_idx_column_px) * loc_weChatDetection_call_x_int_val_cnt_currentChannel_elem;
                        if (!loc_weChatDetection_call_x_int_val_idx_block_elem) {
                            int_weChatDetection_any_project_point_x_x_void_x(loc_weChatDetection_call_bor_flt_ptrC_in_residual_x, loc_weChatDetection_call_x_int_val_cnt_currentChannel_elem, loc_weChatDetection_call_own_flt_arr128_stat_projection_x, loc_weChatDetection_call_x_int_cnst_cnt_outputChannel_elem, loc_weChatDetection_call_bor_flt_ptrC_in_shortcutWeight_x);
                            loc_weChatDetection_call_bor_flt_ptrC_in_residual_x = loc_weChatDetection_call_own_flt_arr128_stat_projection_x;
                        }
                        for (int loc_weChatDetection_call_x_int_val_idx_outputChannel_elem = 0; loc_weChatDetection_call_x_int_val_idx_outputChannel_elem < loc_weChatDetection_call_x_int_cnst_cnt_outputChannel_elem; ++loc_weChatDetection_call_x_int_val_idx_outputChannel_elem)
                            loc_weChatDetection_call_bor_flt_ptr_out_feature_x[loc_weChatDetection_call_x_int_val_idx_outputChannel_elem] += loc_weChatDetection_call_bor_flt_ptrC_in_residual_x[loc_weChatDetection_call_x_int_val_idx_outputChannel_elem];
                    }
                }
            }
            int_weChatDetection_any_rectify_image_x_x_void_x(loc_weChatDetection_call_bor_flt_ptr_io_nextFeature_x, loc_weChatDetection_call_x_int_cnst_len_outputWidth_px * loc_weChatDetection_call_x_int_cnst_len_outputHeight_px * loc_weChatDetection_call_x_int_cnst_cnt_outputChannel_elem);
            float *loc_weChatDetection_call_bor_flt_ptr_stat_previousFeature_x = loc_weChatDetection_call_bor_flt_ptr_io_currentFeature_x;
            loc_weChatDetection_call_bor_flt_ptr_io_currentFeature_x = loc_weChatDetection_call_bor_flt_ptr_io_nextFeature_x;
            loc_weChatDetection_call_bor_flt_ptr_io_nextFeature_x = loc_weChatDetection_call_bor_flt_ptr_stat_previousFeature_x;
            loc_weChatDetection_call_x_int_val_len_currentWidth_px = loc_weChatDetection_call_x_int_cnst_len_outputWidth_px;
            loc_weChatDetection_call_x_int_val_len_currentHeight_px = loc_weChatDetection_call_x_int_cnst_len_outputHeight_px;
            loc_weChatDetection_call_x_int_val_cnt_currentChannel_elem = loc_weChatDetection_call_x_int_cnst_cnt_outputChannel_elem;
        }
        if (loc_weChatDetection_call_x_int_val_idx_stage_elem >= 4)
            loc_weChatDetection_call_x_int_val_cnt_candidate_elem = int_weChatDetection_any_classify_candidate_x_x_int_elem(
                loc_weChatDetection_call_bor_flt_ptr_io_currentFeature_x, loc_weChatDetection_call_x_int_val_len_currentWidth_px, loc_weChatDetection_call_x_int_val_len_currentHeight_px, loc_weChatDetection_call_x_int_val_idx_stage_elem - 4, prm_weChatDetection_call_bor_flt_ptrArr5_out_candidate_x, loc_weChatDetection_call_x_int_val_cnt_candidate_elem);
    }
    free(loc_weChatDetection_call_own_flt_ptr_stat_workspace_x);
    return int_weChatDetection_any_suppress_duplicate_x_x_int_elem(prm_weChatDetection_call_bor_flt_ptrArr5_out_candidate_x, loc_weChatDetection_call_x_int_val_cnt_candidate_elem, prm_weChatDetection_call_x_int_val_len_width_px, prm_weChatDetection_call_x_int_val_len_height_px, loc_weChatDetection_call_x_int_cnst_len_sampleWidth_px, loc_weChatDetection_call_x_int_cnst_len_sampleHeight_px);
}
