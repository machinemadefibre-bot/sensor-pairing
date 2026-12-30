/* Compile separately with CBMC. Exercise the actual packed scan and the
   local contrast decision. No image fixtures or decoded data are needed. */
#include "../vendor/quirc/identify.c"
#include "../engine/grid.h"

void ext_proofGrid_call_validate_packedWord_x_x_void_x(_Bool prm_proofGrid_call_x_bool_val_flag_isInk_x)
{
    quirc_pixel_t loc_proofGrid_call_own_quircPixelT_arr4_in_packedPixel_px[sizeof(uint64_t)/sizeof(quirc_pixel_t)];
    __CPROVER_havoc_object(&loc_proofGrid_call_own_quircPixelT_arr4_in_packedPixel_px);
    int loc_proofGrid_call_x_int_val_flag_matchesInk_x=1;
    for (unsigned loc_proofGrid_call_x_uint_val_idx_pixel_px = 0;
        loc_proofGrid_call_x_uint_val_idx_pixel_px < sizeof loc_proofGrid_call_own_quircPixelT_arr4_in_packedPixel_px /
                                                         sizeof *loc_proofGrid_call_own_quircPixelT_arr4_in_packedPixel_px;
        loc_proofGrid_call_x_uint_val_idx_pixel_px++)
        loc_proofGrid_call_x_int_val_flag_matchesInk_x &=
            ((loc_proofGrid_call_own_quircPixelT_arr4_in_packedPixel_px[loc_proofGrid_call_x_uint_val_idx_pixel_px] != 0) ==
                prm_proofGrid_call_x_bool_val_flag_isInk_x);
    assert(same_color(loc_proofGrid_call_own_quircPixelT_arr4_in_packedPixel_px, prm_proofGrid_call_x_bool_val_flag_isInk_x) ==
           loc_proofGrid_call_x_int_val_flag_matchesInk_x);
}

/* One initial pixel, two packed groups and a possible trailing pixel. */
void ext_proofGrid_call_validate_colorRun_x_x_void_x(
    unsigned prm_proofGrid_call_x_uint_val_idx_horizontalCoordinate_px, unsigned prm_proofGrid_call_x_uint_val_dim_width_px) {
    quirc_pixel_t loc_proofGrid_call_own_quircPixelT_arr10_in_pixelRow_px[10];
    __CPROVER_havoc_object(&loc_proofGrid_call_own_quircPixelT_arr10_in_pixelRow_px);
    __CPROVER_assume(prm_proofGrid_call_x_uint_val_idx_horizontalCoordinate_px < prm_proofGrid_call_x_uint_val_dim_width_px &&
                     prm_proofGrid_call_x_uint_val_dim_width_px <= 10);
    int loc_proofGrid_call_x_int_val_flag_isInk_x =
        loc_proofGrid_call_own_quircPixelT_arr10_in_pixelRow_px[prm_proofGrid_call_x_uint_val_idx_horizontalCoordinate_px] != 0;
    unsigned loc_proofGrid_call_x_uint_val_off_runEnd_px = run_end(loc_proofGrid_call_own_quircPixelT_arr10_in_pixelRow_px,
        prm_proofGrid_call_x_uint_val_idx_horizontalCoordinate_px,
        prm_proofGrid_call_x_uint_val_dim_width_px,
        loc_proofGrid_call_x_int_val_flag_isInk_x);
    assert(prm_proofGrid_call_x_uint_val_idx_horizontalCoordinate_px < loc_proofGrid_call_x_uint_val_off_runEnd_px &&
           loc_proofGrid_call_x_uint_val_off_runEnd_px <= prm_proofGrid_call_x_uint_val_dim_width_px);
    unsigned loc_proofGrid_call_x_uint_val_off_scalarRunEnd_px=prm_proofGrid_call_x_uint_val_idx_horizontalCoordinate_px;
    while (loc_proofGrid_call_x_uint_val_off_scalarRunEnd_px < prm_proofGrid_call_x_uint_val_dim_width_px &&
           (loc_proofGrid_call_own_quircPixelT_arr10_in_pixelRow_px[loc_proofGrid_call_x_uint_val_off_scalarRunEnd_px] != 0) ==
               loc_proofGrid_call_x_int_val_flag_isInk_x)
        loc_proofGrid_call_x_uint_val_off_scalarRunEnd_px++;
    assert(loc_proofGrid_call_x_uint_val_off_runEnd_px==loc_proofGrid_call_x_uint_val_off_scalarRunEnd_px);
}

