/* Crop coordinates are full-frame sensor pixels. Decode the unresampled
   candidate first. Preserve the WeChat scale schedule and border, using
   the official super-resolution network on small difficult crops. */
#include "wechat_sr.h"
static void candidate_wrk_retry_region(double left_px, double top_px, double right_px, double bottom_px,
                                       double halfWidth, double halfHeight, int isMarker) {
    double horizontalPadding_px = fmax(15., .1 * (right_px - left_px)),
           verticalPadding_px = fmax(15., .1 * (bottom_px - top_px));
    /* The main scanner must see exactly the same pixels as a slot
       worker holding a copy of its sampling band, including at edges. */
    if (!isMarker && !tray_wrk_isCloseUp && !vision_wrk_sourceHorizontalCoordinate_px &&
        !vision_wrk_sourceVerticalCoordinate_px) {
        vision_point center_mm = volume_wrk_origin_mm;
        const unsigned *bor_band_px = slot_wrk_get_band_bor_px(
            center_mm.horizontalCoordinate, center_mm.verticalCoordinate, 2 * halfWidth, 2 * halfHeight);
        if (bor_band_px) {
            left_px = fmax(left_px, bor_band_px[0] + horizontalPadding_px);
            top_px = fmax(top_px, bor_band_px[1] + verticalPadding_px);
            right_px = fmin(right_px, bor_band_px[2] - horizontalPadding_px);
            bottom_px = fmin(bottom_px, bor_band_px[3] - verticalPadding_px);
        }
    }
    double cropLeft_px =
        fmax(0., floor(left_px - vision_wrk_sourceHorizontalCoordinate_px - horizontalPadding_px));
    double cropTop_px = fmax(0., floor(top_px - vision_wrk_sourceVerticalCoordinate_px - verticalPadding_px));
    double cropWidth_px = fmin(vision_wrk_width_px, ceil(right_px - vision_wrk_sourceHorizontalCoordinate_px +
                                                         horizontalPadding_px)) -
                          cropLeft_px;
    double cropHeight_px =
        fmin(vision_wrk_height_px,
             ceil(bottom_px - vision_wrk_sourceVerticalCoordinate_px + verticalPadding_px)) -
        cropTop_px;
    if (!(cropWidth_px >= 2 && cropHeight_px >= 2))
        return;
    unsigned leftOffset_px = (unsigned)cropLeft_px, topOffset_px = (unsigned)cropTop_px;
    vision_point origin_px = {cropLeft_px + vision_wrk_sourceHorizontalCoordinate_px,
                              cropTop_px + vision_wrk_sourceVerticalCoordinate_px};
    int isSmall = cropWidth_px < 320 || cropHeight_px < 320;
    int isLarge = !isSmall && fmax(cropWidth_px, cropHeight_px) >= 640;
    unsigned cornerMask_bit = vision_wrk_cornerPresenceMask_bit;
    for (int scaleIndex_elem = 0; scaleIndex_elem < 2 + isSmall; scaleIndex_elem++) {
        double step_px = isSmall && scaleIndex_elem == 1 ? .5 : (scaleIndex_elem == 0) != isLarge ? 1. : 2.;
        if (fmax(cropWidth_px, cropHeight_px) > (step_px * binding_maximumSamplingSide_px + (step_px == .5)))
            continue;
        int width_px = (int)floor(cropWidth_px / step_px) - (step_px == .5);
        int height_px = (int)floor(cropHeight_px / step_px) - (step_px == .5);
        if (!binding_is_validRegion(width_px, height_px))
            continue;
        uint8_t *bor_image_px = vision_wrk_prepare_imageBuffer_bor_px(width_px, height_px, 1);
        if (!bor_image_px)
            continue;
        /* vision_wrk_process_singleCodePass already exhausted original, local and hybrid on
           the unchanged full-size close-up before trying its proposals.
           Reuse only that empty result. Other crops and scales still run. */
        if (!isMarker && tray_wrk_isCloseUp && !*vision_wrk_own_payload_byte && step_px == 1. &&
            origin_px.horizontalCoordinate == 0. && origin_px.verticalCoordinate == 0. &&
            cropWidth_px == vision_wrk_width_px && cropHeight_px == vision_wrk_height_px)
            continue;
        if (step_px == .5 && cropWidth_px * cropHeight_px < 160 * 160) {
            /* The decoder image holds the packed input. Only after inference
               does the decoder reuse it for thresholding. */
            for (unsigned rowIndex_elem = 0; rowIndex_elem < (unsigned)cropHeight_px; rowIndex_elem++)
                memcpy(bor_image_px + rowIndex_elem * (unsigned)cropWidth_px,
                       vision_wrk_own_grayscaleImage_px +
                           (topOffset_px + rowIndex_elem) * vision_wrk_width_px + leftOffset_px,
                       (unsigned)cropWidth_px);
            if (!weChatSuperResolution_enhance_image(bor_image_px, (int)cropWidth_px, (int)cropHeight_px,
                                                     vision_wrk_own_workBuffer_px))
                continue;
        } else if (step_px == 2.) {
            for (int rowIndex_elem = 0; rowIndex_elem < height_px; rowIndex_elem++) {
                const uint8_t *bor_row_px = vision_wrk_own_grayscaleImage_px +
                                            (topOffset_px + 2 * rowIndex_elem) * vision_wrk_width_px +
                                            leftOffset_px;
                for (int columnIndex_elem = 0; columnIndex_elem < width_px; columnIndex_elem++) {
                    const uint8_t *bor_sample_px = bor_row_px + 2 * columnIndex_elem;
                    vision_wrk_own_workBuffer_px[rowIndex_elem * width_px + columnIndex_elem] =
                        (uint8_t)((bor_sample_px[0] + bor_sample_px[1] + bor_sample_px[vision_wrk_width_px] +
                                   bor_sample_px[vision_wrk_width_px + 1] + 2) /
                                  4);
                }
            }
        } else
            vision_wrk_extract_region(vision_wrk_own_workBuffer_px, leftOffset_px, topOffset_px, step_px);
        if (isMarker) {
            memcpy(bor_image_px, vision_wrk_own_workBuffer_px,
                   vision_wrk_decoderWidth_px * vision_wrk_decoderHeight_px);
            vision_wrk_scan_marker(bor_image_px, pixel_original, leftOffset_px, topOffset_px, step_px);
            if (!vision_wrk_fatalError)
                vision_wrk_scan_marker(quirc_begin(vision_wrk_own_decoder, NULL, NULL), pixel_hybridThreshold,
                                       leftOffset_px, topOffset_px, step_px);
            if (!vision_wrk_fatalError)
                vision_wrk_scan_marker(quirc_begin(vision_wrk_own_decoder, NULL, NULL), pixel_localThreshold,
                                       leftOffset_px, topOffset_px, step_px);
            if (vision_wrk_fatalError || vision_wrk_cornerPresenceMask_bit != cornerMask_bit)
                return;
        } else {
            recovery_rejectedGridList failureList;
            failureList.rejectedGridCount_elem = 0;
            vision_wrk_read_area(&failureList, vision_wrk_own_workBuffer_px, pixel_original, step_px,
                                 halfWidth, halfHeight, 0, &origin_px);
            if (!vision_wrk_ambiguityStatus)
                vision_wrk_read_area(&failureList, quirc_begin(vision_wrk_own_decoder, NULL, NULL),
                                     pixel_hybridThreshold, step_px, halfWidth, halfHeight, 0, &origin_px);
            if (!vision_wrk_ambiguityStatus)
                vision_wrk_read_area(&failureList, quirc_begin(vision_wrk_own_decoder, NULL, NULL),
                                     pixel_localThreshold, step_px, halfWidth, halfHeight, 0, &origin_px);
            if (vision_wrk_ambiguityStatus || *vision_wrk_own_payload_byte)
                return;
        }
    }
}

