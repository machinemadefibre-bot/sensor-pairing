/* Compile separately with CBMC. Exercise the actual packed scan and the
   local contrast decision. No image fixtures or decoded data are needed. */
#include "../vendor/quirc/identify.c"
#include "../engine/grid.h"

void proofGrid_validate_packedWord(_Bool isInk) {
    quirc_pixel_t own_packedPixel_px[sizeof(uint64_t) / sizeof(quirc_pixel_t)];
    __CPROVER_havoc_object(&own_packedPixel_px);
    int matchesInk = 1;
    for (unsigned pixel_px = 0; pixel_px < sizeof own_packedPixel_px / sizeof *own_packedPixel_px; pixel_px++)
        matchesInk &= ((own_packedPixel_px[pixel_px] != 0) == isInk);
    assert(grid_matches_color(own_packedPixel_px, isInk) == matchesInk);
}

/* One initial pixel, two packed groups and a possible trailing pixel. */
void proofGrid_validate_colorRun(unsigned horizontalCoordinate_px, unsigned width_px) {
    quirc_pixel_t own_pixelRow_px[10];
    __CPROVER_havoc_object(&own_pixelRow_px);
    __CPROVER_assume(horizontalCoordinate_px < width_px && width_px <= 10);
    int isInk = own_pixelRow_px[horizontalCoordinate_px] != 0;
    unsigned runEnd_px = grid_find_runEnd_px(own_pixelRow_px, horizontalCoordinate_px, width_px, isInk);
    assert(horizontalCoordinate_px < runEnd_px && runEnd_px <= width_px);
    unsigned scalarRunEndOffset_px = horizontalCoordinate_px;
    while (scalarRunEndOffset_px < width_px && (own_pixelRow_px[scalarRunEndOffset_px] != 0) == isInk)
        scalarRunEndOffset_px++;
    assert(runEnd_px == scalarRunEndOffset_px);
}

void proofGrid_validate_grid(int horizontalCoordinate_px, int verticalCoordinate_px, int fallbackThreshold) {
    uint8_t own_neighborhood_px[9];
    __CPROVER_havoc_object(&own_neighborhood_px);
    __CPROVER_assume(horizontalCoordinate_px >= 0 && horizontalCoordinate_px < 3 &&
                     verticalCoordinate_px >= 0 && verticalCoordinate_px < 3 && fallbackThreshold >= 0 &&
                     fallbackThreshold <= 510);
    int minimumIntensity = 255, maximumIntensity = 0;
    for (int neighbor_px = 0; neighbor_px < 9; neighbor_px++) {
        int horizontalDistanceOffset_px = neighbor_px % 3 - horizontalCoordinate_px,
            verticalDistanceOffset_px = neighbor_px / 3 - verticalCoordinate_px;
        if (horizontalDistanceOffset_px >= -1 && horizontalDistanceOffset_px <= 1 &&
            verticalDistanceOffset_px >= -1 && verticalDistanceOffset_px <= 1) {
            minimumIntensity = minimumIntensity < own_neighborhood_px[neighbor_px]
                                   ? minimumIntensity
                                   : own_neighborhood_px[neighbor_px];
            maximumIntensity = maximumIntensity > own_neighborhood_px[neighbor_px]
                                   ? maximumIntensity
                                   : own_neighborhood_px[neighbor_px];
        }
    }
    int thresholdSum =
        maximumIntensity - minimumIntensity <= 24 ? fallbackThreshold : minimumIntensity + maximumIntensity;
    assert(
        grid_is_blackModule(own_neighborhood_px, 3, horizontalCoordinate_px, verticalCoordinate_px,
                            fallbackThreshold) ==
        (own_neighborhood_px[3 * verticalCoordinate_px + horizontalCoordinate_px] < (thresholdSum + 1) / 2));
}
