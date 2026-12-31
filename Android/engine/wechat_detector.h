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
static inline void weChatDetection_project_channel(const float *bor_inputFeature, int inputChannelCount_elem,
                                                   float *restrict bor_outputFeature,
                                                   int outputChannelCount_elem, const float *bor_weight,
                                                   const float *bor_bias) {
    if (outputChannelCount_elem == 12) {
        convolution_project_tile(bor_inputFeature, inputChannelCount_elem, bor_outputFeature,
                                 outputChannelCount_elem, bor_weight, bor_bias, 3);
        return;
    }
    if (outputChannelCount_elem == 16) {
        convolution_project_tile(bor_inputFeature, inputChannelCount_elem, bor_outputFeature,
                                 outputChannelCount_elem, bor_weight, bor_bias, 4);
        return;
    }
    if (outputChannelCount_elem == 24) {
        convolution_project_tile(bor_inputFeature, inputChannelCount_elem, bor_outputFeature,
                                 outputChannelCount_elem, bor_weight, bor_bias, 6);
        return;
    }
    for (int outputChannelIndex_elem = 0; outputChannelIndex_elem < outputChannelCount_elem;
         outputChannelIndex_elem += 32)
        convolution_project_tile(bor_inputFeature, inputChannelCount_elem,
                                 bor_outputFeature + outputChannelIndex_elem, outputChannelCount_elem,
                                 bor_weight + outputChannelIndex_elem, bor_bias + outputChannelIndex_elem, 8);
}
#endif

/* Input-major channel mixing. The bias immediately follows the kernel. */
static inline void weChatDetection_project_point(const float *bor_inputFeature, int inputChannelCount_elem,
                                                 float *restrict bor_outputFeature,
                                                 int outputChannelCount_elem, const float *bor_weight) {
#if defined(__wasm_simd128__)
    weChatDetection_project_channel(bor_inputFeature, inputChannelCount_elem, bor_outputFeature,
                                    outputChannelCount_elem, bor_weight,
                                    bor_weight + inputChannelCount_elem * outputChannelCount_elem);
#else
    memcpy(bor_outputFeature, bor_weight + inputChannelCount_elem * outputChannelCount_elem,
           sizeof(float) * outputChannelCount_elem);
    for (int inputChannelIndex_elem = 0; inputChannelIndex_elem < inputChannelCount_elem;
         ++inputChannelIndex_elem) {
        for (int outputChannelIndex_elem = 0; outputChannelIndex_elem < outputChannelCount_elem;
             ++outputChannelIndex_elem)
            bor_outputFeature[outputChannelIndex_elem] +=
                bor_inputFeature[inputChannelIndex_elem] * bor_weight[outputChannelIndex_elem];
        bor_weight += outputChannelCount_elem;
    }
#endif
}

static inline void weChatDetection_rectify_image(float *bor_feature, int elementCount_elem) {
    for (int outputChannelIndex_elem = 0; outputChannelIndex_elem < elementCount_elem;
         ++outputChannelIndex_elem)
        bor_feature[outputChannelIndex_elem] =
            bor_feature[outputChannelIndex_elem] > 0.0f ? bor_feature[outputChannelIndex_elem] : 0.0f;
}

/* Cubic convolution with a = -0.75, half-pixel centers, replicated
   borders and 11-bit interpolation coefficients as for 8-bit images. */
static inline int weChatDetection_interpolate_feature_px(int destinationIndex_px, int sourceLength_px,
                                                         int destinationLength_px, int *bor_coefficient) {
    const float location_px =
        (float)((destinationIndex_px + 0.5) * sourceLength_px / destinationLength_px - 0.5);
    const int origin_px = (int)floorf(location_px);
    const float fraction = location_px - origin_px;
    const float complement = 1.0f - fraction;
    const float firstCoefficient = -0.75f * fraction * complement * complement;
    const float secondCoefficient = 1.0f + (1.25f * fraction - 2.25f) * fraction * fraction;
    const float thirdCoefficient = 1.0f + (1.25f * complement - 2.25f) * complement * complement;
    bor_coefficient[0] = (int)nearbyintf(2048.0f * firstCoefficient);
    bor_coefficient[1] = (int)nearbyintf(2048.0f * secondCoefficient);
    bor_coefficient[2] = (int)nearbyintf(2048.0f * thirdCoefficient);
    bor_coefficient[3] =
        (int)nearbyintf(2048.0f * (1.0f - firstCoefficient - secondCoefficient - thirdCoefficient));
    return origin_px - 1;
}

