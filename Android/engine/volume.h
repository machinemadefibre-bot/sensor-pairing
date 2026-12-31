/* Camera centre in tray coordinates. A ray through a measured tray-plane
   point P crosses height z at P+(C-P)*z/H. The same z must satisfy both
   slot axes. The reference rectangles are the physical mold ROIs. */
static double volume_wrk_own_layout[103];
double *volume_wrk_get_slotLayout_bor(void) {
    return volume_wrk_own_layout;
}
static vision_point volume_wrk_camera_mm, volume_wrk_origin_mm;
static double volume_wrk_ratio;

/* Pinhole model, centred principal point and square pixels. If the
   camera supplies no focal length, minimize the equal-length and
   orthogonality residuals of the first two columns of K^-1 H.
   One pixel across the image regularizes the front-facing degeneracy. */
static void volume_wrk_calculate_pose(double centerHorizontalCoordinate_mm,
                                      double centerVerticalCoordinate_mm) {
    volume_wrk_origin_mm = (vision_point){centerHorizontalCoordinate_mm, centerVerticalCoordinate_mm};
    volume_wrk_ratio = 0;
    double imageWidth_px = volume_wrk_own_layout[0], imageHeight_px = volume_wrk_own_layout[1],
           focalLength_px = volume_wrk_own_layout[2];
    if (!(imageWidth_px > 0 && imageHeight_px > 0))
        return;
    vision_point horizontalAxis = {
        vision_wrk_projectionMatrix[0][0] - imageWidth_px * .5 * vision_wrk_projectionMatrix[2][0],
        vision_wrk_projectionMatrix[1][0] - imageHeight_px * .5 * vision_wrk_projectionMatrix[2][0]};
    vision_point verticalAxis = {
        vision_wrk_projectionMatrix[0][1] - imageWidth_px * .5 * vision_wrk_projectionMatrix[2][1],
        vision_wrk_projectionMatrix[1][1] - imageHeight_px * .5 * vision_wrk_projectionMatrix[2][1]};
    vision_point translation = {
        vision_wrk_projectionMatrix[0][2] - imageWidth_px * .5 * vision_wrk_projectionMatrix[2][2],
        vision_wrk_projectionMatrix[1][2] - imageHeight_px * .5 * vision_wrk_projectionMatrix[2][2]};
    double firstCoefficient = vision_wrk_projectionMatrix[2][0],
           secondCoefficient = vision_wrk_projectionMatrix[2][1],
           thirdCoefficient = vision_wrk_projectionMatrix[2][2];
    if (!(focalLength_px > 0)) {
        double priorFocalLength_px = fmax(imageWidth_px, imageHeight_px);
        double regularizer = (horizontalAxis.horizontalCoordinate * horizontalAxis.horizontalCoordinate +
                              horizontalAxis.verticalCoordinate * horizontalAxis.verticalCoordinate +
                              verticalAxis.horizontalCoordinate * verticalAxis.horizontalCoordinate +
                              verticalAxis.verticalCoordinate * verticalAxis.verticalCoordinate) /
                             (priorFocalLength_px * priorFocalLength_px * priorFocalLength_px);
        double squareDifference = firstCoefficient * firstCoefficient - secondCoefficient * secondCoefficient,
               doubleProduct = 2 * firstCoefficient * secondCoefficient;
        double squaredFocalLength_squarePixel =
            (regularizer * regularizer * priorFocalLength_px * priorFocalLength_px -
             squareDifference * (horizontalAxis.horizontalCoordinate * horizontalAxis.horizontalCoordinate +
                                 horizontalAxis.verticalCoordinate * horizontalAxis.verticalCoordinate -
                                 verticalAxis.horizontalCoordinate * verticalAxis.horizontalCoordinate -
                                 verticalAxis.verticalCoordinate * verticalAxis.verticalCoordinate) -
             doubleProduct * 2 *
                 (horizontalAxis.horizontalCoordinate * verticalAxis.horizontalCoordinate +
                  horizontalAxis.verticalCoordinate * verticalAxis.verticalCoordinate)) /
            (regularizer * regularizer + squareDifference * squareDifference + doubleProduct * doubleProduct);
        focalLength_px =
            squaredFocalLength_squarePixel > 0 ? sqrt(squaredFocalLength_squarePixel) : priorFocalLength_px;
    }
    firstCoefficient *= focalLength_px;
    secondCoefficient *= focalLength_px;
    thirdCoefficient *= focalLength_px;
    double horizontalSquare = horizontalAxis.horizontalCoordinate * horizontalAxis.horizontalCoordinate +
                              horizontalAxis.verticalCoordinate * horizontalAxis.verticalCoordinate +
                              firstCoefficient * firstCoefficient,
           verticalSquare = verticalAxis.horizontalCoordinate * verticalAxis.horizontalCoordinate +
                            verticalAxis.verticalCoordinate * verticalAxis.verticalCoordinate +
                            secondCoefficient * secondCoefficient;
    double axisProduct = horizontalAxis.horizontalCoordinate * verticalAxis.horizontalCoordinate +
                         horizontalAxis.verticalCoordinate * verticalAxis.verticalCoordinate +
                         firstCoefficient * secondCoefficient;
    double horizontalTranslationProduct =
               horizontalAxis.horizontalCoordinate * translation.horizontalCoordinate +
               horizontalAxis.verticalCoordinate * translation.verticalCoordinate +
               firstCoefficient * thirdCoefficient,
           verticalTranslationProduct = verticalAxis.horizontalCoordinate * translation.horizontalCoordinate +
                                        verticalAxis.verticalCoordinate * translation.verticalCoordinate +
                                        secondCoefficient * thirdCoefficient;
    double determinant = horizontalSquare * verticalSquare - axisProduct * axisProduct;
    if (!(determinant > 0))
        return;
    volume_wrk_camera_mm = (vision_point){
        (axisProduct * verticalTranslationProduct - verticalSquare * horizontalTranslationProduct) /
            determinant,
        (axisProduct * horizontalTranslationProduct - horizontalSquare * verticalTranslationProduct) /
            determinant};
    double cameraHeight_mm =
        fabs(vision_wrk_calculate_crossProduct(horizontalAxis, verticalAxis) * thirdCoefficient +
             vision_wrk_calculate_crossProduct(verticalAxis, translation) * firstCoefficient +
             vision_wrk_calculate_crossProduct(translation, horizontalAxis) * secondCoefficient) /
        sqrt(determinant * (horizontalSquare + verticalSquare) * .5);
    if (cameraHeight_mm > 10 && isfinite(cameraHeight_mm))
        volume_wrk_ratio = 10 / cameraHeight_mm;
}

