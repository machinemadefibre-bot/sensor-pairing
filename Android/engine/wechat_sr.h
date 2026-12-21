#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "wechat_sr_weights.h"

/* The model uses a 0.05 negative slope after each learned spatial or
   channel projection except the final residual reconstruction. */
static inline float internal_wechatSuperResolution_anyThread_x_float_function_result_activate_x(float parameter_wechatSuperResolution_callerThread_x_float_value_input_activation_x) {
    return parameter_wechatSuperResolution_callerThread_x_float_value_input_activation_x < 0.0f ? parameter_wechatSuperResolution_callerThread_x_float_value_input_activation_x * 0.05f : parameter_wechatSuperResolution_callerThread_x_float_value_input_activation_x;
}

/* Input-major weights make all output lanes independent. */
static inline void internal_wechatSuperResolution_anyThread_x_void_function_result_project_x(
    const float *parameter_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_feature_x, int parameter_wechatSuperResolution_callerThread_x_int_value_count_inputChannel_element,
    float *restrict parameter_wechatSuperResolution_callerThread_borrowed_float_restrictPtr_output_feature_x, int parameter_wechatSuperResolution_callerThread_x_int_value_count_outputChannel_element,
    const float *parameter_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_weight_x, const float *parameter_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_bias_x) {
    memcpy(parameter_wechatSuperResolution_callerThread_borrowed_float_restrictPtr_output_feature_x, parameter_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_bias_x, sizeof(float) * parameter_wechatSuperResolution_callerThread_x_int_value_count_outputChannel_element);
    for (int local_wechatSuperResolution_callerThread_x_int_value_index_inputChannel_element = 0; local_wechatSuperResolution_callerThread_x_int_value_index_inputChannel_element < parameter_wechatSuperResolution_callerThread_x_int_value_count_inputChannel_element; ++local_wechatSuperResolution_callerThread_x_int_value_index_inputChannel_element) {
        for (int local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element = 0; local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element < parameter_wechatSuperResolution_callerThread_x_int_value_count_outputChannel_element; ++local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element)
            parameter_wechatSuperResolution_callerThread_borrowed_float_restrictPtr_output_feature_x[local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element] += parameter_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_feature_x[local_wechatSuperResolution_callerThread_x_int_value_index_inputChannel_element] * parameter_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_weight_x[local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element];
        parameter_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_weight_x += parameter_wechatSuperResolution_callerThread_x_int_value_count_outputChannel_element;
    }
    for (int local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element = 0; local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element < parameter_wechatSuperResolution_callerThread_x_int_value_count_outputChannel_element; ++local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element)
        parameter_wechatSuperResolution_callerThread_borrowed_float_restrictPtr_output_feature_x[local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element] = internal_wechatSuperResolution_anyThread_x_float_function_result_activate_x(parameter_wechatSuperResolution_callerThread_borrowed_float_restrictPtr_output_feature_x[local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element]);
}

struct tag_wechatSuperResolution_anyThread_x_structFeature_value_state_feature_x {
    float member_wechatSuperResolution_callerThread_owned_float_array96_state_concatenation_x[96];
    float member_wechatSuperResolution_callerThread_owned_float_array2Array8_state_reduction_x[2][8];
    float member_wechatSuperResolution_callerThread_owned_float_array32_state_projection_x[32];
};

