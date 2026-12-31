#ifndef slot_isHeaderIncluded
#define slot_isHeaderIncluded

uint8_t *slot_wrk_get_source_bor_px(void) {
    return vision_wrk_own_grayscaleImage_px;
}
double *slot_wrk_get_projectionMatrix_bor(void) {
    return vision_wrk_projectionMatrix[0];
}
unsigned slot_wrk_get_width_px(void) {
    return vision_wrk_width_px;
}

/* Enclose every scale using the exact raster radii from vision_wrk_read_slot_bor_byte.
   Bound each numerator and the denominator separately using the same
   binary64 operations as rectify(). Keep singular projections local. */
const unsigned *slot_wrk_get_band_bor_px(double centerHorizontalCoordinate_mm,
                                         double centerVerticalCoordinate_mm, double regionWidth_mm,
                                         double regionHeight_mm) {
    static unsigned own_band_px[4];
    double horizontalDifference_mm = 0, verticalDifference_mm = 0;
    volume_wrk_get_extent(centerHorizontalCoordinate_mm, centerVerticalCoordinate_mm, &regionWidth_mm,
                          &regionHeight_mm);
    for (size_t pitchIndex_elem = 0; pitchIndex_elem < sizeof vision_wrk_own_samplingPitch_pxPerMm /
                                                           sizeof *vision_wrk_own_samplingPitch_pxPerMm;
         pitchIndex_elem++) {
        double samplingDensity_pxPerMm =
            fmin(vision_wrk_own_samplingPitch_pxPerMm[pitchIndex_elem],
                 binding_maximumSamplingSide_px / fmax(regionWidth_mm, regionHeight_mm));
        if (!(samplingDensity_pxPerMm > 0))
            return NULL;
        horizontalDifference_mm =
            fmax(horizontalDifference_mm,
                 lround(regionWidth_mm * samplingDensity_pxPerMm) * 0.5 / samplingDensity_pxPerMm);
        verticalDifference_mm =
            fmax(verticalDifference_mm,
                 lround(regionHeight_mm * samplingDensity_pxPerMm) * 0.5 / samplingDensity_pxPerMm);
    }
    double own_low[3] = {INFINITY, INFINITY, INFINITY};
    double own_high[3] = {-INFINITY, -INFINITY, -INFINITY};
    for (int cornerIndex_elem = 0; cornerIndex_elem < 4; cornerIndex_elem++) {
        double horizontalCoordinate_mm = (cornerIndex_elem & 1)
                                             ? centerHorizontalCoordinate_mm + horizontalDifference_mm
                                             : centerHorizontalCoordinate_mm - horizontalDifference_mm,
               verticalCoordinate_mm = (cornerIndex_elem & 2)
                                           ? centerVerticalCoordinate_mm + verticalDifference_mm
                                           : centerVerticalCoordinate_mm - verticalDifference_mm;
        for (int axisIndex_elem = 0; axisIndex_elem < 3; axisIndex_elem++) {
            double value = vision_wrk_apply_affineTransform(vision_wrk_projectionMatrix[axisIndex_elem],
                                                            horizontalCoordinate_mm, verticalCoordinate_mm);
            if (!isfinite(value))
                return NULL;
            own_low[axisIndex_elem] = fmin(own_low[axisIndex_elem], value);
            own_high[axisIndex_elem] = fmax(own_high[axisIndex_elem], value);
        }
    }
    double minimumDepth = own_low[2], maximumDepth = own_high[2];
    if (minimumDepth <= 0 && maximumDepth >= 0)
        return NULL;
    unsigned own_size_px[2] = {vision_wrk_width_px, vision_wrk_height_px};
    for (int axisIndex_elem = 0; axisIndex_elem < 2; axisIndex_elem++) {
        double minimum_px =
            fmin(fmin(own_low[axisIndex_elem] / minimumDepth, own_low[axisIndex_elem] / maximumDepth),
                 fmin(own_high[axisIndex_elem] / minimumDepth, own_high[axisIndex_elem] / maximumDepth));
        double maximum_px =
            fmax(fmax(own_low[axisIndex_elem] / minimumDepth, own_low[axisIndex_elem] / maximumDepth),
                 fmax(own_high[axisIndex_elem] / minimumDepth, own_high[axisIndex_elem] / maximumDepth));
        /* One extra sensor pixel on each side for the Laplacian. */
        own_band_px[axisIndex_elem] =
            (unsigned)fmax(0, fmin(own_size_px[axisIndex_elem] - 1, minimum_px - 1));
        own_band_px[axisIndex_elem + 2] =
            (unsigned)fmax(1, fmin(own_size_px[axisIndex_elem], maximum_px + 3));
    }
    if ((own_band_px[2] - own_band_px[0]) * (own_band_px[3] - own_band_px[1]) ==
        vision_wrk_width_px * vision_wrk_height_px)
        return NULL;
    return own_band_px;
}