void ext_proofGrid_call_validate_grid_x_x_void_x(int prm_proofGrid_call_x_int_val_idx_horizontalCoordinate_px,
    int prm_proofGrid_call_x_int_val_idx_verticalCoordinate_px,
    int prm_proofGrid_call_x_int_val_in_fallbackThreshold_x) {
    uint8_t loc_proofGrid_call_own_u8_arr9_in_neighborhood_px[9];
    __CPROVER_havoc_object(&loc_proofGrid_call_own_u8_arr9_in_neighborhood_px);
    __CPROVER_assume(
        prm_proofGrid_call_x_int_val_idx_horizontalCoordinate_px >= 0 && prm_proofGrid_call_x_int_val_idx_horizontalCoordinate_px < 3 &&
        prm_proofGrid_call_x_int_val_idx_verticalCoordinate_px >= 0 && prm_proofGrid_call_x_int_val_idx_verticalCoordinate_px < 3 &&
        prm_proofGrid_call_x_int_val_in_fallbackThreshold_x >= 0 && prm_proofGrid_call_x_int_val_in_fallbackThreshold_x <= 510);
    int loc_proofGrid_call_x_int_val_lim_minimumIntensity_x=255,loc_proofGrid_call_x_int_val_lim_maximumIntensity_x=0;
    for (int loc_proofGrid_call_x_int_val_idx_neighbor_px = 0; loc_proofGrid_call_x_int_val_idx_neighbor_px < 9;
        loc_proofGrid_call_x_int_val_idx_neighbor_px++) {
        int loc_proofGrid_call_x_int_val_off_horizontalDistance_px =
                loc_proofGrid_call_x_int_val_idx_neighbor_px % 3 - prm_proofGrid_call_x_int_val_idx_horizontalCoordinate_px,
            loc_proofGrid_call_x_int_val_off_verticalDistance_px =
                loc_proofGrid_call_x_int_val_idx_neighbor_px / 3 - prm_proofGrid_call_x_int_val_idx_verticalCoordinate_px;
        if (loc_proofGrid_call_x_int_val_off_horizontalDistance_px >= -1 &&
            loc_proofGrid_call_x_int_val_off_horizontalDistance_px <= 1 && loc_proofGrid_call_x_int_val_off_verticalDistance_px >= -1 &&
            loc_proofGrid_call_x_int_val_off_verticalDistance_px <= 1) {
            loc_proofGrid_call_x_int_val_lim_minimumIntensity_x =
                loc_proofGrid_call_x_int_val_lim_minimumIntensity_x <
                        loc_proofGrid_call_own_u8_arr9_in_neighborhood_px[loc_proofGrid_call_x_int_val_idx_neighbor_px]
                    ? loc_proofGrid_call_x_int_val_lim_minimumIntensity_x
                    : loc_proofGrid_call_own_u8_arr9_in_neighborhood_px[loc_proofGrid_call_x_int_val_idx_neighbor_px];
            loc_proofGrid_call_x_int_val_lim_maximumIntensity_x =
                loc_proofGrid_call_x_int_val_lim_maximumIntensity_x >
                        loc_proofGrid_call_own_u8_arr9_in_neighborhood_px[loc_proofGrid_call_x_int_val_idx_neighbor_px]
                    ? loc_proofGrid_call_x_int_val_lim_maximumIntensity_x
                    : loc_proofGrid_call_own_u8_arr9_in_neighborhood_px[loc_proofGrid_call_x_int_val_idx_neighbor_px];
        }
    }
    int loc_proofGrid_call_x_int_val_res_thresholdSum_x =
        loc_proofGrid_call_x_int_val_lim_maximumIntensity_x - loc_proofGrid_call_x_int_val_lim_minimumIntensity_x <= 24
            ? prm_proofGrid_call_x_int_val_in_fallbackThreshold_x
            : loc_proofGrid_call_x_int_val_lim_minimumIntensity_x + loc_proofGrid_call_x_int_val_lim_maximumIntensity_x;
    assert(int_grid_wrk_is_blackModule_x_x_int_x(loc_proofGrid_call_own_u8_arr9_in_neighborhood_px,
               3,
               prm_proofGrid_call_x_int_val_idx_horizontalCoordinate_px,
               prm_proofGrid_call_x_int_val_idx_verticalCoordinate_px,
               prm_proofGrid_call_x_int_val_in_fallbackThreshold_x) ==
           (loc_proofGrid_call_own_u8_arr9_in_neighborhood_px[3 * prm_proofGrid_call_x_int_val_idx_verticalCoordinate_px +
                                                              prm_proofGrid_call_x_int_val_idx_horizontalCoordinate_px] <
               (loc_proofGrid_call_x_int_val_res_thresholdSum_x + 1) / 2));
}
