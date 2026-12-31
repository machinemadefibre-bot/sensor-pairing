#pragma once

#if defined(__wasm_simd128__)
#include <wasm_simd128.h>

/* Input-major weights. Each vector owns four independent output channels.
   Keep the bias in registers and preserve the model's accumulation order.
   Use separate mul/add, never relaxed SIMD or a horizontal reduction. */
static inline __attribute__((always_inline)) void
convolution_project_tile(const float *bor_inputFeature, int inputChannelCount_elem,
                         float *restrict bor_outputFeature, int outputChannelCount_elem,
                         const float *bor_weight, const float *bor_bias, int vectorCount_elem) {
    v128_t own_accumulator[8];
    for (int vectorIndex_elem = 0; vectorIndex_elem < vectorCount_elem; ++vectorIndex_elem)
        own_accumulator[vectorIndex_elem] = wasm_v128_load(bor_bias + 4 * vectorIndex_elem);
    for (int inputChannelIndex_elem = 0; inputChannelIndex_elem < inputChannelCount_elem;
         ++inputChannelIndex_elem) {
        const v128_t sample = wasm_v128_load32_splat(bor_inputFeature + inputChannelIndex_elem);
        for (int vectorIndex_elem = 0; vectorIndex_elem < vectorCount_elem; ++vectorIndex_elem) {
            const v128_t coefficient = wasm_v128_load(
                bor_weight + inputChannelIndex_elem * outputChannelCount_elem + 4 * vectorIndex_elem);
            own_accumulator[vectorIndex_elem] =
                wasm_f32x4_add(own_accumulator[vectorIndex_elem], wasm_f32x4_mul(sample, coefficient));
        }
    }
    for (int vectorIndex_elem = 0; vectorIndex_elem < vectorCount_elem; ++vectorIndex_elem)
        wasm_v128_store(bor_outputFeature + 4 * vectorIndex_elem, own_accumulator[vectorIndex_elem]);
}

/* One spatial tap. Both networks have a multiple of four channels. */
static inline void convolution_update_depthwiseResponse_inPl(const float *bor_inputFeature,
                                                             const float *bor_weight,
                                                             float *restrict bor_feature,
                                                             int outputChannelCount_elem) {
    for (int outputChannelIndex_elem = 0; outputChannelIndex_elem < outputChannelCount_elem;
         outputChannelIndex_elem += 4) {
        const v128_t sample = wasm_v128_load(bor_inputFeature + outputChannelIndex_elem);
        const v128_t coefficient = wasm_v128_load(bor_weight + outputChannelIndex_elem);
        wasm_v128_store(bor_feature + outputChannelIndex_elem,
                        wasm_f32x4_add(wasm_v128_load(bor_feature + outputChannelIndex_elem),
                                       wasm_f32x4_mul(sample, coefficient)));
    }
}
#endif
