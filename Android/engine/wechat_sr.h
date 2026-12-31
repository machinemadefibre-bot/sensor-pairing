#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "convolution.h"
#include "wechat_sr_weights.h"

/* The model uses a 0.05 negative slope after each learned spatial or
   channel projection except the final residual reconstruction. */
static inline float weChatSuperResolution_activate_feature(float activation) {
    return activation < 0.0f ? activation * 0.05f : activation;
}

#if defined(__wasm_simd128__)
static inline void weChatSuperResolution_project_channel(const float *bor_inputFeature,
                                                         int inputChannelCount_elem,
                                                         float *restrict bor_outputFeature,
                                                         int outputChannelCount_elem, const float *bor_weight,
                                                         const float *bor_bias) {
    if (outputChannelCount_elem == 8) {
        convolution_project_tile(bor_inputFeature, inputChannelCount_elem, bor_outputFeature,
                                 outputChannelCount_elem, bor_weight, bor_bias, 2);
        return;
    }
    for (int outputChannelIndex_elem = 0; outputChannelIndex_elem < outputChannelCount_elem;
         outputChannelIndex_elem += 16)
        convolution_project_tile(bor_inputFeature, inputChannelCount_elem,
                                 bor_outputFeature + outputChannelIndex_elem, outputChannelCount_elem,
                                 bor_weight + outputChannelIndex_elem, bor_bias + outputChannelIndex_elem, 4);
}
#endif

/* Input-major weights make all output lanes independent. */
static inline void weChatSuperResolution_project_feature(const float *bor_inputFeature,
                                                         int inputChannelCount_elem,
                                                         float *restrict bor_outputFeature,
                                                         int outputChannelCount_elem, const float *bor_weight,
                                                         const float *bor_bias) {
#if defined(__wasm_simd128__)
    weChatSuperResolution_project_channel(bor_inputFeature, inputChannelCount_elem, bor_outputFeature,
                                          outputChannelCount_elem, bor_weight, bor_bias);
#else
    memcpy(bor_outputFeature, bor_bias, sizeof(float) * outputChannelCount_elem);
    for (int inputChannelIndex_elem = 0; inputChannelIndex_elem < inputChannelCount_elem;
         ++inputChannelIndex_elem) {
        for (int outputChannelIndex_elem = 0; outputChannelIndex_elem < outputChannelCount_elem;
             ++outputChannelIndex_elem)
            bor_outputFeature[outputChannelIndex_elem] +=
                bor_inputFeature[inputChannelIndex_elem] * bor_weight[outputChannelIndex_elem];
        bor_weight += outputChannelCount_elem;
    }
#endif
    for (int outputChannelIndex_elem = 0; outputChannelIndex_elem < outputChannelCount_elem;
         ++outputChannelIndex_elem)
        bor_outputFeature[outputChannelIndex_elem] =
            weChatSuperResolution_activate_feature(bor_outputFeature[outputChannelIndex_elem]);
}

struct weChatSuperResolution_feature {
    float own_concatenation[96];
    float own_reduction[2][8];
    float own_projection[32];
};

/* Each dense block appends 32 planes to the running concatenation. */
static inline void
weChatSuperResolution_expand_feature(struct weChatSuperResolution_feature *bor_feature,
                                     const struct weChatSuperResolution_feature *bor_upperRow,
                                     const struct weChatSuperResolution_feature *bor_lowerRow,
                                     int blockIndex_elem, const float *bor_weight, const float *bor_bias,
                                     const float *bor_expansionWeight, const float *bor_expansionBias) {
    float own_response[8];
    memcpy(own_response, bor_bias, sizeof own_response);
    for (int kernelRowIndex_elem = 0; kernelRowIndex_elem < 3; ++kernelRowIndex_elem) {
        const struct weChatSuperResolution_feature *bor_row =
            kernelRowIndex_elem == 0 ? bor_upperRow : (kernelRowIndex_elem == 1 ? bor_feature : bor_lowerRow);
        for (int kernelColumnIndex_elem = -1; kernelColumnIndex_elem <= 1; ++kernelColumnIndex_elem) {
            const float *bor_kernel = bor_row[kernelColumnIndex_elem].own_reduction[blockIndex_elem];
#if defined(__wasm_simd128__)
            convolution_update_depthwiseResponse_inPl(bor_kernel, bor_weight, own_response, 8);
#else
            for (int outputChannelIndex_elem = 0; outputChannelIndex_elem < 8; ++outputChannelIndex_elem)
                own_response[outputChannelIndex_elem] +=
                    bor_kernel[outputChannelIndex_elem] * bor_weight[outputChannelIndex_elem];
#endif
            bor_weight += 8;
        }
    }
    for (int outputChannelIndex_elem = 0; outputChannelIndex_elem < 8; ++outputChannelIndex_elem)
        own_response[outputChannelIndex_elem] =
            weChatSuperResolution_activate_feature(own_response[outputChannelIndex_elem]);
    weChatSuperResolution_project_feature(own_response, 8,
                                          bor_feature->own_concatenation + 32 * (1 + blockIndex_elem), 32,
                                          bor_expansionWeight, bor_expansionBias);
}

