/* A single lane under the production integer bounds, independent of
   alignment. CBMC models lane arithmetic, not the intrinsic lowering. */
#include <assert.h>
#include <limits.h>
#include "pixels.h"

void proofVector_validate_pixelArithmetic(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha,
                                          uint32_t significand, uint16_t previousColumnSum,
                                          uint8_t enteringIntensity, uint8_t departingIntensity,
                                          int windowSum, int differenceLane0, int differenceLane1,
                                          int differenceLane2, int differenceLane3, unsigned pixelCount_px,
                                          unsigned pixel_px, int width_px, int horizontalCoordinate_px,
                                          int radius_px) {
    uint8_t own_colorChannel_byte[4] = {red, green, blue, alpha}, referenceLuminance;
    pixel_convert_colorToGrayscale(&referenceLuminance, own_colorChannel_byte, 1);
    uint16_t redBluePair = red + 256 * blue, greenAlphaPair = green + 256 * alpha;
    int weightedIntensity =
        77 * (redBluePair & 255) + 150 * (greenAlphaPair & 255) + 29 * (redBluePair >> 8) + 128;
    assert(weightedIntensity <= UINT16_MAX && (weightedIntensity >> 8) == referenceLuminance);

    /* Low bits of the IEEE-754 binary64 significand. */
    double packedValue = (double)significand + 4503599627370496.0;
    uint64_t binaryRepresentation_bit;
    memcpy(&binaryRepresentation_bit, &packedValue, sizeof binaryRepresentation_bit);
    assert((uint32_t)binaryRepresentation_bit == significand);

    /* One complete vertical transition, including the transient extra row. */
    __CPROVER_assume(previousColumnSum <= 41 * 255 && previousColumnSum >= departingIntensity);
    uint16_t columnSum = previousColumnSum;
    pixel_update_columnSum(&columnSum, &enteringIntensity, 1, 1);
    assert(columnSum == previousColumnSum + enteringIntensity && columnSum <= 42 * 255);
    pixel_update_columnSum(&columnSum, &departingIntensity, 1, 0);
    assert(columnSum == previousColumnSum + enteringIntensity - departingIntensity);
    __CPROVER_assume(windowSum >= 0 && windowSum <= 41 * 41 * 255);
    __CPROVER_assume(differenceLane0 >= -10455 && differenceLane0 <= 10455 && differenceLane1 >= -10455 &&
                     differenceLane1 <= 10455);
    __CPROVER_assume(differenceLane2 >= -10455 && differenceLane2 <= 10455 && differenceLane3 >= -10455 &&
                     differenceLane3 <= 10455);
    int sumLane0 = differenceLane0, sumLane1 = differenceLane1 + differenceLane0,
        sumLane2 = differenceLane2 + differenceLane1, sumLane3 = differenceLane3 + differenceLane2;
    assert(windowSum + sumLane0 == windowSum + differenceLane0);
    assert(windowSum + sumLane1 == windowSum + differenceLane0 + differenceLane1);
    assert(windowSum + (sumLane2 + sumLane0) ==
           windowSum + differenceLane0 + differenceLane1 + differenceLane2);
    assert(windowSum + (sumLane3 + sumLane1) ==
           windowSum + differenceLane0 + differenceLane1 + differenceLane2 + differenceLane3);

    __CPROVER_assume(pixelCount_px <= UINT_MAX / 4 && pixel_px <= pixelCount_px);
    if (pixel_px + 16 <= pixelCount_px)
        assert(4 * pixel_px + 63 < 4 * pixelCount_px);
    __CPROVER_assume(width_px >= 2 && width_px <= binding_maximumSamplingSide_px &&
                     horizontalCoordinate_px >= 0 && horizontalCoordinate_px < width_px);
    __CPROVER_assume(radius_px >= 0 && radius_px <= 20);
    if (horizontalCoordinate_px >= 1 && horizontalCoordinate_px + 8 <= width_px - 1)
        assert(horizontalCoordinate_px - 1 >= 0 && horizontalCoordinate_px + 8 < width_px);
    if (horizontalCoordinate_px > radius_px && horizontalCoordinate_px + 4 <= width_px - radius_px) {
        assert(horizontalCoordinate_px - radius_px - 1 >= 0 &&
               horizontalCoordinate_px + radius_px + 3 < width_px);
        assert(horizontalCoordinate_px + 3 < width_px);
    }
}
