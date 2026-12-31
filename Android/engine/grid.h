#ifndef grid_isHeaderIncluded
#define grid_isHeaderIncluded

#include "pixels.h"
#include "quirc_internal.h"

/* Work in modules, not image blocks. A flat patch may be all ink or all
   paper. Fall back to the range of the symbol in that case. */
static inline int grid_is_blackModule(const uint8_t *bor_levelMap, int size_module,
                                      int horizontalCoordinate_module, int verticalCoordinate_module,
                                      int fallback) {
    int minimum = 255, maximum = 0;
    for (int rowIndex_elem = verticalCoordinate_module ? verticalCoordinate_module - 1 : 0;
         rowIndex_elem <= verticalCoordinate_module + 1 && rowIndex_elem < size_module; rowIndex_elem++)
        for (int columnIndex_elem = horizontalCoordinate_module ? horizontalCoordinate_module - 1 : 0;
             columnIndex_elem <= horizontalCoordinate_module + 1 && columnIndex_elem < size_module;
             columnIndex_elem++) {
            int intensity = bor_levelMap[rowIndex_elem * size_module + columnIndex_elem];
            if (intensity < minimum)
                minimum = intensity;
            if (intensity > maximum)
                maximum = intensity;
        }
    int threshold = maximum - minimum > 24 ? maximum + minimum : fallback;
    return 2 * bor_levelMap[verticalCoordinate_module * size_module + horizontalCoordinate_module] <
           threshold;
}

/* The affine finder fit still describes this same candidate. Sample its
   module centres in gray before binarizing, leaving the corners intact. */
static void grid_sample_grayscaleGrid(struct quirc_code *bor_encodedSymbol,
                                      const quirc_float_t *bor_transform, const uint8_t *bor_source_px,
                                      int width_px, int height_px) {
    uint8_t own_levelMap[QUIRC_MAX_GRID_SIZE * QUIRC_MAX_GRID_SIZE];
    int size_module = bor_encodedSymbol->size, dark = 255, light = 0;
    for (int verticalCoordinate_module = 0; verticalCoordinate_module < size_module;
         verticalCoordinate_module++)
        for (int horizontalCoordinate_module = 0; horizontalCoordinate_module < size_module;
             horizontalCoordinate_module++) {
            double horizontalAxis_module = horizontalCoordinate_module + 0.5,
                   verticalAxis_module = verticalCoordinate_module + 0.5;
            int intensity =
                pixel_sample_grayscalePixel(bor_source_px, width_px, height_px,
                                            bor_transform[0] * horizontalAxis_module +
                                                bor_transform[1] * verticalAxis_module + bor_transform[2],
                                            bor_transform[3] * horizontalAxis_module +
                                                bor_transform[4] * verticalAxis_module + bor_transform[5]);
            own_levelMap[verticalCoordinate_module * size_module + horizontalCoordinate_module] = intensity;
            if (intensity < dark)
                dark = intensity;
            if (intensity > light)
                light = intensity;
        }
    memset(bor_encodedSymbol->cell_bitmap, 0, (size_module * size_module + 7) / 8);
    for (int verticalCoordinate_module = 0; verticalCoordinate_module < size_module;
         verticalCoordinate_module++)
        for (int horizontalCoordinate_module = 0; horizontalCoordinate_module < size_module;
             horizontalCoordinate_module++) {
            int cellIndex_elem = verticalCoordinate_module * size_module + horizontalCoordinate_module;
            bor_encodedSymbol->cell_bitmap[cellIndex_elem >> 3] |=
                grid_is_blackModule(own_levelMap, size_module, horizontalCoordinate_module,
                                    verticalCoordinate_module, dark + light)
                << (cellIndex_elem & 7);
        }
}

#endif