static inline int weChatDetection_clamp_coordinate_px(int coordinate_px, int axis_px) {
    return coordinate_px < 0 ? 0 : (coordinate_px < axis_px ? coordinate_px : axis_px - 1);
}

static void weChatDetection_resize_image(const uint8_t *bor_inputGrayscale_byte, int width_px, int height_px,
                                         float *bor_grayscale, int sampleWidth_px, int sampleHeight_px) {
    if (width_px == sampleWidth_px && height_px == sampleHeight_px) {
        for (int inputChannelIndex_elem = 0; inputChannelIndex_elem < sampleWidth_px * sampleHeight_px;
             ++inputChannelIndex_elem)
            bor_grayscale[inputChannelIndex_elem] =
                bor_inputGrayscale_byte[inputChannelIndex_elem] * (1.0f / 255.0f);
        return;
    }
    for (int row_px = 0; row_px < sampleHeight_px; ++row_px) {
        int own_verticalCoefficient[4];
        const int top_px = weChatDetection_interpolate_feature_px(row_px, height_px, sampleHeight_px,
                                                                  own_verticalCoefficient);
        for (int column_px = 0; column_px < sampleWidth_px; ++column_px) {
            int own_horizontalCoefficient[4];
            const int left_px = weChatDetection_interpolate_feature_px(column_px, width_px, sampleWidth_px,
                                                                       own_horizontalCoefficient);
            int64_t accumulator = 1 << 21;
            for (int kernelRowIndex_elem = 0; kernelRowIndex_elem < 4; ++kernelRowIndex_elem) {
                const int sourceRow_px =
                    weChatDetection_clamp_coordinate_px(top_px + kernelRowIndex_elem, height_px);
                int horizontalResponse = 0;
                for (int kernelColumnIndex_elem = 0; kernelColumnIndex_elem < 4; ++kernelColumnIndex_elem) {
                    const int sourceColumn_px =
                        weChatDetection_clamp_coordinate_px(left_px + kernelColumnIndex_elem, width_px);
                    horizontalResponse += bor_inputGrayscale_byte[sourceRow_px * width_px + sourceColumn_px] *
                                          own_horizontalCoefficient[kernelColumnIndex_elem];
                }
                accumulator += (int64_t)horizontalResponse * own_verticalCoefficient[kernelRowIndex_elem];
            }
            const int intensity = weChatDetection_clamp_coordinate_px((int)(accumulator / (1 << 22)), 256);
            *bor_grayscale++ = intensity * (1.0f / 255.0f);
        }
    }
}

/* Stages 1 and 2. The source is dead as soon as the first convolution
   finishes and its storage becomes the max-pool output. */
