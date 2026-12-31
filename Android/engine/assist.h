/* A completed empty read grants one retry on the same frame and slot.
   Neither the proposal nor an old payload is an observation. */
static int assist_wrk_slotIndex_elem=-2;
static vision_point assist_wrk_center_mm;
static vision_point assist_wrk_halfExtent;

static void assist_wrk_clear_state(void) {
    assist_wrk_slotIndex_elem=-2;
}

static void assist_wrk_start_pass(
    int slotIndex_elem,
    double horizontal_mm,
    double vertical_mm,
    double halfWidth,
    double halfHeight) {
    assist_wrk_slotIndex_elem=slotIndex_elem;
    assist_wrk_center_mm=(vision_point){
        horizontal_mm,
        vertical_mm};
    assist_wrk_halfExtent=(vision_point){
        halfWidth,
        halfHeight};
}

/* The previous centre and the end of its radius are in tray mm or,
   for a close-up (-1), in sensor pixels. Project both so rotation and
   perspective do not distort the zoom estimate. A null return keeps
   the full read unchanged. The payload is borrowed until the next read. */
static const char *assist_wrk_read_region_bor_byte(
                         int slotIndex_elem,
                         double horizontal,
                         double vertical,
                         double edgeHorizontal,
                         double edgeVertical) {
    double halfWidth=assist_wrk_halfExtent.horizontalCoordinate;
    double halfHeight=assist_wrk_halfExtent.verticalCoordinate;
    vision_point center_px={horizontal,vertical};
    vision_point edge_px={edgeHorizontal,edgeVertical};
    const unsigned *bor_band_px=NULL;
    if (slotIndex_elem>=0) {
        if (!vision_wrk_isCalibrated || !volume_wrk_is_uniquePoint(
                vision_wrk_subtract_point((vision_point){horizontal,vertical},assist_wrk_center_mm),
                halfWidth,halfHeight)) return NULL;
        center_px=vision_wrk_map_point_px(horizontal,vertical);
        edge_px=vision_wrk_map_point_px(edgeHorizontal,edgeVertical);
        if (!vision_wrk_sourceHorizontalCoordinate_px && !vision_wrk_sourceVerticalCoordinate_px)
            bor_band_px=slot_wrk_get_band_bor_px(assist_wrk_center_mm.horizontalCoordinate,
                assist_wrk_center_mm.verticalCoordinate,2*halfWidth,2*halfHeight);
    }
    double radius_px=hypot(
        edge_px.horizontalCoordinate-center_px.horizontalCoordinate,edge_px.verticalCoordinate-center_px.verticalCoordinate);
    if (!(radius_px>0 && isfinite(radius_px) &&
          center_px.horizontalCoordinate>=vision_wrk_sourceHorizontalCoordinate_px && center_px.horizontalCoordinate-vision_wrk_sourceHorizontalCoordinate_px<vision_wrk_width_px &&
          center_px.verticalCoordinate>=vision_wrk_sourceVerticalCoordinate_px && center_px.verticalCoordinate-vision_wrk_sourceVerticalCoordinate_px<vision_wrk_height_px)) return NULL;
    /* Keep the whole diagonal and its quiet zone. Both the full frame
       and a remote slot use the same sensor band for interpolation. */
    double reach_px=2.5*radius_px;
    vision_point origin_px={
        fmax(bor_band_px?bor_band_px[0]:vision_wrk_sourceHorizontalCoordinate_px,floor(center_px.horizontalCoordinate-reach_px)),
        fmax(bor_band_px?bor_band_px[1]:vision_wrk_sourceVerticalCoordinate_px,floor(center_px.verticalCoordinate-reach_px))};
    vision_point end_px={
        fmin(bor_band_px?bor_band_px[2]:vision_wrk_sourceHorizontalCoordinate_px+(double)vision_wrk_width_px,ceil(center_px.horizontalCoordinate+reach_px)),
        fmin(bor_band_px?bor_band_px[3]:vision_wrk_sourceVerticalCoordinate_px+(double)vision_wrk_height_px,ceil(center_px.verticalCoordinate+reach_px))};
    /* Aim for eight samples per module on a minimum-size QR. Never
       magnify a single sensor pixel beyond that sampling pitch. */
    double magnification=fmin(8.,ceil((8.*21/sqrt(8.))/radius_px));
    double width_px=(end_px.horizontalCoordinate-origin_px.horizontalCoordinate-1)*magnification;
    double height_px=(end_px.verticalCoordinate-origin_px.verticalCoordinate-1)*magnification;
    if (!(width_px>=2 && width_px<=binding_maximumSamplingSide_px &&
          height_px>=2 && height_px<=binding_maximumSamplingSide_px)) return NULL;
    if (!vision_wrk_prepare_imageBuffer_bor_px((int)width_px,(int)height_px,1)) return NULL;
    double step_px=1./magnification;
    vision_wrk_extract_region(vision_wrk_own_workBuffer_px,(unsigned)(origin_px.horizontalCoordinate-vision_wrk_sourceHorizontalCoordinate_px),
                 (unsigned)(origin_px.verticalCoordinate-vision_wrk_sourceVerticalCoordinate_px),step_px);
    for (int passIndex_elem=0;passIndex_elem<2 && !vision_wrk_ambiguityStatus;passIndex_elem++) {
        if (passIndex_elem) {
            vision_wrk_filter_localNeighborhood(vision_wrk_own_decoder->image,(int)magnification,pixel_sharpen);
            memcpy(vision_wrk_own_workBuffer_px,vision_wrk_own_decoder->image,vision_wrk_decoderWidth_px*vision_wrk_decoderHeight_px);
        }
        quirc_begin(vision_wrk_own_decoder,NULL,NULL);
        vision_wrk_read_area(NULL, vision_wrk_own_workBuffer_px,pixel_original,step_px,halfWidth,halfHeight,0,&origin_px);
        if (!vision_wrk_ambiguityStatus) vision_wrk_read_area(NULL, quirc_begin(vision_wrk_own_decoder,NULL,NULL),pixel_hybridThreshold,
            step_px,halfWidth,halfHeight,0,&origin_px);
        if (!vision_wrk_ambiguityStatus) vision_wrk_read_area(NULL, quirc_begin(vision_wrk_own_decoder,NULL,NULL),pixel_localThreshold,
            step_px,halfWidth,halfHeight,0,&origin_px);
    }
    if (*vision_wrk_own_payload_byte && slotIndex_elem>=0)
        candidate_wrk_store_code(assist_wrk_center_mm.horizontalCoordinate,assist_wrk_center_mm.verticalCoordinate);
    return vision_wrk_own_payload_byte;
}