uint8_t *slot_wrk_prepare_region_bor_px(unsigned width_px, unsigned height_px, unsigned horizontalOrigin_px,
                                        unsigned verticalOrigin_px) {
    if (!vision_wrk_prepare_frame_bor_px(width_px, height_px))
        return NULL;
    vision_wrk_sourceHorizontalCoordinate_px = horizontalOrigin_px;
    vision_wrk_sourceVerticalCoordinate_px = verticalOrigin_px;
    vision_wrk_isCalibrated = 1;
    return vision_wrk_own_grayscaleImage_px;
}

/* On an independent frame, volume_wrk_get_slotLayout_bor holds the four measured x,y
   pairs and input holds the cabinet identity. With every corner already
   observed, these passes can only reject a conflicting observation.
   Passes 8..11 include each filter's source, also on the short schedule. */
int tray_wrk_validate_projection(int version) {
    memset(tray_wrk_own_displacement_px, 0, sizeof tray_wrk_own_displacement_px);
    vision_wrk_cornerPresenceMask_bit = 15;
    vision_wrk_fatalError = 0;
    vision_wrk_cornerIssue = -1;
    tray_wrk_protocolVersion = version;
    memcpy(tray_wrk_own_doorIdentifier_byte, pairing_get_inputBuffer_bor_byte(),
           sizeof tray_wrk_own_doorIdentifier_byte);
    for (unsigned markerIndex_elem = 0; markerIndex_elem < 4; ++markerIndex_elem) {
        vision_wrk_own_corner_px[markerIndex_elem] =
            (vision_point){volume_wrk_get_slotLayout_bor()[2 * markerIndex_elem],
                           volume_wrk_get_slotLayout_bor()[2 * markerIndex_elem + 1]};
    }
    for (unsigned passIndex_elem = 8; passIndex_elem < 12; ++passIndex_elem)
        if (vision_wrk_process_markerPass(passIndex_elem))
            return 0;
    memcpy(volume_wrk_get_slotLayout_bor() + 8, tray_wrk_own_displacement_px,
           sizeof tray_wrk_own_displacement_px);
    return 1;
}

/* Every measured center is in the disk returned by the independent
   worker. Accept only when that entire disk lies inside the original
   conflict threshold. Leave a margin for rounded distances and sums.
   The caller separately verifies identity and protocol. */
int tray_wrk_accept_observation(int markerIndex_elem, double horizontal_px, double vertical_px,
                                double displacement_px) {
    if (vision_wrk_cornerPresenceMask_bit != 15 || (unsigned)markerIndex_elem >= 4 || !(displacement_px >= 0))
        return 0;
    double tolerance_px = fmax(vision_wrk_width_px, vision_wrk_height_px) * .01;
    return hypot(vision_wrk_own_corner_px[markerIndex_elem].horizontalCoordinate - horizontal_px,
                 vision_wrk_own_corner_px[markerIndex_elem].verticalCoordinate - vertical_px) +
               displacement_px <
           tolerance_px * (1. - 16. * 0x1p-52);
}

#endif