static void weChatDetection_extract_feature(float *bor_pooledFeature, int sampleWidth_px, int sampleHeight_px,
                                            float *bor_firstFeature, int convolutionWidth_px,
                                            int convolutionHeight_px) {
    for (int row_px = 0; row_px < convolutionHeight_px; ++row_px) {
        for (int column_px = 0; column_px < convolutionWidth_px; ++column_px) {
            float own_neighborhood[9] = {0};
            for (int kernelRowIndex_elem = 0; kernelRowIndex_elem < 3; ++kernelRowIndex_elem) {
                const int sourceRow_px = 2 * row_px + kernelRowIndex_elem - 1;
                if ((unsigned)sourceRow_px >= (unsigned)sampleHeight_px)
                    continue;
                for (int kernelColumnIndex_elem = 0; kernelColumnIndex_elem < 3; ++kernelColumnIndex_elem) {
                    const int sourceColumn_px = 2 * column_px + kernelColumnIndex_elem - 1;
                    if ((unsigned)sourceColumn_px < (unsigned)sampleWidth_px)
                        own_neighborhood[3 * kernelRowIndex_elem + kernelColumnIndex_elem] =
                            bor_pooledFeature[sourceRow_px * sampleWidth_px + sourceColumn_px];
                }
            }
            weChatDetection_project_point(own_neighborhood, 9,
                                          bor_firstFeature + 24 * (row_px * convolutionWidth_px + column_px),
                                          24, weChatDetection_own_network);
        }
    }
    /* The zero initial maximum fuses ReLU. */
    for (int row_px = 0; row_px < convolutionHeight_px / 2; ++row_px) {
        for (int column_px = 0; column_px < convolutionWidth_px / 2; ++column_px) {
            float *bor_destinationFeature =
                bor_pooledFeature + 24 * (row_px * (convolutionWidth_px / 2) + column_px);
            memset(bor_destinationFeature, 0, 24 * sizeof(float));
            for (int kernelRowIndex_elem = 0;
                 kernelRowIndex_elem < 3 && 2 * row_px + kernelRowIndex_elem < convolutionHeight_px;
                 ++kernelRowIndex_elem) {
                for (int kernelColumnIndex_elem = 0;
                     kernelColumnIndex_elem < 3 &&
                     2 * column_px + kernelColumnIndex_elem < convolutionWidth_px;
                     ++kernelColumnIndex_elem) {
                    const float *bor_cell =
                        bor_firstFeature + 24 * ((2 * row_px + kernelRowIndex_elem) * convolutionWidth_px +
                                                 2 * column_px + kernelColumnIndex_elem);
#if defined(__wasm_simd128__)
                    for (int channelIndex_elem = 0; channelIndex_elem < 24; channelIndex_elem += 4) {
                        float *bor_maximum = bor_destinationFeature + channelIndex_elem;
                        wasm_v128_store(bor_maximum,
                                        wasm_f32x4_pmax(wasm_v128_load(bor_maximum),
                                                        wasm_v128_load(bor_cell + channelIndex_elem)));
                    }
#else
                    for (int outputChannelIndex_elem = 0; outputChannelIndex_elem < 24;
                         ++outputChannelIndex_elem)
                        if (bor_cell[outputChannelIndex_elem] >
                            bor_destinationFeature[outputChannelIndex_elem])
                            bor_destinationFeature[outputChannelIndex_elem] =
                                bor_cell[outputChannelIndex_elem];
#endif
                }
            }
        }
    }
}

/* Per-channel 3x3 with matching zero padding for either dilation. */
static inline void weChatDetection_filter_feature(const float *bor_inputFeature, int width_px, int height_px,
                                                  int centerColumn_px, int centerRow_px,
                                                  int channelCount_elem, int dilation_px,
                                                  const float *bor_weight,
                                                  float *restrict bor_outputFeature) {
    memcpy(bor_outputFeature, bor_weight + 9 * channelCount_elem, sizeof(float) * channelCount_elem);
    for (int kernelRowIndex_elem = -1; kernelRowIndex_elem <= 1; ++kernelRowIndex_elem) {
        const int sourceRow_px = centerRow_px + kernelRowIndex_elem * dilation_px;
        if ((unsigned)sourceRow_px >= (unsigned)height_px)
            continue;
        for (int kernelColumnIndex_elem = -1; kernelColumnIndex_elem <= 1; ++kernelColumnIndex_elem) {
            const int sourceColumn_px = centerColumn_px + kernelColumnIndex_elem * dilation_px;
            if ((unsigned)sourceColumn_px >= (unsigned)width_px)
                continue;
            const float *bor_cell =
                bor_inputFeature + (sourceRow_px * width_px + sourceColumn_px) * channelCount_elem;
            const float *bor_kernel =
                bor_weight + ((kernelRowIndex_elem + 1) * 3 + kernelColumnIndex_elem + 1) * channelCount_elem;
#if defined(__wasm_simd128__)
            convolution_update_depthwiseResponse_inPl(bor_cell, bor_kernel, bor_outputFeature,
                                                      channelCount_elem);
#else
            for (int outputChannelIndex_elem = 0; outputChannelIndex_elem < channelCount_elem;
                 ++outputChannelIndex_elem)
                bor_outputFeature[outputChannelIndex_elem] +=
                    bor_cell[outputChannelIndex_elem] * bor_kernel[outputChannelIndex_elem];
#endif
        }
    }
}

