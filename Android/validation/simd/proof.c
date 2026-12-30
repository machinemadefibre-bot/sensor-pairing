/* A single lane under the production integer bounds, independent of
   alignment. CBMC models lane arithmetic, not the intrinsic lowering. */
#include <assert.h>
#include <limits.h>
#include "pixels.h"

void ext_proofVector_call_validate_pixelArithmetic_x_x_void_x(uint8_t prm_proofVector_call_x_u8_val_in_red_x,
    uint8_t prm_proofVector_call_x_u8_val_in_green_x,
    uint8_t prm_proofVector_call_x_u8_val_in_blue_x,
    uint8_t prm_proofVector_call_x_u8_val_in_alpha_x,
    uint32_t prm_proofVector_call_x_u32_val_in_significand_x,
    uint16_t prm_proofVector_call_x_u16_val_in_previousColumnSum_x,
    uint8_t prm_proofVector_call_x_u8_val_in_enteringIntensity_x,
    uint8_t prm_proofVector_call_x_u8_val_in_departingIntensity_x,
    int prm_proofVector_call_x_int_val_in_windowSum_x,
    int prm_proofVector_call_x_int_val_in_differenceLane0_x,
    int prm_proofVector_call_x_int_val_in_differenceLane1_x,
    int prm_proofVector_call_x_int_val_in_differenceLane2_x,
    int prm_proofVector_call_x_int_val_in_differenceLane3_x,
    unsigned prm_proofVector_call_x_uint_val_cnt_pixel_px,
    unsigned prm_proofVector_call_x_uint_val_idx_pixel_px,
    int prm_proofVector_call_x_int_val_dim_width_px,
    int prm_proofVector_call_x_int_val_idx_horizontalCoordinate_px,
    int prm_proofVector_call_x_int_val_dim_radius_px) {
    uint8_t loc_proofVector_call_own_u8_arr4_in_colorChannel_byte[4] = {prm_proofVector_call_x_u8_val_in_red_x,
        prm_proofVector_call_x_u8_val_in_green_x,
        prm_proofVector_call_x_u8_val_in_blue_x,
        prm_proofVector_call_x_u8_val_in_alpha_x},
            loc_proofVector_call_x_u8_val_res_referenceLuminance_x;
    int_pixel_wrk_convert_colorToGrayscale_x_x_void_x(
        &loc_proofVector_call_x_u8_val_res_referenceLuminance_x, loc_proofVector_call_own_u8_arr4_in_colorChannel_byte, 1);
    uint16_t loc_proofVector_call_x_u16_val_res_redBluePair_x =
                 prm_proofVector_call_x_u8_val_in_red_x + 256 * prm_proofVector_call_x_u8_val_in_blue_x,
             loc_proofVector_call_x_u16_val_res_greenAlphaPair_x =
                 prm_proofVector_call_x_u8_val_in_green_x + 256 * prm_proofVector_call_x_u8_val_in_alpha_x;
    int loc_proofVector_call_x_int_val_res_weightedIntensity_x = 77 * (loc_proofVector_call_x_u16_val_res_redBluePair_x & 255) +
                                                                 150 * (loc_proofVector_call_x_u16_val_res_greenAlphaPair_x & 255) +
                                                                 29 * (loc_proofVector_call_x_u16_val_res_redBluePair_x >> 8) + 128;
    assert(loc_proofVector_call_x_int_val_res_weightedIntensity_x <= UINT16_MAX &&
           (loc_proofVector_call_x_int_val_res_weightedIntensity_x >> 8) == loc_proofVector_call_x_u8_val_res_referenceLuminance_x);

    /* Low bits of the IEEE-754 binary64 significand. */
    double loc_proofVector_call_x_dbl_val_res_packedValue_x=(double)prm_proofVector_call_x_u32_val_in_significand_x+4503599627370496.0;
    uint64_t loc_proofVector_call_x_u64_val_res_binaryRepresentation_bit;
    memcpy(&loc_proofVector_call_x_u64_val_res_binaryRepresentation_bit,
        &loc_proofVector_call_x_dbl_val_res_packedValue_x,
        sizeof loc_proofVector_call_x_u64_val_res_binaryRepresentation_bit);
    assert((uint32_t)loc_proofVector_call_x_u64_val_res_binaryRepresentation_bit==prm_proofVector_call_x_u32_val_in_significand_x);

    /* One complete vertical transition, including the transient extra row. */
    __CPROVER_assume(prm_proofVector_call_x_u16_val_in_previousColumnSum_x <= 41 * 255 &&
                     prm_proofVector_call_x_u16_val_in_previousColumnSum_x >= prm_proofVector_call_x_u8_val_in_departingIntensity_x);
    uint16_t loc_proofVector_call_x_u16_val_res_columnSum_x=prm_proofVector_call_x_u16_val_in_previousColumnSum_x;
    int_pixel_wrk_update_columnSum_x_x_void_x(
        &loc_proofVector_call_x_u16_val_res_columnSum_x, &prm_proofVector_call_x_u8_val_in_enteringIntensity_x, 1, 1);
    assert(loc_proofVector_call_x_u16_val_res_columnSum_x ==
               prm_proofVector_call_x_u16_val_in_previousColumnSum_x + prm_proofVector_call_x_u8_val_in_enteringIntensity_x &&
           loc_proofVector_call_x_u16_val_res_columnSum_x <= 42 * 255);
    int_pixel_wrk_update_columnSum_x_x_void_x(
        &loc_proofVector_call_x_u16_val_res_columnSum_x, &prm_proofVector_call_x_u8_val_in_departingIntensity_x, 1, 0);
    assert(loc_proofVector_call_x_u16_val_res_columnSum_x == prm_proofVector_call_x_u16_val_in_previousColumnSum_x +
                                                                 prm_proofVector_call_x_u8_val_in_enteringIntensity_x -
                                                                 prm_proofVector_call_x_u8_val_in_departingIntensity_x);
    __CPROVER_assume(prm_proofVector_call_x_int_val_in_windowSum_x>=0 && prm_proofVector_call_x_int_val_in_windowSum_x<=41*41*255);
    __CPROVER_assume(
        prm_proofVector_call_x_int_val_in_differenceLane0_x >= -10455 && prm_proofVector_call_x_int_val_in_differenceLane0_x <= 10455 &&
        prm_proofVector_call_x_int_val_in_differenceLane1_x >= -10455 && prm_proofVector_call_x_int_val_in_differenceLane1_x <= 10455);
    __CPROVER_assume(
        prm_proofVector_call_x_int_val_in_differenceLane2_x >= -10455 && prm_proofVector_call_x_int_val_in_differenceLane2_x <= 10455 &&
        prm_proofVector_call_x_int_val_in_differenceLane3_x >= -10455 && prm_proofVector_call_x_int_val_in_differenceLane3_x <= 10455);
    int loc_proofVector_call_x_int_val_res_sumLane0_x = prm_proofVector_call_x_int_val_in_differenceLane0_x,
        loc_proofVector_call_x_int_val_res_sumLane1_x =
            prm_proofVector_call_x_int_val_in_differenceLane1_x + prm_proofVector_call_x_int_val_in_differenceLane0_x,
        loc_proofVector_call_x_int_val_res_sumLane2_x =
            prm_proofVector_call_x_int_val_in_differenceLane2_x + prm_proofVector_call_x_int_val_in_differenceLane1_x,
        loc_proofVector_call_x_int_val_res_sumLane3_x =
            prm_proofVector_call_x_int_val_in_differenceLane3_x + prm_proofVector_call_x_int_val_in_differenceLane2_x;
    assert(prm_proofVector_call_x_int_val_in_windowSum_x + loc_proofVector_call_x_int_val_res_sumLane0_x ==
           prm_proofVector_call_x_int_val_in_windowSum_x + prm_proofVector_call_x_int_val_in_differenceLane0_x);
    assert(prm_proofVector_call_x_int_val_in_windowSum_x + loc_proofVector_call_x_int_val_res_sumLane1_x ==
           prm_proofVector_call_x_int_val_in_windowSum_x + prm_proofVector_call_x_int_val_in_differenceLane0_x +
               prm_proofVector_call_x_int_val_in_differenceLane1_x);
    assert(prm_proofVector_call_x_int_val_in_windowSum_x +
               (loc_proofVector_call_x_int_val_res_sumLane2_x + loc_proofVector_call_x_int_val_res_sumLane0_x) ==
           prm_proofVector_call_x_int_val_in_windowSum_x + prm_proofVector_call_x_int_val_in_differenceLane0_x +
               prm_proofVector_call_x_int_val_in_differenceLane1_x + prm_proofVector_call_x_int_val_in_differenceLane2_x);
    assert(prm_proofVector_call_x_int_val_in_windowSum_x +
               (loc_proofVector_call_x_int_val_res_sumLane3_x + loc_proofVector_call_x_int_val_res_sumLane1_x) ==
           prm_proofVector_call_x_int_val_in_windowSum_x + prm_proofVector_call_x_int_val_in_differenceLane0_x +
               prm_proofVector_call_x_int_val_in_differenceLane1_x + prm_proofVector_call_x_int_val_in_differenceLane2_x +
               prm_proofVector_call_x_int_val_in_differenceLane3_x);

    __CPROVER_assume(prm_proofVector_call_x_uint_val_cnt_pixel_px <= UINT_MAX / 4 &&
                     prm_proofVector_call_x_uint_val_idx_pixel_px <= prm_proofVector_call_x_uint_val_cnt_pixel_px);
    if (prm_proofVector_call_x_uint_val_idx_pixel_px + 16 <= prm_proofVector_call_x_uint_val_cnt_pixel_px)
        assert(4 * prm_proofVector_call_x_uint_val_idx_pixel_px + 63 < 4 * prm_proofVector_call_x_uint_val_cnt_pixel_px);
    __CPROVER_assume(prm_proofVector_call_x_int_val_dim_width_px >= 2 &&
                     prm_proofVector_call_x_int_val_dim_width_px <= file_binding_any_x_int_val_cnst_maximumSamplingSide_px &&
                     prm_proofVector_call_x_int_val_idx_horizontalCoordinate_px >= 0 &&
                     prm_proofVector_call_x_int_val_idx_horizontalCoordinate_px < prm_proofVector_call_x_int_val_dim_width_px);
    __CPROVER_assume(prm_proofVector_call_x_int_val_dim_radius_px>=0 && prm_proofVector_call_x_int_val_dim_radius_px<=20);
    if (prm_proofVector_call_x_int_val_idx_horizontalCoordinate_px >= 1 &&
        prm_proofVector_call_x_int_val_idx_horizontalCoordinate_px + 8 <= prm_proofVector_call_x_int_val_dim_width_px - 1)
        assert(prm_proofVector_call_x_int_val_idx_horizontalCoordinate_px - 1 >= 0 &&
               prm_proofVector_call_x_int_val_idx_horizontalCoordinate_px + 8 < prm_proofVector_call_x_int_val_dim_width_px);
    if (prm_proofVector_call_x_int_val_idx_horizontalCoordinate_px > prm_proofVector_call_x_int_val_dim_radius_px &&
        prm_proofVector_call_x_int_val_idx_horizontalCoordinate_px + 4 <=
            prm_proofVector_call_x_int_val_dim_width_px - prm_proofVector_call_x_int_val_dim_radius_px) {
        assert(prm_proofVector_call_x_int_val_idx_horizontalCoordinate_px - prm_proofVector_call_x_int_val_dim_radius_px - 1 >= 0 &&
               prm_proofVector_call_x_int_val_idx_horizontalCoordinate_px + prm_proofVector_call_x_int_val_dim_radius_px + 3 <
                   prm_proofVector_call_x_int_val_dim_width_px);
        assert(prm_proofVector_call_x_int_val_idx_horizontalCoordinate_px+3<prm_proofVector_call_x_int_val_dim_width_px);
    }
}