const char *assist_wrk_retry_region_bor_byte(int slotIndex_elem,
                         double horizontal,
                         double vertical,
                         double edgeHorizontal,
                         double edgeVertical) {
    if (assist_wrk_slotIndex_elem==-2 || slotIndex_elem!=assist_wrk_slotIndex_elem) return NULL;
    assist_wrk_clear_state();
    const char *bor_payload_byte=NULL;
    /* A tray crop is always checked against this frame's calibrated
       volume, including when its search centre came from the gyro. */
    if (motion_wrk_own_projection[8]) {
        vision_point prediction=motion_wrk_predict_point_px(
            (vision_point){horizontal,vertical},slotIndex_elem>=0);
        vision_point endpoint=motion_wrk_predict_point_px(
            (vision_point){edgeHorizontal,edgeVertical},slotIndex_elem>=0);
        if (slotIndex_elem>=0) {
            prediction=candidate_wrk_unproject_point_mm(prediction);
            endpoint=candidate_wrk_unproject_point_mm(endpoint);
        }
        bor_payload_byte=
            assist_wrk_read_region_bor_byte(slotIndex_elem,
            prediction.horizontalCoordinate,prediction.verticalCoordinate,endpoint.horizontalCoordinate,endpoint.verticalCoordinate);
    }
    if (!*vision_wrk_own_payload_byte && !vision_wrk_ambiguityStatus)
        bor_payload_byte=
            assist_wrk_read_region_bor_byte(slotIndex_elem,
            horizontal,vertical,edgeHorizontal,edgeVertical);
    if (!slotIndex_elem && !*vision_wrk_own_payload_byte && vision_wrk_isUnresolved && !vision_wrk_ambiguityStatus) vision_wrk_ambiguityStatus=2;
    if (*vision_wrk_own_payload_byte || vision_wrk_ambiguityStatus) candidate_wrk_clear_state();
    return bor_payload_byte;
}
