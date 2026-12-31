/* Separate test translation unit. The measured kernels are the production
   functions, with their inputs and outputs resident in linear memory. */
#include "vision.c"
uint8_t *testVector_get_grayscaleImage_bor_px(void) {
    return vision_wrk_own_grayscaleImage_px;
}
void testVector_reset_rowCount(void) {
    vision_wrk_loadedRowCount_row = 0;
}
uint8_t *testVector_prepare_imageBuffer_bor_px(int width_px, int height_px) {
    return vision_wrk_prepare_imageBuffer_bor_px(width_px, height_px, 1);
}
uint8_t *testVector_get_workBuffer_bor_px(void) {
    return vision_wrk_own_workBuffer_px;
}
void testVector_smooth_image(void) {
    vision_wrk_denoise_image(vision_wrk_own_decoder->image);
}
void testVector_filter_image(int radius_px, int filterType) {
    vision_wrk_filter_localNeighborhood(vision_wrk_own_decoder->image, radius_px, filterType);
}
void testVector_extract_region(unsigned horizontalCoordinate_px, unsigned verticalCoordinate_px,
                               double scale) {
    vision_wrk_extract_region(vision_wrk_own_decoder->image, horizontalCoordinate_px, verticalCoordinate_px,
                              scale);
}
double *testVector_get_projectionMatrix_bor(void) {
    return vision_wrk_projectionMatrix[0];
}
void testVector_rectify_image(double centerHorizontalCoordinate_mm, double centerVerticalCoordinate_mm,
                              double samplingDensity_pxPerMm) {
    vision_wrk_rectify_image(vision_wrk_own_decoder->image, centerHorizontalCoordinate_mm,
                             centerVerticalCoordinate_mm, samplingDensity_pxPerMm);
}
