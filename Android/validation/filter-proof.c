/* Exercise the production filtering code on the smallest complete interior
   stencil. The nine bytes and the two arguments to sharpen are unrestricted. */
#include <assert.h>
#include "../engine/vision.c"
void ext_proofFilter_call_validate_filter_x_x_void_x(
    uint8_t prm_proofFilter_call_x_u8_val_in_pixelIntensity_x, uint8_t prm_proofFilter_call_x_u8_val_in_averageIntensity_x) {
    uint8_t loc_proofFilter_call_own_u8_arr9_in_source_px[9],loc_proofFilter_call_own_u8_arr9_out_destination_px[9];
    __CPROVER_havoc_object(&loc_proofFilter_call_own_u8_arr9_in_source_px);
    int_vision_wrk_own_u8_ptr_stat_work_px=loc_proofFilter_call_own_u8_arr9_out_destination_px;
    int_vision_wrk_x_int_val_dim_decoderWidth_px=int_vision_wrk_x_int_val_dim_decoderHeight_px=3;
    int_vision_wrk_denoise_image_x_x_void_x(loc_proofFilter_call_own_u8_arr9_in_source_px);
    int loc_proofFilter_call_x_int_val_res_weightedSum_x =
        (loc_proofFilter_call_own_u8_arr9_in_source_px[0] + 2 * loc_proofFilter_call_own_u8_arr9_in_source_px[1] +
            loc_proofFilter_call_own_u8_arr9_in_source_px[2]) +
        2 * (loc_proofFilter_call_own_u8_arr9_in_source_px[3] + 2 * loc_proofFilter_call_own_u8_arr9_in_source_px[4] +
                loc_proofFilter_call_own_u8_arr9_in_source_px[5]) +
        (loc_proofFilter_call_own_u8_arr9_in_source_px[6] + 2 * loc_proofFilter_call_own_u8_arr9_in_source_px[7] +
            loc_proofFilter_call_own_u8_arr9_in_source_px[8]);
    assert(loc_proofFilter_call_x_int_val_res_weightedSum_x>=0 && loc_proofFilter_call_x_int_val_res_weightedSum_x<=4080);
    assert(loc_proofFilter_call_own_u8_arr9_out_destination_px[4]==(loc_proofFilter_call_x_int_val_res_weightedSum_x+8)/16);
    assert(loc_proofFilter_call_own_u8_arr9_out_destination_px[0] == loc_proofFilter_call_own_u8_arr9_in_source_px[0] &&
           loc_proofFilter_call_own_u8_arr9_out_destination_px[1] == loc_proofFilter_call_own_u8_arr9_in_source_px[1] &&
           loc_proofFilter_call_own_u8_arr9_out_destination_px[2] == loc_proofFilter_call_own_u8_arr9_in_source_px[2] &&
           loc_proofFilter_call_own_u8_arr9_out_destination_px[3] == loc_proofFilter_call_own_u8_arr9_in_source_px[3]);
    assert(loc_proofFilter_call_own_u8_arr9_out_destination_px[5] == loc_proofFilter_call_own_u8_arr9_in_source_px[5] &&
           loc_proofFilter_call_own_u8_arr9_out_destination_px[6] == loc_proofFilter_call_own_u8_arr9_in_source_px[6] &&
           loc_proofFilter_call_own_u8_arr9_out_destination_px[7] == loc_proofFilter_call_own_u8_arr9_in_source_px[7] &&
           loc_proofFilter_call_own_u8_arr9_out_destination_px[8] == loc_proofFilter_call_own_u8_arr9_in_source_px[8]);
    int loc_proofFilter_call_x_int_val_res_expectedIntensity_x =
        3 * prm_proofFilter_call_x_u8_val_in_pixelIntensity_x - 2 * prm_proofFilter_call_x_u8_val_in_averageIntensity_x;
    assert(
        int_pixel_wrk_sharpen_pixel_x_x_u8_x(
            prm_proofFilter_call_x_u8_val_in_pixelIntensity_x, prm_proofFilter_call_x_u8_val_in_averageIntensity_x) ==
        (loc_proofFilter_call_x_int_val_res_expectedIntensity_x < 0        ? 0
            : loc_proofFilter_call_x_int_val_res_expectedIntensity_x > 255 ? 255
                                                                           : loc_proofFilter_call_x_int_val_res_expectedIntensity_x));
}