static void candidate_wrk_restore_region(double halfWidth, double halfHeight) {
    if (!*vision_wrk_own_payload_byte && !vision_wrk_ambiguityStatus && candidate_wrk_supportCount_elem) {
        double reach_px = (candidate_wrk_supportCount_elem == 1   ? 4.
                           : candidate_wrk_supportCount_elem == 2 ? 2.5
                                                                  : 2.) *
                          candidate_wrk_proposal_px.radius;
        candidate_wrk_retry_region(candidate_wrk_proposal_px.horizontalCoordinate - reach_px,
                                   candidate_wrk_proposal_px.verticalCoordinate - reach_px,
                                   candidate_wrk_proposal_px.horizontalCoordinate + reach_px,
                                   candidate_wrk_proposal_px.verticalCoordinate + reach_px, halfWidth,
                                   halfHeight, 0);
    }
    if (*vision_wrk_own_payload_byte || vision_wrk_ambiguityStatus)
        candidate_wrk_clear_state();
}

/* The full-frame network runs once, only if the ordinary marker sweep
   or close-up could not read the frame. A box never counts as a marker.
   Check every proposal through the same QR and identity checks. */
#include "wechat_detector.h"
static void candidate_wrk_detect_code(int isMarker) {
    float own_box_px[100][5];
    int proposalCount_elem = weChatDetection_detect_code(
        vision_wrk_own_grayscaleImage_px, (int)vision_wrk_width_px, (int)vision_wrk_height_px, own_box_px);
    for (int boxIndex_elem = 0; boxIndex_elem < proposalCount_elem; boxIndex_elem++) {
        const float *bor_box_px = own_box_px[boxIndex_elem];
        vision_detection candidate_px = {
            .5 * (bor_box_px[0] + bor_box_px[2]), .5 * (bor_box_px[1] + bor_box_px[3]),
            .25 * hypot(bor_box_px[2] - bor_box_px[0], bor_box_px[3] - bor_box_px[1])};
        if (isMarker) {
            int isKnown = 0;
            for (int markerIndex_elem = 0; markerIndex_elem < 4; markerIndex_elem++)
                if ((vision_wrk_cornerPresenceMask_bit & binding_get_cornerBit_bit(markerIndex_elem)) &&
                    hypot(vision_wrk_own_corner_px[markerIndex_elem].horizontalCoordinate -
                              candidate_px.horizontalCoordinate,
                          vision_wrk_own_corner_px[markerIndex_elem].verticalCoordinate -
                              candidate_px.verticalCoordinate) < candidate_px.radius)
                    isKnown = 1;
            if (isKnown)
                continue;
        }
        unsigned cornerMask_bit = vision_wrk_cornerPresenceMask_bit;
        candidate_wrk_retry_region(bor_box_px[0], bor_box_px[1], bor_box_px[2], bor_box_px[3],
                                   vision_wrk_width_px, vision_wrk_height_px, isMarker);
        if (isMarker ? vision_wrk_fatalError : vision_wrk_ambiguityStatus) {
            candidate_wrk_clear_state();
            return;
        }
        if (cornerMask_bit == vision_wrk_cornerPresenceMask_bit && candidate_wrk_supportCount_elem < 4) {
            candidate_wrk_proposal_px = candidate_px;
            candidate_wrk_supportCount_elem = 4;
        }
    }
    if (isMarker ? __builtin_popcount(vision_wrk_cornerPresenceMask_bit) >= 3 : *vision_wrk_own_payload_byte)
        candidate_wrk_clear_state();
}
