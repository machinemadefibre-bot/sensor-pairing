#ifndef mac_grid_any_x_x_x_flag_isHeaderIncluded_x
#define mac_grid_any_x_x_x_flag_isHeaderIncluded_x

#include "pixels.h"
#include "quirc_internal.h"

/* Work in modules, not image blocks. A flat patch may be all ink or all
   paper. Fall back to the range of the symbol in that case. */
static inline int int_grid_wrk_is_blackModule_x_x_int_x(const uint8_t *prm_grid_wrk_bor_u8_ptrC_in_levelMap_x,
    int prm_grid_wrk_x_int_val_in_size_module,
    int prm_grid_wrk_x_int_val_in_horizontalCoordinate_module,
    int prm_grid_wrk_x_int_val_in_verticalCoordinate_module,
    int prm_grid_wrk_x_int_val_in_fallback_x) {
    int loc_grid_wrk_x_int_val_stat_minimum_x=255,loc_grid_wrk_x_int_val_stat_maximum_x=0;
    for (int loc_grid_wrk_x_int_val_idx_rowIndex_elem =
             prm_grid_wrk_x_int_val_in_verticalCoordinate_module ? prm_grid_wrk_x_int_val_in_verticalCoordinate_module - 1 : 0;
        loc_grid_wrk_x_int_val_idx_rowIndex_elem <= prm_grid_wrk_x_int_val_in_verticalCoordinate_module + 1 &&
        loc_grid_wrk_x_int_val_idx_rowIndex_elem < prm_grid_wrk_x_int_val_in_size_module;
        loc_grid_wrk_x_int_val_idx_rowIndex_elem++)
        for (int loc_grid_wrk_x_int_val_idx_columnIndex_elem =
                 prm_grid_wrk_x_int_val_in_horizontalCoordinate_module ? prm_grid_wrk_x_int_val_in_horizontalCoordinate_module - 1 : 0;
            loc_grid_wrk_x_int_val_idx_columnIndex_elem <= prm_grid_wrk_x_int_val_in_horizontalCoordinate_module + 1 &&
            loc_grid_wrk_x_int_val_idx_columnIndex_elem < prm_grid_wrk_x_int_val_in_size_module;
            loc_grid_wrk_x_int_val_idx_columnIndex_elem++) {
            int loc_grid_wrk_x_int_val_stat_intensity_x =
                prm_grid_wrk_bor_u8_ptrC_in_levelMap_x[loc_grid_wrk_x_int_val_idx_rowIndex_elem *
                                                           prm_grid_wrk_x_int_val_in_size_module +
                                                       loc_grid_wrk_x_int_val_idx_columnIndex_elem];
            if (loc_grid_wrk_x_int_val_stat_intensity_x < loc_grid_wrk_x_int_val_stat_minimum_x)
                loc_grid_wrk_x_int_val_stat_minimum_x = loc_grid_wrk_x_int_val_stat_intensity_x;
            if (loc_grid_wrk_x_int_val_stat_intensity_x > loc_grid_wrk_x_int_val_stat_maximum_x)
                loc_grid_wrk_x_int_val_stat_maximum_x = loc_grid_wrk_x_int_val_stat_intensity_x;
        }
    int loc_grid_wrk_x_int_val_stat_threshold_x = loc_grid_wrk_x_int_val_stat_maximum_x - loc_grid_wrk_x_int_val_stat_minimum_x > 24
                                                      ? loc_grid_wrk_x_int_val_stat_maximum_x + loc_grid_wrk_x_int_val_stat_minimum_x
                                                      : prm_grid_wrk_x_int_val_in_fallback_x;
    return 2 * prm_grid_wrk_bor_u8_ptrC_in_levelMap_x[prm_grid_wrk_x_int_val_in_verticalCoordinate_module *
                                                          prm_grid_wrk_x_int_val_in_size_module +
                                                      prm_grid_wrk_x_int_val_in_horizontalCoordinate_module] <
           loc_grid_wrk_x_int_val_stat_threshold_x;
}

/* The affine finder fit still describes this same candidate. Sample its
   module centres in gray before binarizing, leaving the corners intact. */
