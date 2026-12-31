/* Exercise the production filtering code on the smallest complete interior
   stencil. The nine bytes and the two arguments to sharpen are unrestricted. */
#include <assert.h>
#include "../engine/vision.c"
void proofFilter_validate_filter(uint8_t pixelIntensity, uint8_t averageIntensity) {
    uint8_t own_source_px[9], own_destination_px[9];
    __CPROVER_havoc_object(&own_source_px);
    vision_wrk_own_workBuffer_px = own_destination_px;
    vision_wrk_decoderWidth_px = vision_wrk_decoderHeight_px = 3;
    vision_wrk_denoise_image(own_source_px);
    int weightedSum = (own_source_px[0] + 2 * own_source_px[1] + own_source_px[2]) +
                      2 * (own_source_px[3] + 2 * own_source_px[4] + own_source_px[5]) +
                      (own_source_px[6] + 2 * own_source_px[7] + own_source_px[8]);
    assert(weightedSum >= 0 && weightedSum <= 4080);
    assert(own_destination_px[4] == (weightedSum + 8) / 16);
    assert(own_destination_px[0] == own_source_px[0] && own_destination_px[1] == own_source_px[1] &&
           own_destination_px[2] == own_source_px[2] && own_destination_px[3] == own_source_px[3]);
    assert(own_destination_px[5] == own_source_px[5] && own_destination_px[6] == own_source_px[6] &&
           own_destination_px[7] == own_source_px[7] && own_destination_px[8] == own_source_px[8]);
    int expectedIntensity = 3 * pixelIntensity - 2 * averageIntensity;
    assert(pixel_sharpen_pixel(pixelIntensity, averageIntensity) == (expectedIntensity < 0 ? 0
                                                                     : expectedIntensity > 255
                                                                         ? 255
                                                                         : expectedIntensity));
}