/* Five SSD prediction levels. Each grid point has six priors with
   confidence and center/size offsets. Maintain the model's best 100
   before suppression, preserving generation order for equal scores. */
static int weChatDetection_classify_candidate_elem(const float *bor_inputFeature, int width_px, int height_px,
                                                   int scaleIndex_elem, float bor_candidate[100][5],
                                                   int candidateCount_elem) {
    static const float own_priorSize_px[6] = {50, 100, 150, 200, 300, 400};
    static const float own_aspectRatio[6] = {1, 1, 2, 0.5f, 3, 1.0f / 3.0f};
    const float minimum_px = own_priorSize_px[scaleIndex_elem];
    const int step_px = scaleIndex_elem ? 32 : 16;
    const float *bor_kernel = weChatDetection_own_head + scaleIndex_elem * (128 + 1) * (12 + 24);
    float own_priorWidth_px[6], own_priorHeight_px[6];
    for (int priorIndex_elem = 0; priorIndex_elem < 6; ++priorIndex_elem) {
        const float ratioRoot = sqrtf(own_aspectRatio[priorIndex_elem]);
        own_priorWidth_px[priorIndex_elem] = minimum_px * ratioRoot;
        own_priorHeight_px[priorIndex_elem] = minimum_px / ratioRoot;
    }
    own_priorWidth_px[1] = own_priorHeight_px[1] = sqrtf(minimum_px * own_priorSize_px[scaleIndex_elem + 1]);
    for (int row_px = 0; row_px < height_px; ++row_px) {
        for (int column_px = 0; column_px < width_px; ++column_px) {
            const float *bor_cell = bor_inputFeature + (row_px * width_px + column_px) * 128;
            float own_confidence[12], own_location[24];
            weChatDetection_project_point(bor_cell, 128, own_confidence, 12, bor_kernel);
            weChatDetection_project_point(bor_cell, 128, own_location, 24, bor_kernel + 129 * 12);
            for (int priorIndex_elem = 0; priorIndex_elem < 6; ++priorIndex_elem) {
                const float probability = 1.0f / (1.0f + expf(own_confidence[2 * priorIndex_elem] -
                                                              own_confidence[2 * priorIndex_elem + 1]));
                if (probability <= 0.2f)
                    continue;
                int candidateIndex_elem = candidateCount_elem;
                while (candidateIndex_elem > 0 && bor_candidate[candidateIndex_elem - 1][4] < probability)
                    --candidateIndex_elem;
                if (candidateIndex_elem == 100)
                    continue;
                if (candidateCount_elem < 100)
                    ++candidateCount_elem;
                for (int inputChannelIndex_elem = candidateCount_elem - 1;
                     inputChannelIndex_elem > candidateIndex_elem; --inputChannelIndex_elem)
                    memcpy(bor_candidate[inputChannelIndex_elem], bor_candidate[inputChannelIndex_elem - 1],
                           sizeof *bor_candidate);
                const float *bor_offset = own_location + priorIndex_elem * 4;
                const float centerColumn_px =
                    (column_px + 0.5f) * step_px + 0.1f * bor_offset[0] * own_priorWidth_px[priorIndex_elem];
                const float centerRow_px =
                    (row_px + 0.5f) * step_px + 0.1f * bor_offset[1] * own_priorHeight_px[priorIndex_elem];
                const float horizontalRadius_px =
                    0.5f * expf(0.2f * bor_offset[2]) * own_priorWidth_px[priorIndex_elem];
                const float verticalRadius_px =
                    0.5f * expf(0.2f * bor_offset[3]) * own_priorHeight_px[priorIndex_elem];
                float *bor_destinationFeature = bor_candidate[candidateIndex_elem];
                bor_destinationFeature[0] = centerColumn_px - horizontalRadius_px;
                bor_destinationFeature[1] = centerRow_px - verticalRadius_px;
                bor_destinationFeature[2] = centerColumn_px + horizontalRadius_px;
                bor_destinationFeature[3] = centerRow_px + verticalRadius_px;
                bor_destinationFeature[4] = probability;
            }
        }
    }
    return candidateCount_elem;
}