static void int_grid_wrk_sample_grayscaleGrid_x_x_void_x(struct quirc_code *prm_grid_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x,
    const quirc_float_t *prm_grid_wrk_bor_quircFloatT_ptrC_in_transform_x,
    const uint8_t *prm_grid_wrk_bor_u8_ptrC_in_source_px,
    int prm_grid_wrk_x_int_val_dim_width_px,
    int prm_grid_wrk_x_int_val_dim_height_px) {
    uint8_t loc_grid_wrk_own_u8_arr31329_stat_levelMap_x[QUIRC_MAX_GRID_SIZE*QUIRC_MAX_GRID_SIZE];
    int loc_grid_wrk_x_int_val_stat_size_module = prm_grid_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x->size,
        loc_grid_wrk_x_int_val_stat_dark_x = 255, loc_grid_wrk_x_int_val_stat_light_x = 0;
    for (int loc_grid_wrk_x_int_val_stat_verticalCoordinate_module = 0;
        loc_grid_wrk_x_int_val_stat_verticalCoordinate_module < loc_grid_wrk_x_int_val_stat_size_module;
        loc_grid_wrk_x_int_val_stat_verticalCoordinate_module++)
        for (int loc_grid_wrk_x_int_val_stat_horizontalCoordinate_module = 0;
            loc_grid_wrk_x_int_val_stat_horizontalCoordinate_module < loc_grid_wrk_x_int_val_stat_size_module;
            loc_grid_wrk_x_int_val_stat_horizontalCoordinate_module++) {
            double loc_grid_wrk_x_dbl_val_stat_horizontalAxis_module = loc_grid_wrk_x_int_val_stat_horizontalCoordinate_module + 0.5,
                   loc_grid_wrk_x_dbl_val_stat_verticalAxis_module = loc_grid_wrk_x_int_val_stat_verticalCoordinate_module + 0.5;
            int loc_grid_wrk_x_int_val_stat_intensity_x =
                int_pixel_wrk_sample_grayscalePixel_x_x_u8_x(prm_grid_wrk_bor_u8_ptrC_in_source_px,
                    prm_grid_wrk_x_int_val_dim_width_px,
                    prm_grid_wrk_x_int_val_dim_height_px,
                    prm_grid_wrk_bor_quircFloatT_ptrC_in_transform_x[0] * loc_grid_wrk_x_dbl_val_stat_horizontalAxis_module +
                        prm_grid_wrk_bor_quircFloatT_ptrC_in_transform_x[1] * loc_grid_wrk_x_dbl_val_stat_verticalAxis_module +
                        prm_grid_wrk_bor_quircFloatT_ptrC_in_transform_x[2],
                    prm_grid_wrk_bor_quircFloatT_ptrC_in_transform_x[3] * loc_grid_wrk_x_dbl_val_stat_horizontalAxis_module +
                        prm_grid_wrk_bor_quircFloatT_ptrC_in_transform_x[4] * loc_grid_wrk_x_dbl_val_stat_verticalAxis_module +
                        prm_grid_wrk_bor_quircFloatT_ptrC_in_transform_x[5]);
            loc_grid_wrk_own_u8_arr31329_stat_levelMap_x[loc_grid_wrk_x_int_val_stat_verticalCoordinate_module *
                                                             loc_grid_wrk_x_int_val_stat_size_module +
                                                         loc_grid_wrk_x_int_val_stat_horizontalCoordinate_module] =
                loc_grid_wrk_x_int_val_stat_intensity_x;
            if (loc_grid_wrk_x_int_val_stat_intensity_x < loc_grid_wrk_x_int_val_stat_dark_x)
                loc_grid_wrk_x_int_val_stat_dark_x = loc_grid_wrk_x_int_val_stat_intensity_x;
            if (loc_grid_wrk_x_int_val_stat_intensity_x > loc_grid_wrk_x_int_val_stat_light_x)
                loc_grid_wrk_x_int_val_stat_light_x = loc_grid_wrk_x_int_val_stat_intensity_x;
        }
    memset(prm_grid_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x->cell_bitmap,
        0,
        (loc_grid_wrk_x_int_val_stat_size_module * loc_grid_wrk_x_int_val_stat_size_module + 7) / 8);
    for (int loc_grid_wrk_x_int_val_stat_verticalCoordinate_module = 0;
        loc_grid_wrk_x_int_val_stat_verticalCoordinate_module < loc_grid_wrk_x_int_val_stat_size_module;
        loc_grid_wrk_x_int_val_stat_verticalCoordinate_module++)
        for (int loc_grid_wrk_x_int_val_stat_horizontalCoordinate_module = 0;
            loc_grid_wrk_x_int_val_stat_horizontalCoordinate_module < loc_grid_wrk_x_int_val_stat_size_module;
            loc_grid_wrk_x_int_val_stat_horizontalCoordinate_module++) {
            int loc_grid_wrk_x_int_val_idx_cellIndex_elem =
                loc_grid_wrk_x_int_val_stat_verticalCoordinate_module * loc_grid_wrk_x_int_val_stat_size_module +
                loc_grid_wrk_x_int_val_stat_horizontalCoordinate_module;
            prm_grid_wrk_bor_recQuircCode_ptr_io_encodedSymbol_x->cell_bitmap[loc_grid_wrk_x_int_val_idx_cellIndex_elem >> 3] |=
                int_grid_wrk_is_blackModule_x_x_int_x(loc_grid_wrk_own_u8_arr31329_stat_levelMap_x,
                    loc_grid_wrk_x_int_val_stat_size_module,
                    loc_grid_wrk_x_int_val_stat_horizontalCoordinate_module,
                    loc_grid_wrk_x_int_val_stat_verticalCoordinate_module,
                    loc_grid_wrk_x_int_val_stat_dark_x + loc_grid_wrk_x_int_val_stat_light_x)
                << (loc_grid_wrk_x_int_val_idx_cellIndex_elem & 7);
        }
}

#endif