/* Each dense block appends 32 planes to the running concatenation. */
static inline void internal_wechatSuperResolution_anyThread_x_void_function_result_expand_x(
    struct tag_wechatSuperResolution_anyThread_x_structFeature_value_state_feature_x *parameter_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_feature_x,
    const struct tag_wechatSuperResolution_anyThread_x_structFeature_value_state_feature_x *parameter_wechatSuperResolution_callerThread_borrowed_structFeature_ptrConst_input_upperRow_x,
    const struct tag_wechatSuperResolution_anyThread_x_structFeature_value_state_feature_x *parameter_wechatSuperResolution_callerThread_borrowed_structFeature_ptrConst_input_lowerRow_x,
    int parameter_wechatSuperResolution_callerThread_x_int_value_index_block_element,
    const float *parameter_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_weight_x, const float *parameter_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_bias_x,
    const float *parameter_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_expansionWeight_x, const float *parameter_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_expansionBias_x) {
    float local_wechatSuperResolution_callerThread_owned_float_array8_state_response_x[8];
    memcpy(local_wechatSuperResolution_callerThread_owned_float_array8_state_response_x, parameter_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_bias_x, sizeof local_wechatSuperResolution_callerThread_owned_float_array8_state_response_x);
    for (int local_wechatSuperResolution_callerThread_x_int_value_index_kernelRow_element = 0; local_wechatSuperResolution_callerThread_x_int_value_index_kernelRow_element < 3; ++local_wechatSuperResolution_callerThread_x_int_value_index_kernelRow_element) {
        const struct tag_wechatSuperResolution_anyThread_x_structFeature_value_state_feature_x *local_wechatSuperResolution_callerThread_borrowed_structFeature_ptrConst_input_row_x =
            local_wechatSuperResolution_callerThread_x_int_value_index_kernelRow_element == 0 ? parameter_wechatSuperResolution_callerThread_borrowed_structFeature_ptrConst_input_upperRow_x : (local_wechatSuperResolution_callerThread_x_int_value_index_kernelRow_element == 1 ? parameter_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_feature_x : parameter_wechatSuperResolution_callerThread_borrowed_structFeature_ptrConst_input_lowerRow_x);
        for (int local_wechatSuperResolution_callerThread_x_int_value_index_kernelColumn_element = -1; local_wechatSuperResolution_callerThread_x_int_value_index_kernelColumn_element <= 1; ++local_wechatSuperResolution_callerThread_x_int_value_index_kernelColumn_element) {
            const float *local_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_kernel_x = local_wechatSuperResolution_callerThread_borrowed_structFeature_ptrConst_input_row_x[local_wechatSuperResolution_callerThread_x_int_value_index_kernelColumn_element].member_wechatSuperResolution_callerThread_owned_float_array2Array8_state_reduction_x[parameter_wechatSuperResolution_callerThread_x_int_value_index_block_element];
            for (int local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element = 0; local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element < 8; ++local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element)
                local_wechatSuperResolution_callerThread_owned_float_array8_state_response_x[local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element] += local_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_kernel_x[local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element] * parameter_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_weight_x[local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element];
            parameter_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_weight_x += 8;
        }
    }
    for (int local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element = 0; local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element < 8; ++local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element)
        local_wechatSuperResolution_callerThread_owned_float_array8_state_response_x[local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element] = internal_wechatSuperResolution_anyThread_x_float_function_result_activate_x(local_wechatSuperResolution_callerThread_owned_float_array8_state_response_x[local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element]);
    internal_wechatSuperResolution_anyThread_x_void_function_result_project_x(local_wechatSuperResolution_callerThread_owned_float_array8_state_response_x, 8,
        parameter_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_feature_x->member_wechatSuperResolution_callerThread_owned_float_array96_state_concatenation_x + 32 * (1 + parameter_wechatSuperResolution_callerThread_x_int_value_index_block_element), 32,
        parameter_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_expansionWeight_x, parameter_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_expansionBias_x);
}

/* The caller supplies positive W,H with W*H < 160*160, as in WeChat's
   small-patch branch. Borrow two separate packed grayscale arrays of
   W*H and (2W-1)*(2H-1) bytes. Return zero on allocation failure, leaving
   the destination untouched. Four rows include an immutable zero halo. */