static inline int weChatDetection_calculate_overlap(const float *bor_firstBox, const float *bor_secondBox) {
    const float intersectionWidth_px =
        fminf(bor_firstBox[2], bor_secondBox[2]) - fmaxf(bor_firstBox[0], bor_secondBox[0]);
    const float intersectionHeight_px =
        fminf(bor_firstBox[3], bor_secondBox[3]) - fmaxf(bor_firstBox[1], bor_secondBox[1]);
    if (intersectionWidth_px <= 0 || intersectionHeight_px <= 0)
        return 0;
    const float intersectionArea_squarePixel = intersectionWidth_px * intersectionHeight_px;
    const float unionArea_squarePixel =
        (bor_firstBox[2] - bor_firstBox[0]) * (bor_firstBox[3] - bor_firstBox[1]) +
        (bor_secondBox[2] - bor_secondBox[0]) * (bor_secondBox[3] - bor_secondBox[1]) -
        intersectionArea_squarePixel;
    return intersectionArea_squarePixel > 0.45f * unionArea_squarePixel;
}

static int weChatDetection_suppress_duplicate_elem(float bor_candidate[100][5], int candidateCount_elem,
                                                   int width_px, int height_px, int sampleWidth_px,
                                                   int sampleHeight_px) {
    int selectionCount_elem = 0;
    for (int candidateIndex_elem = 0; candidateIndex_elem < candidateCount_elem; ++candidateIndex_elem) {
        int acceptedIndex_elem = 0;
        while (acceptedIndex_elem < selectionCount_elem &&
               !weChatDetection_calculate_overlap(bor_candidate[acceptedIndex_elem],
                                                  bor_candidate[candidateIndex_elem]))
            ++acceptedIndex_elem;
        if (acceptedIndex_elem == selectionCount_elem) {
            if (candidateIndex_elem != selectionCount_elem)
                memcpy(bor_candidate[selectionCount_elem], bor_candidate[candidateIndex_elem],
                       sizeof *bor_candidate);
            ++selectionCount_elem;
        }
    }
    for (int coordinateIndex_elem = 0; coordinateIndex_elem < 4; ++coordinateIndex_elem) {
        const int bound_px = coordinateIndex_elem & 1 ? height_px : width_px;
        const float scale = (float)bound_px / (coordinateIndex_elem & 1 ? sampleHeight_px : sampleWidth_px);
        for (int inputChannelIndex_elem = 0; inputChannelIndex_elem < selectionCount_elem;
             ++inputChannelIndex_elem)
            bor_candidate[inputChannelIndex_elem][coordinateIndex_elem] =
                fminf((float)(bound_px - 1),
                      fmaxf(0.0f, bor_candidate[inputChannelIndex_elem][coordinateIndex_elem] * scale));
    }
    return selectionCount_elem;
}

static inline int weChatDetection_get_maximumValue_elem(int firstCount_elem, int secondCount_elem) {
    return firstCount_elem > secondCount_elem ? firstCount_elem : secondCount_elem;
}

