#pragma once

#if defined(__wasm_simd128__)
#include <wasm_simd128.h>

/* Input-major weights. Each vector owns four independent output channels.
   Keep the bias in registers and preserve the model's accumulation order.
   Use separate mul/add, never relaxed SIMD or a horizontal reduction. */
static inline __attribute__((always_inline)) void int_convolution_any_project_tile_x_x_void_x(
    const float *prm_convolution_call_bor_flt_ptrC_in_feature_x, int prm_convolution_call_x_int_val_cnt_inputChannel_elem,
    float *restrict prm_convolution_call_bor_flt_rPtr_out_feature_x, int prm_convolution_call_x_int_val_cnt_outputChannel_elem,
    const float *prm_convolution_call_bor_flt_ptrC_in_weight_x, const float *prm_convolution_call_bor_flt_ptrC_in_bias_x,
    int prm_convolution_call_x_int_val_cnt_vector_elem) {
    v128_t loc_convolution_call_own_v128T_arr8_stat_accumulator_x[8];
    for (int loc_convolution_call_x_int_val_idx_vector_elem = 0; loc_convolution_call_x_int_val_idx_vector_elem < prm_convolution_call_x_int_val_cnt_vector_elem; ++loc_convolution_call_x_int_val_idx_vector_elem)
        loc_convolution_call_own_v128T_arr8_stat_accumulator_x[loc_convolution_call_x_int_val_idx_vector_elem] = wasm_v128_load(prm_convolution_call_bor_flt_ptrC_in_bias_x + 4 * loc_convolution_call_x_int_val_idx_vector_elem);
    for (int loc_convolution_call_x_int_val_idx_inputChannel_elem = 0; loc_convolution_call_x_int_val_idx_inputChannel_elem < prm_convolution_call_x_int_val_cnt_inputChannel_elem; ++loc_convolution_call_x_int_val_idx_inputChannel_elem) {
        const v128_t loc_convolution_call_x_v128T_cnst_stat_sample_x = wasm_v128_load32_splat(prm_convolution_call_bor_flt_ptrC_in_feature_x + loc_convolution_call_x_int_val_idx_inputChannel_elem);
        for (int loc_convolution_call_x_int_val_idx_vector_elem = 0; loc_convolution_call_x_int_val_idx_vector_elem < prm_convolution_call_x_int_val_cnt_vector_elem; ++loc_convolution_call_x_int_val_idx_vector_elem) {
            const v128_t loc_convolution_call_x_v128T_cnst_stat_coefficient_x = wasm_v128_load(prm_convolution_call_bor_flt_ptrC_in_weight_x + loc_convolution_call_x_int_val_idx_inputChannel_elem * prm_convolution_call_x_int_val_cnt_outputChannel_elem + 4 * loc_convolution_call_x_int_val_idx_vector_elem);
            loc_convolution_call_own_v128T_arr8_stat_accumulator_x[loc_convolution_call_x_int_val_idx_vector_elem] = wasm_f32x4_add(
                loc_convolution_call_own_v128T_arr8_stat_accumulator_x[loc_convolution_call_x_int_val_idx_vector_elem],
                wasm_f32x4_mul(loc_convolution_call_x_v128T_cnst_stat_sample_x, loc_convolution_call_x_v128T_cnst_stat_coefficient_x));
        }
    }
    for (int loc_convolution_call_x_int_val_idx_vector_elem = 0; loc_convolution_call_x_int_val_idx_vector_elem < prm_convolution_call_x_int_val_cnt_vector_elem; ++loc_convolution_call_x_int_val_idx_vector_elem)
        wasm_v128_store(prm_convolution_call_bor_flt_rPtr_out_feature_x + 4 * loc_convolution_call_x_int_val_idx_vector_elem, loc_convolution_call_own_v128T_arr8_stat_accumulator_x[loc_convolution_call_x_int_val_idx_vector_elem]);
}

/* One spatial tap. Both networks have a multiple of four channels. */
static inline void int_convolution_any_update_depthwiseResponse_inPl_x_void_x(
    const float *prm_convolution_call_bor_flt_ptrC_in_feature_x, const float *prm_convolution_call_bor_flt_ptrC_in_weight_x,
    float *restrict prm_convolution_call_bor_flt_rPtr_io_feature_x, int prm_convolution_call_x_int_val_cnt_outputChannel_elem) {
    for (int loc_convolution_call_x_int_val_idx_outputChannel_elem = 0; loc_convolution_call_x_int_val_idx_outputChannel_elem < prm_convolution_call_x_int_val_cnt_outputChannel_elem; loc_convolution_call_x_int_val_idx_outputChannel_elem += 4) {
        const v128_t loc_convolution_call_x_v128T_cnst_stat_sample_x = wasm_v128_load(prm_convolution_call_bor_flt_ptrC_in_feature_x + loc_convolution_call_x_int_val_idx_outputChannel_elem);
        const v128_t loc_convolution_call_x_v128T_cnst_stat_coefficient_x = wasm_v128_load(prm_convolution_call_bor_flt_ptrC_in_weight_x + loc_convolution_call_x_int_val_idx_outputChannel_elem);
        wasm_v128_store(prm_convolution_call_bor_flt_rPtr_io_feature_x + loc_convolution_call_x_int_val_idx_outputChannel_elem,
            wasm_f32x4_add(wasm_v128_load(prm_convolution_call_bor_flt_rPtr_io_feature_x + loc_convolution_call_x_int_val_idx_outputChannel_elem),
                wasm_f32x4_mul(loc_convolution_call_x_v128T_cnst_stat_sample_x, loc_convolution_call_x_v128T_cnst_stat_coefficient_x)));
    }
}
#endif