/* The caller supplies positive W,H with W*H < 160*160, as in WeChat's
   small-patch branch. Borrow two separate packed grayscale arrays of
   W*H and (2W-1)*(2H-1) bytes. Return zero on allocation failure, leaving
   the destination untouched. Four rows include an immutable zero halo. */
static int weChatSuperResolution_enhance_image(const uint8_t *bor_inputGrayscale_byte, int width_px,
                                               int height_px, uint8_t *bor_outputGrayscale_byte) {
    const int stride_px = width_px + 2;
    struct weChatSuperResolution_feature *own_buffer = calloc(4 * stride_px, sizeof *own_buffer);
    if (!own_buffer)
        return 0;
    struct weChatSuperResolution_feature *bor_zeroRow = own_buffer + 3 * stride_px + 1;

    /* Pipeline one initial convolution, two spatial blocks and one
       residual output. Each block lags the preceding one by one row. */
    for (int scanRow_px = 0; scanRow_px < height_px + 2; ++scanRow_px) {
        struct weChatSuperResolution_feature *bor_oldestRow = own_buffer + (scanRow_px % 3) * stride_px + 1;
        struct weChatSuperResolution_feature *bor_currentRow =
            scanRow_px < height_px ? bor_oldestRow : bor_zeroRow;
        struct weChatSuperResolution_feature *bor_previousRow =
            scanRow_px > 0 && scanRow_px <= height_px ? own_buffer + ((scanRow_px + 2) % 3) * stride_px + 1
                                                      : bor_zeroRow;
        struct weChatSuperResolution_feature *bor_earlierRow =
            scanRow_px >= 2 ? own_buffer + ((scanRow_px + 1) % 3) * stride_px + 1 : bor_zeroRow;

        if (scanRow_px < height_px) {
            for (int column_px = 0; column_px < width_px; ++column_px) {
                float own_neighborhood[9] = {0};
                for (int kernelRowIndex_elem = 0; kernelRowIndex_elem < 3; ++kernelRowIndex_elem) {
                    const int inputRow_px = scanRow_px + kernelRowIndex_elem - 1;
                    if ((unsigned)inputRow_px >= (unsigned)height_px)
                        continue;
                    for (int kernelColumnIndex_elem = 0; kernelColumnIndex_elem < 3;
                         ++kernelColumnIndex_elem) {
                        const int inputColumn_px = column_px + kernelColumnIndex_elem - 1;
                        if ((unsigned)inputColumn_px < (unsigned)width_px)
                            own_neighborhood[3 * kernelRowIndex_elem + kernelColumnIndex_elem] =
                                bor_inputGrayscale_byte[inputRow_px * width_px + inputColumn_px] *
                                (1.0f / 255.0f);
                    }
                }
                weChatSuperResolution_project_feature(
                    own_neighborhood, 9, bor_currentRow[column_px].own_concatenation, 32,
                    weChatSuperResolution_own_initialWeight, weChatSuperResolution_own_initialBias);
                weChatSuperResolution_project_feature(bor_currentRow[column_px].own_concatenation, 32,
                                                      bor_currentRow[column_px].own_reduction[0], 8,
                                                      weChatSuperResolution_own_firstReductionWeight,
                                                      weChatSuperResolution_own_firstReductionBias);
            }
        }

        if (scanRow_px > 0 && scanRow_px <= height_px) {
            for (int column_px = 0; column_px < width_px; ++column_px) {
                weChatSuperResolution_expand_feature(
                    bor_previousRow + column_px, bor_earlierRow + column_px, bor_currentRow + column_px, 0,
                    weChatSuperResolution_own_firstSpatialWeight, weChatSuperResolution_own_firstSpatialBias,
                    weChatSuperResolution_own_firstExpansionWeight,
                    weChatSuperResolution_own_firstExpansionBias);
                weChatSuperResolution_project_feature(bor_previousRow[column_px].own_concatenation, 64,
                                                      bor_previousRow[column_px].own_reduction[1], 8,
                                                      weChatSuperResolution_own_secondReductionWeight,
                                                      weChatSuperResolution_own_secondReductionBias);
            }
        }

        if (scanRow_px < 2)
            continue;
        for (int column_px = 0; column_px < width_px; ++column_px) {
            weChatSuperResolution_expand_feature(
                bor_earlierRow + column_px, (scanRow_px == 2 ? bor_zeroRow : bor_oldestRow) + column_px,
                bor_previousRow + column_px, 1, weChatSuperResolution_own_secondSpatialWeight,
                weChatSuperResolution_own_secondSpatialBias, weChatSuperResolution_own_secondExpansionWeight,
                weChatSuperResolution_own_secondExpansionBias);
            weChatSuperResolution_project_feature(
                bor_earlierRow[column_px].own_concatenation, 96, bor_earlierRow[column_px].own_projection, 32,
                weChatSuperResolution_own_projectionWeight, weChatSuperResolution_own_projectionBias);
        }

        /* Transposed 3x3, stride 2, padding 1. Only taps of matching
           parity contribute. The second branch is cropped top-left
           nearest-neighbor replication of the original input. */
        const int row_px = scanRow_px - 2;
        for (int outputRow_px = 2 * row_px - (row_px != 0); outputRow_px <= 2 * row_px; ++outputRow_px) {
            for (int outputColumn_px = 0; outputColumn_px < 2 * width_px - 1; ++outputColumn_px) {
                float own_upsampling[32];
                memcpy(own_upsampling, weChatSuperResolution_own_upsamplingBias, sizeof own_upsampling);
                for (int kernelRowIndex_elem = 1 - (outputRow_px & 1); kernelRowIndex_elem <= 2;
                     kernelRowIndex_elem += 2) {
                    const struct weChatSuperResolution_feature *bor_row =
                        kernelRowIndex_elem == 2 ? bor_oldestRow : bor_earlierRow;
                    for (int kernelColumnIndex_elem = 1 - (outputColumn_px & 1); kernelColumnIndex_elem <= 2;
                         kernelColumnIndex_elem += 2) {
                        const float *bor_projection =
                            bor_row[(outputColumn_px + 1 - kernelColumnIndex_elem) / 2].own_projection;
                        const float *bor_upsamplingWeight =
                            weChatSuperResolution_own_upsamplingWeight +
                            (3 * kernelRowIndex_elem + kernelColumnIndex_elem) * 32;
#if defined(__wasm_simd128__)
                        convolution_update_depthwiseResponse_inPl(bor_projection, bor_upsamplingWeight,
                                                                  own_upsampling, 32);
#else
                        for (int outputChannelIndex_elem = 0; outputChannelIndex_elem < 32;
                             ++outputChannelIndex_elem)
                            own_upsampling[outputChannelIndex_elem] +=
                                bor_projection[outputChannelIndex_elem] *
                                bor_upsamplingWeight[outputChannelIndex_elem];
#endif
                    }
                }
                float residual = weChatSuperResolution_own_reconstructionBias[0];
#if defined(__wasm_simd128__)
                /* Pseudo-maximum retains the original value for ties, including -0.
                   Multiply in parallel but add the products in channel order. */
                for (int channelIndex_elem = 0; channelIndex_elem < 32; channelIndex_elem += 4) {
                    const v128_t response = wasm_v128_load(own_upsampling + channelIndex_elem);
                    const v128_t activation =
                        wasm_f32x4_pmax(response, wasm_f32x4_mul(response, wasm_f32x4_splat(0.05f)));
                    const v128_t product = wasm_f32x4_mul(
                        activation,
                        wasm_v128_load(weChatSuperResolution_own_reconstructionWeight + channelIndex_elem));
                    residual += wasm_f32x4_extract_lane(product, 0);
                    residual += wasm_f32x4_extract_lane(product, 1);
                    residual += wasm_f32x4_extract_lane(product, 2);
                    residual += wasm_f32x4_extract_lane(product, 3);
                }
#else
                for (int outputChannelIndex_elem = 0; outputChannelIndex_elem < 32; ++outputChannelIndex_elem)
                    residual +=
                        weChatSuperResolution_activate_feature(own_upsampling[outputChannelIndex_elem]) *
                        weChatSuperResolution_own_reconstructionWeight[outputChannelIndex_elem];
#endif
                const float source =
                    bor_inputGrayscale_byte[(outputRow_px / 2) * width_px + outputColumn_px / 2] *
                    (1.0f / 255.0f);
                const float grayscale = (source + residual) * 255.0f;
                *bor_outputGrayscale_byte++ =
                    grayscale <= 0.0f ? 0 : (grayscale >= 255.0f ? 255 : (uint8_t)grayscale);
            }
        }
    }
    free(own_buffer);
    return 1;
}