/* Borrow a packed grayscale image already accepted by valid_photo and
   a disjoint 100-by-5 output. Return the count in [0,100], or -1 on
   allocation failure without modifying output. Each result contains
   original-image left, top, right, bottom and probability. The caller
   must independently decode candidates before accepting any payload. */
static int weChatDetection_detect_code(const uint8_t *bor_inputGrayscale_byte, int width_px, int height_px,
                                       float bor_candidate[100][5]) {
    static const int own_blockCount_elem[6] = {4, 8, 4, 2, 2, 2};
    const float imageScale = fminf(1.0f, sqrtf(160000.0f / (width_px * height_px)));
    const int sampleWidth_px = (int)(width_px * imageScale);
    const int sampleHeight_px = (int)(height_px * imageScale);
    const int convolutionWidth_px = (sampleWidth_px + 1) / 2;
    const int convolutionHeight_px = (sampleHeight_px + 1) / 2;
    int currentWidth_px = convolutionWidth_px / 2, currentHeight_px = convolutionHeight_px / 2;
    if (!currentWidth_px || !currentHeight_px)
        return 0; /* The pooling grid has no output. */

    /* Two alternating feature tensors and one reduced tensor. Each
       downsampling stage halves the grid, rounding up. */
    int featureWidth_px = currentWidth_px, featureHeight_px = currentHeight_px;
    int featureCapacity_elem = currentWidth_px * currentHeight_px * 24;
    int reductionCapacity_elem = currentWidth_px * currentHeight_px * 16;
    for (int stageIndex_elem = 3; stageIndex_elem <= 4; ++stageIndex_elem) {
        featureWidth_px = (featureWidth_px + 1) / 2;
        featureHeight_px = (featureHeight_px + 1) / 2;
        const int blockCapacity_elem = featureWidth_px * featureHeight_px;
        featureCapacity_elem = weChatDetection_get_maximumValue_elem(
            featureCapacity_elem, blockCapacity_elem * (stageIndex_elem == 3 ? 64 : 128));
        reductionCapacity_elem =
            weChatDetection_get_maximumValue_elem(reductionCapacity_elem, blockCapacity_elem * 32);
    }
    const int workspaceCapacity_elem = weChatDetection_get_maximumValue_elem(
        convolutionWidth_px * convolutionHeight_px * 24, featureCapacity_elem + reductionCapacity_elem);
    const int tensorCapacity_elem =
        weChatDetection_get_maximumValue_elem(sampleWidth_px * sampleHeight_px, featureCapacity_elem);
    float *own_workspace = malloc(sizeof(float) * (workspaceCapacity_elem + tensorCapacity_elem));
    if (!own_workspace)
        return -1;
    float *bor_currentFeature = own_workspace + workspaceCapacity_elem;
    float *bor_nextFeature = own_workspace;
    float *bor_reduction = own_workspace + featureCapacity_elem;
    weChatDetection_resize_image(bor_inputGrayscale_byte, width_px, height_px, bor_currentFeature,
                                 sampleWidth_px, sampleHeight_px);
    weChatDetection_extract_feature(bor_currentFeature, sampleWidth_px, sampleHeight_px, bor_nextFeature,
                                    convolutionWidth_px, convolutionHeight_px);
    const float *bor_network = weChatDetection_own_network + 10 * 24;
    int candidateCount_elem = 0;
    int currentChannelCount_elem = 24;

    /* Each residual block runs reduction, depthwise filtering, expansion
       and a shortcut. Stages 6 to 8 learn the first shortcut. */
    for (int stageIndex_elem = 3; stageIndex_elem <= 8; ++stageIndex_elem) {
        const int intermediateChannelCount_elem = stageIndex_elem == 3 ? 16 : 32;
        const int outputChannelCount_elem = 4 * intermediateChannelCount_elem;
        const int dilation_px = stageIndex_elem < 5 ? 1 : 2;
        for (int blockIndex_elem = 0; blockIndex_elem < own_blockCount_elem[stageIndex_elem - 3];
             ++blockIndex_elem) {
            const int stride_px = blockIndex_elem == 0 && stageIndex_elem <= 5 ? 2 : 1;
            const int outputWidth_px = (currentWidth_px + stride_px - 1) / stride_px;
            const int outputHeight_px = (currentHeight_px + stride_px - 1) / stride_px;
            const float *bor_reductionWeight = bor_network;
            const float *bor_spatialWeight =
                bor_reductionWeight + (currentChannelCount_elem + 1) * intermediateChannelCount_elem;
            const float *bor_expansionWeight = bor_spatialWeight + 10 * intermediateChannelCount_elem;
            const float *bor_shortcutWeight =
                bor_expansionWeight + (intermediateChannelCount_elem + 1) * outputChannelCount_elem;
            bor_network = bor_shortcutWeight;
            if (blockIndex_elem == 0 && stageIndex_elem >= 6)
                bor_network += (currentChannelCount_elem + 1) * outputChannelCount_elem;
            for (int inputChannelIndex_elem = 0; inputChannelIndex_elem < currentWidth_px * currentHeight_px;
                 ++inputChannelIndex_elem) {
                weChatDetection_project_point(
                    bor_currentFeature + inputChannelIndex_elem * currentChannelCount_elem,
                    currentChannelCount_elem,
                    bor_reduction + inputChannelIndex_elem * intermediateChannelCount_elem,
                    intermediateChannelCount_elem, bor_reductionWeight);
            }
            weChatDetection_rectify_image(bor_reduction,
                                          currentWidth_px * currentHeight_px * intermediateChannelCount_elem);
            for (int row_px = 0; row_px < outputHeight_px; ++row_px) {
                for (int column_px = 0; column_px < outputWidth_px; ++column_px) {
                    float own_response[32];
                    weChatDetection_filter_feature(bor_reduction, currentWidth_px, currentHeight_px,
                                                   column_px * stride_px, row_px * stride_px,
                                                   intermediateChannelCount_elem, dilation_px,
                                                   bor_spatialWeight, own_response);
                    float *bor_destinationFeature =
                        bor_nextFeature + (row_px * outputWidth_px + column_px) * outputChannelCount_elem;
                    weChatDetection_project_point(own_response, intermediateChannelCount_elem,
                                                  bor_destinationFeature, outputChannelCount_elem,
                                                  bor_expansionWeight);
                    if (stride_px == 1) {
                        float own_projection[128];
                        const float *bor_residual =
                            bor_currentFeature +
                            (row_px * currentWidth_px + column_px) * currentChannelCount_elem;
                        if (!blockIndex_elem) {
                            weChatDetection_project_point(bor_residual, currentChannelCount_elem,
                                                          own_projection, outputChannelCount_elem,
                                                          bor_shortcutWeight);
                            bor_residual = own_projection;
                        }
                        for (int outputChannelIndex_elem = 0;
                             outputChannelIndex_elem < outputChannelCount_elem; ++outputChannelIndex_elem)
                            bor_destinationFeature[outputChannelIndex_elem] +=
                                bor_residual[outputChannelIndex_elem];
                    }
                }
            }
            weChatDetection_rectify_image(bor_nextFeature,
                                          outputWidth_px * outputHeight_px * outputChannelCount_elem);
            float *bor_previousFeature = bor_currentFeature;
            bor_currentFeature = bor_nextFeature;
            bor_nextFeature = bor_previousFeature;
            currentWidth_px = outputWidth_px;
            currentHeight_px = outputHeight_px;
            currentChannelCount_elem = outputChannelCount_elem;
        }
        if (stageIndex_elem >= 4)
            candidateCount_elem = weChatDetection_classify_candidate_elem(
                bor_currentFeature, currentWidth_px, currentHeight_px, stageIndex_elem - 4, bor_candidate,
                candidateCount_elem);
    }
    free(own_workspace);
    return weChatDetection_suppress_duplicate_elem(bor_candidate, candidateCount_elem, width_px, height_px,
                                                   sampleWidth_px, sampleHeight_px);
}