/* Extremal projected offsets of the two faces, in reference-plane mm. */
static void volume_wrk_get_extent(double centerHorizontalCoordinate_mm, double centerVerticalCoordinate_mm,
                                  double *bor_regionWidth_mm, double *bor_regionHeight_mm) {
    volume_wrk_calculate_pose(centerHorizontalCoordinate_mm, centerVerticalCoordinate_mm);
    if (volume_wrk_ratio > 0) {
        /* Preserve decoding context for a full symbol centred on a face
           boundary. The 14 mm labels on the receiver molds span at most
           14 * sqrt(2) mm even when rotated. Other molds fall back to
           the narrowest opening.
           This padding never participates in the ray test. */
        double span_mm = fmin(*bor_regionWidth_mm, *bor_regionHeight_mm);
        if (tray_wrk_faceSlotCount_elem)
            span_mm = 20.;
        else
            for (int layoutIndex_elem = 3; layoutIndex_elem < 103; layoutIndex_elem += 4)
                if (volume_wrk_own_layout[layoutIndex_elem + 2] > 0 &&
                    volume_wrk_own_layout[layoutIndex_elem + 3] > 0)
                    span_mm = fmin(span_mm, fmin(volume_wrk_own_layout[layoutIndex_elem + 2],
                                                 volume_wrk_own_layout[layoutIndex_elem + 3]));
        /* At the 8/12/16 pixel-per-mm scales, padding each side by
           whole quarter millimetres keeps every original sample in phase. */
        double extra = (volume_wrk_ratio / (1 - volume_wrk_ratio));
        *bor_regionWidth_mm =
            1.15 * (*bor_regionWidth_mm) +
            .5 * ceil(2 * fmax(0, extra * (2 * fabs(centerHorizontalCoordinate_mm -
                                                    volume_wrk_camera_mm.horizontalCoordinate) +
                                           *bor_regionWidth_mm) +
                                      span_mm - .15 * (*bor_regionWidth_mm)));
        *bor_regionHeight_mm =
            1.15 * (*bor_regionHeight_mm) +
            .5 * ceil(2 * fmax(0, extra * (2 * fabs(centerVerticalCoordinate_mm -
                                                    volume_wrk_camera_mm.verticalCoordinate) +
                                           *bor_regionHeight_mm) +
                                      span_mm - .15 * (*bor_regionHeight_mm)));
    } else {
        *bor_regionWidth_mm *= 1.15;
        *bor_regionHeight_mm *= 1.15;
    }
}