static int internal_wechatSuperResolution_anyThread_x_int_function_result_enhance_x(
    const uint8_t *parameter_wechatSuperResolution_callerThread_borrowed_uint8T_ptrConst_input_grayscale_byte, int parameter_wechatSuperResolution_callerThread_x_int_value_length_width_pixel, int parameter_wechatSuperResolution_callerThread_x_int_value_length_height_pixel,
    uint8_t *parameter_wechatSuperResolution_callerThread_borrowed_uint8T_ptr_output_grayscale_byte) {
    const int local_wechatSuperResolution_callerThread_x_int_const_length_stride_pixel = parameter_wechatSuperResolution_callerThread_x_int_value_length_width_pixel + 2;
    struct tag_wechatSuperResolution_anyThread_x_structFeature_value_state_feature_x *local_wechatSuperResolution_callerThread_owned_structFeature_ptr_state_buffer_x = calloc(4 * local_wechatSuperResolution_callerThread_x_int_const_length_stride_pixel, sizeof *local_wechatSuperResolution_callerThread_owned_structFeature_ptr_state_buffer_x);
    if (!local_wechatSuperResolution_callerThread_owned_structFeature_ptr_state_buffer_x) return 0;
    struct tag_wechatSuperResolution_anyThread_x_structFeature_value_state_feature_x *local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_input_zeroRow_x = local_wechatSuperResolution_callerThread_owned_structFeature_ptr_state_buffer_x + 3 * local_wechatSuperResolution_callerThread_x_int_const_length_stride_pixel + 1;

    /* Pipeline one initial convolution, two spatial blocks and one
       residual output. Each block lags the preceding one by one row. */
    for (int local_wechatSuperResolution_callerThread_x_int_value_index_scanRow_pixel = 0; local_wechatSuperResolution_callerThread_x_int_value_index_scanRow_pixel < parameter_wechatSuperResolution_callerThread_x_int_value_length_height_pixel + 2; ++local_wechatSuperResolution_callerThread_x_int_value_index_scanRow_pixel) {
        struct tag_wechatSuperResolution_anyThread_x_structFeature_value_state_feature_x *local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_oldestRow_x = local_wechatSuperResolution_callerThread_owned_structFeature_ptr_state_buffer_x + (local_wechatSuperResolution_callerThread_x_int_value_index_scanRow_pixel % 3) * local_wechatSuperResolution_callerThread_x_int_const_length_stride_pixel + 1;
        struct tag_wechatSuperResolution_anyThread_x_structFeature_value_state_feature_x *local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_currentRow_x = local_wechatSuperResolution_callerThread_x_int_value_index_scanRow_pixel < parameter_wechatSuperResolution_callerThread_x_int_value_length_height_pixel ? local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_oldestRow_x : local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_input_zeroRow_x;
        struct tag_wechatSuperResolution_anyThread_x_structFeature_value_state_feature_x *local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_previousRow_x =
            local_wechatSuperResolution_callerThread_x_int_value_index_scanRow_pixel > 0 && local_wechatSuperResolution_callerThread_x_int_value_index_scanRow_pixel <= parameter_wechatSuperResolution_callerThread_x_int_value_length_height_pixel ?
            local_wechatSuperResolution_callerThread_owned_structFeature_ptr_state_buffer_x + ((local_wechatSuperResolution_callerThread_x_int_value_index_scanRow_pixel + 2) % 3) * local_wechatSuperResolution_callerThread_x_int_const_length_stride_pixel + 1 : local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_input_zeroRow_x;
        struct tag_wechatSuperResolution_anyThread_x_structFeature_value_state_feature_x *local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_earlierRow_x =
            local_wechatSuperResolution_callerThread_x_int_value_index_scanRow_pixel >= 2 ? local_wechatSuperResolution_callerThread_owned_structFeature_ptr_state_buffer_x + ((local_wechatSuperResolution_callerThread_x_int_value_index_scanRow_pixel + 1) % 3) * local_wechatSuperResolution_callerThread_x_int_const_length_stride_pixel + 1 : local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_input_zeroRow_x;

        if (local_wechatSuperResolution_callerThread_x_int_value_index_scanRow_pixel < parameter_wechatSuperResolution_callerThread_x_int_value_length_height_pixel) {
            for (int local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel = 0; local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel < parameter_wechatSuperResolution_callerThread_x_int_value_length_width_pixel; ++local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel) {
                float local_wechatSuperResolution_callerThread_owned_float_array9_state_neighborhood_x[9] = {0};
                for (int local_wechatSuperResolution_callerThread_x_int_value_index_kernelRow_element = 0; local_wechatSuperResolution_callerThread_x_int_value_index_kernelRow_element < 3; ++local_wechatSuperResolution_callerThread_x_int_value_index_kernelRow_element) {
                    const int local_wechatSuperResolution_callerThread_x_int_const_index_inputRow_pixel = local_wechatSuperResolution_callerThread_x_int_value_index_scanRow_pixel + local_wechatSuperResolution_callerThread_x_int_value_index_kernelRow_element - 1;
                    if ((unsigned)local_wechatSuperResolution_callerThread_x_int_const_index_inputRow_pixel >= (unsigned)parameter_wechatSuperResolution_callerThread_x_int_value_length_height_pixel) continue;
                    for (int local_wechatSuperResolution_callerThread_x_int_value_index_kernelColumn_element = 0; local_wechatSuperResolution_callerThread_x_int_value_index_kernelColumn_element < 3; ++local_wechatSuperResolution_callerThread_x_int_value_index_kernelColumn_element) {
                        const int local_wechatSuperResolution_callerThread_x_int_const_index_inputColumn_pixel = local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel + local_wechatSuperResolution_callerThread_x_int_value_index_kernelColumn_element - 1;
                        if ((unsigned)local_wechatSuperResolution_callerThread_x_int_const_index_inputColumn_pixel < (unsigned)parameter_wechatSuperResolution_callerThread_x_int_value_length_width_pixel)
                            local_wechatSuperResolution_callerThread_owned_float_array9_state_neighborhood_x[3 * local_wechatSuperResolution_callerThread_x_int_value_index_kernelRow_element + local_wechatSuperResolution_callerThread_x_int_value_index_kernelColumn_element] =
                                parameter_wechatSuperResolution_callerThread_borrowed_uint8T_ptrConst_input_grayscale_byte[local_wechatSuperResolution_callerThread_x_int_const_index_inputRow_pixel * parameter_wechatSuperResolution_callerThread_x_int_value_length_width_pixel + local_wechatSuperResolution_callerThread_x_int_const_index_inputColumn_pixel] * (1.0f / 255.0f);
                    }
                }
                internal_wechatSuperResolution_anyThread_x_void_function_result_project_x(local_wechatSuperResolution_callerThread_owned_float_array9_state_neighborhood_x, 9,
                    local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_currentRow_x[local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel].member_wechatSuperResolution_callerThread_owned_float_array96_state_concatenation_x, 32,
                    internal_wechatSuperResolution_anyThread_owned_float_array288Const_input_initialWeight_x,
                    internal_wechatSuperResolution_anyThread_owned_float_array32Const_input_initialBias_x);
                internal_wechatSuperResolution_anyThread_x_void_function_result_project_x(
                    local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_currentRow_x[local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel].member_wechatSuperResolution_callerThread_owned_float_array96_state_concatenation_x, 32,
                    local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_currentRow_x[local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel].member_wechatSuperResolution_callerThread_owned_float_array2Array8_state_reduction_x[0], 8,
                    internal_wechatSuperResolution_anyThread_owned_float_array256Const_input_firstReductionWeight_x,
                    internal_wechatSuperResolution_anyThread_owned_float_array8Const_input_firstReductionBias_x);
            }
        }

        if (local_wechatSuperResolution_callerThread_x_int_value_index_scanRow_pixel > 0 && local_wechatSuperResolution_callerThread_x_int_value_index_scanRow_pixel <= parameter_wechatSuperResolution_callerThread_x_int_value_length_height_pixel) {
            for (int local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel = 0; local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel < parameter_wechatSuperResolution_callerThread_x_int_value_length_width_pixel; ++local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel) {
                internal_wechatSuperResolution_anyThread_x_void_function_result_expand_x(
                    local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_previousRow_x + local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel, local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_earlierRow_x + local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel, local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_currentRow_x + local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel, 0,
                    internal_wechatSuperResolution_anyThread_owned_float_array72Const_input_firstSpatialWeight_x,
                    internal_wechatSuperResolution_anyThread_owned_float_array8Const_input_firstSpatialBias_x,
                    internal_wechatSuperResolution_anyThread_owned_float_array256Const_input_firstExpansionWeight_x,
                    internal_wechatSuperResolution_anyThread_owned_float_array32Const_input_firstExpansionBias_x);
                internal_wechatSuperResolution_anyThread_x_void_function_result_project_x(
                    local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_previousRow_x[local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel].member_wechatSuperResolution_callerThread_owned_float_array96_state_concatenation_x, 64,
                    local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_previousRow_x[local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel].member_wechatSuperResolution_callerThread_owned_float_array2Array8_state_reduction_x[1], 8,
                    internal_wechatSuperResolution_anyThread_owned_float_array512Const_input_secondReductionWeight_x,
                    internal_wechatSuperResolution_anyThread_owned_float_array8Const_input_secondReductionBias_x);
            }
        }

        if (local_wechatSuperResolution_callerThread_x_int_value_index_scanRow_pixel < 2) continue;
        for (int local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel = 0; local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel < parameter_wechatSuperResolution_callerThread_x_int_value_length_width_pixel; ++local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel) {
            internal_wechatSuperResolution_anyThread_x_void_function_result_expand_x(
                local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_earlierRow_x + local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel,
                (local_wechatSuperResolution_callerThread_x_int_value_index_scanRow_pixel == 2 ? local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_input_zeroRow_x : local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_oldestRow_x) + local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel,
                local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_previousRow_x + local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel, 1,
                internal_wechatSuperResolution_anyThread_owned_float_array72Const_input_secondSpatialWeight_x,
                internal_wechatSuperResolution_anyThread_owned_float_array8Const_input_secondSpatialBias_x,
                internal_wechatSuperResolution_anyThread_owned_float_array256Const_input_secondExpansionWeight_x,
                internal_wechatSuperResolution_anyThread_owned_float_array32Const_input_secondExpansionBias_x);
            internal_wechatSuperResolution_anyThread_x_void_function_result_project_x(
                local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_earlierRow_x[local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel].member_wechatSuperResolution_callerThread_owned_float_array96_state_concatenation_x, 96,
                local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_earlierRow_x[local_wechatSuperResolution_callerThread_x_int_value_index_column_pixel].member_wechatSuperResolution_callerThread_owned_float_array32_state_projection_x, 32,
                internal_wechatSuperResolution_anyThread_owned_float_array3072Const_input_projectionWeight_x,
                internal_wechatSuperResolution_anyThread_owned_float_array32Const_input_projectionBias_x);
        }

        /* Transposed 3x3, stride 2, padding 1. Only taps of matching
           parity contribute. The second branch is cropped top-left
           nearest-neighbor replication of the original input. */
        const int local_wechatSuperResolution_callerThread_x_int_const_index_row_pixel = local_wechatSuperResolution_callerThread_x_int_value_index_scanRow_pixel - 2;
        for (int local_wechatSuperResolution_callerThread_x_int_value_index_outputRow_pixel = 2 * local_wechatSuperResolution_callerThread_x_int_const_index_row_pixel - (local_wechatSuperResolution_callerThread_x_int_const_index_row_pixel != 0); local_wechatSuperResolution_callerThread_x_int_value_index_outputRow_pixel <= 2 * local_wechatSuperResolution_callerThread_x_int_const_index_row_pixel; ++local_wechatSuperResolution_callerThread_x_int_value_index_outputRow_pixel) {
            for (int local_wechatSuperResolution_callerThread_x_int_value_index_outputColumn_pixel = 0; local_wechatSuperResolution_callerThread_x_int_value_index_outputColumn_pixel < 2 * parameter_wechatSuperResolution_callerThread_x_int_value_length_width_pixel - 1; ++local_wechatSuperResolution_callerThread_x_int_value_index_outputColumn_pixel) {
                float local_wechatSuperResolution_callerThread_owned_float_array32_state_upsampling_x[32];
                memcpy(local_wechatSuperResolution_callerThread_owned_float_array32_state_upsampling_x, internal_wechatSuperResolution_anyThread_owned_float_array32Const_input_upsamplingBias_x, sizeof local_wechatSuperResolution_callerThread_owned_float_array32_state_upsampling_x);
                for (int local_wechatSuperResolution_callerThread_x_int_value_index_kernelRow_element = 1 - (local_wechatSuperResolution_callerThread_x_int_value_index_outputRow_pixel & 1); local_wechatSuperResolution_callerThread_x_int_value_index_kernelRow_element <= 2; local_wechatSuperResolution_callerThread_x_int_value_index_kernelRow_element += 2) {
                    const struct tag_wechatSuperResolution_anyThread_x_structFeature_value_state_feature_x *local_wechatSuperResolution_callerThread_borrowed_structFeature_ptrConst_input_row_x =
                        local_wechatSuperResolution_callerThread_x_int_value_index_kernelRow_element == 2 ? local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_oldestRow_x : local_wechatSuperResolution_callerThread_borrowed_structFeature_ptr_inputOutput_earlierRow_x;
                    for (int local_wechatSuperResolution_callerThread_x_int_value_index_kernelColumn_element = 1 - (local_wechatSuperResolution_callerThread_x_int_value_index_outputColumn_pixel & 1); local_wechatSuperResolution_callerThread_x_int_value_index_kernelColumn_element <= 2; local_wechatSuperResolution_callerThread_x_int_value_index_kernelColumn_element += 2) {
                        const float *local_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_projection_x =
                            local_wechatSuperResolution_callerThread_borrowed_structFeature_ptrConst_input_row_x[(local_wechatSuperResolution_callerThread_x_int_value_index_outputColumn_pixel + 1 - local_wechatSuperResolution_callerThread_x_int_value_index_kernelColumn_element) / 2].member_wechatSuperResolution_callerThread_owned_float_array32_state_projection_x;
                        const float *local_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_upsamplingWeight_x =
                            internal_wechatSuperResolution_anyThread_owned_float_array288Const_input_upsamplingWeight_x + (3 * local_wechatSuperResolution_callerThread_x_int_value_index_kernelRow_element + local_wechatSuperResolution_callerThread_x_int_value_index_kernelColumn_element) * 32;
                        for (int local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element = 0; local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element < 32; ++local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element)
                            local_wechatSuperResolution_callerThread_owned_float_array32_state_upsampling_x[local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element] += local_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_projection_x[local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element] * local_wechatSuperResolution_callerThread_borrowed_float_ptrConst_input_upsamplingWeight_x[local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element];
                    }
                }
                float local_wechatSuperResolution_callerThread_x_float_value_result_residual_x = internal_wechatSuperResolution_anyThread_owned_float_array1Const_input_reconstructionBias_x[0];
                for (int local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element = 0; local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element < 32; ++local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element)
                    local_wechatSuperResolution_callerThread_x_float_value_result_residual_x += internal_wechatSuperResolution_anyThread_x_float_function_result_activate_x(local_wechatSuperResolution_callerThread_owned_float_array32_state_upsampling_x[local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element]) *
                        internal_wechatSuperResolution_anyThread_owned_float_array32Const_input_reconstructionWeight_x[local_wechatSuperResolution_callerThread_x_int_value_index_outputChannel_element];
                const float local_wechatSuperResolution_callerThread_x_float_const_input_source_x =
                    parameter_wechatSuperResolution_callerThread_borrowed_uint8T_ptrConst_input_grayscale_byte[(local_wechatSuperResolution_callerThread_x_int_value_index_outputRow_pixel / 2) * parameter_wechatSuperResolution_callerThread_x_int_value_length_width_pixel + local_wechatSuperResolution_callerThread_x_int_value_index_outputColumn_pixel / 2] * (1.0f / 255.0f);
                const float local_wechatSuperResolution_callerThread_x_float_const_result_grayscale_x = (local_wechatSuperResolution_callerThread_x_float_const_input_source_x + local_wechatSuperResolution_callerThread_x_float_value_result_residual_x) * 255.0f;
                *parameter_wechatSuperResolution_callerThread_borrowed_uint8T_ptr_output_grayscale_byte++ = local_wechatSuperResolution_callerThread_x_float_const_result_grayscale_x <= 0.0f ? 0 :
                    (local_wechatSuperResolution_callerThread_x_float_const_result_grayscale_x >= 255.0f ? 255 : (uint8_t)local_wechatSuperResolution_callerThread_x_float_const_result_grayscale_x);
            }
        }
    }
    free(local_wechatSuperResolution_callerThread_owned_structFeature_ptr_state_buffer_x);
    return 1;
}