static int volume_wrk_clip_extent(double offset, double direction, double halfExtent, double *bor_lowerRatio,
                                  double *bor_upperRatio) {
    if (direction == 0)
        return fabs(offset) < halfExtent;
    *bor_lowerRatio =
        fmax(*bor_lowerRatio, (-halfExtent - copysign(1., direction) * offset) / fabs(direction));
    *bor_upperRatio =
        fmin(*bor_upperRatio, (halfExtent - copysign(1., direction) * offset) / fabs(direction));
    return *bor_lowerRatio < *bor_upperRatio;
}
static int volume_wrk_is_insideVolume(vision_point offset, double halfWidth, double halfHeight,
                                      vision_point delta) {
    double lowerRatio = -volume_wrk_ratio, upperRatio = volume_wrk_ratio;
    return volume_wrk_clip_extent(offset.horizontalCoordinate, delta.horizontalCoordinate, halfWidth,
                                  &lowerRatio, &upperRatio) &&
           volume_wrk_clip_extent(offset.verticalCoordinate, delta.verticalCoordinate, halfHeight,
                                  &lowerRatio, &upperRatio);
}
static int volume_wrk_is_uniquePoint(vision_point offset, double halfWidth, double halfHeight) {
    if (tray_wrk_isCloseUp || !volume_wrk_ratio)
        return fabs(offset.horizontalCoordinate) < halfWidth && fabs(offset.verticalCoordinate) < halfHeight;
    vision_point absolute_mm = {volume_wrk_origin_mm.horizontalCoordinate + offset.horizontalCoordinate,
                                volume_wrk_origin_mm.verticalCoordinate + offset.verticalCoordinate};
    vision_point direction_mm = vision_wrk_subtract_point(volume_wrk_camera_mm, absolute_mm);
    if (!volume_wrk_is_insideVolume(offset, halfWidth, halfHeight, direction_mm))
        return 0;
    for (int layoutIndex_elem = 3; layoutIndex_elem < 103; layoutIndex_elem += 4) {
        const double *bor_row = volume_wrk_own_layout + layoutIndex_elem;
        if (bor_row[0] == volume_wrk_origin_mm.horizontalCoordinate &&
            bor_row[1] == volume_wrk_origin_mm.verticalCoordinate)
            continue;
        vision_point other_mm = {absolute_mm.horizontalCoordinate - bor_row[0],
                                 absolute_mm.verticalCoordinate - bor_row[1]};
        if (volume_wrk_is_insideVolume(other_mm, bor_row[2] * .5, bor_row[3] * .5, direction_mm))
            return 0;
    }
    return 1;
}
