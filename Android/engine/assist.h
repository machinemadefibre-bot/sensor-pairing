/* A completed empty read grants one retry on the same frame and slot.
   Neither the proposal nor an old payload is an observation. */
static int internal_assist_workerThread_owned_int_value_index_slot_x=-2;
static Point internal_assist_workerThread_owned_point_value_state_center_millimeter;
static Point internal_assist_workerThread_owned_point_value_state_halfExtent_x;

static void internal_assist_workerThread_x_void_function_result_clear_x(void) {
    internal_assist_workerThread_owned_int_value_index_slot_x=-2;
}

static void internal_assist_workerThread_x_void_function_result_begin_x(
    int parameter_assist_workerThread_owned_int_value_index_slot_x,
    double parameter_assist_workerThread_owned_double_value_input_horizontal_millimeter,
    double parameter_assist_workerThread_owned_double_value_input_vertical_millimeter,
    double parameter_assist_workerThread_owned_double_value_input_halfWidth_x,
    double parameter_assist_workerThread_owned_double_value_input_halfHeight_x) {
    internal_assist_workerThread_owned_int_value_index_slot_x=parameter_assist_workerThread_owned_int_value_index_slot_x;
    internal_assist_workerThread_owned_point_value_state_center_millimeter=(Point){
        parameter_assist_workerThread_owned_double_value_input_horizontal_millimeter,
        parameter_assist_workerThread_owned_double_value_input_vertical_millimeter};
    internal_assist_workerThread_owned_point_value_state_halfExtent_x=(Point){
        parameter_assist_workerThread_owned_double_value_input_halfWidth_x,
        parameter_assist_workerThread_owned_double_value_input_halfHeight_x};
}

/* The previous centre and the end of its radius are in tray mm or,
   for a close-up (-1), in sensor pixels. Project both so rotation and
   perspective do not distort the zoom estimate. A null return keeps
   the full read unchanged. The payload is borrowed until the next read. */
static const char *internal_assist_workerThread_borrowed_char_functionPtrConst_result_readRegion_byte(
                         int parameter_assist_workerThread_owned_int_value_index_slot_x,
                         double parameter_assist_workerThread_owned_double_value_input_horizontal_x,
                         double parameter_assist_workerThread_owned_double_value_input_vertical_x,
                         double parameter_assist_workerThread_owned_double_value_input_edgeHorizontal_x,
                         double parameter_assist_workerThread_owned_double_value_input_edgeVertical_x) {
    double local_assist_workerThread_owned_double_value_input_halfWidth_x=internal_assist_workerThread_owned_point_value_state_halfExtent_x.x;
    double local_assist_workerThread_owned_double_value_input_halfHeight_x=internal_assist_workerThread_owned_point_value_state_halfExtent_x.y;
    Point local_assist_workerThread_owned_point_value_state_center_pixel={parameter_assist_workerThread_owned_double_value_input_horizontal_x,parameter_assist_workerThread_owned_double_value_input_vertical_x};
    Point local_assist_workerThread_owned_point_value_state_edge_pixel={parameter_assist_workerThread_owned_double_value_input_edgeHorizontal_x,parameter_assist_workerThread_owned_double_value_input_edgeVertical_x};
    const unsigned *local_assist_workerThread_borrowed_unsignedInt_ptrConst_input_band_pixel=NULL;
    if (parameter_assist_workerThread_owned_int_value_index_slot_x>=0) {
        if (!calibrated || !internal_volume_workerThread_x_int_function_result_unique_x(
                minus((Point){parameter_assist_workerThread_owned_double_value_input_horizontal_x,parameter_assist_workerThread_owned_double_value_input_vertical_x},internal_assist_workerThread_owned_point_value_state_center_millimeter),
                local_assist_workerThread_owned_double_value_input_halfWidth_x,local_assist_workerThread_owned_double_value_input_halfHeight_x)) return NULL;
        local_assist_workerThread_owned_point_value_state_center_pixel=map(parameter_assist_workerThread_owned_double_value_input_horizontal_x,parameter_assist_workerThread_owned_double_value_input_vertical_x);
        local_assist_workerThread_owned_point_value_state_edge_pixel=map(parameter_assist_workerThread_owned_double_value_input_edgeHorizontal_x,parameter_assist_workerThread_owned_double_value_input_edgeVertical_x);
        if (!source_x && !source_y)
            local_assist_workerThread_borrowed_unsignedInt_ptrConst_input_band_pixel=slot_band(internal_assist_workerThread_owned_point_value_state_center_millimeter.x,
                internal_assist_workerThread_owned_point_value_state_center_millimeter.y,2*local_assist_workerThread_owned_double_value_input_halfWidth_x,2*local_assist_workerThread_owned_double_value_input_halfHeight_x);
    }
    double local_assist_workerThread_owned_double_value_length_radius_pixel=hypot(
        local_assist_workerThread_owned_point_value_state_edge_pixel.x-local_assist_workerThread_owned_point_value_state_center_pixel.x,local_assist_workerThread_owned_point_value_state_edge_pixel.y-local_assist_workerThread_owned_point_value_state_center_pixel.y);
    if (!(local_assist_workerThread_owned_double_value_length_radius_pixel>0 && isfinite(local_assist_workerThread_owned_double_value_length_radius_pixel) &&
          local_assist_workerThread_owned_point_value_state_center_pixel.x>=source_x && local_assist_workerThread_owned_point_value_state_center_pixel.x-source_x<width &&
          local_assist_workerThread_owned_point_value_state_center_pixel.y>=source_y && local_assist_workerThread_owned_point_value_state_center_pixel.y-source_y<height)) return NULL;
    /* Keep the whole diagonal and its quiet zone. Both the full frame
       and a remote slot use the same sensor band for interpolation. */
    double local_assist_workerThread_owned_double_value_length_reach_pixel=2.5*local_assist_workerThread_owned_double_value_length_radius_pixel;
    Point local_assist_workerThread_owned_point_value_state_origin_pixel={
        fmax(local_assist_workerThread_borrowed_unsignedInt_ptrConst_input_band_pixel?local_assist_workerThread_borrowed_unsignedInt_ptrConst_input_band_pixel[0]:source_x,floor(local_assist_workerThread_owned_point_value_state_center_pixel.x-local_assist_workerThread_owned_double_value_length_reach_pixel)),
        fmax(local_assist_workerThread_borrowed_unsignedInt_ptrConst_input_band_pixel?local_assist_workerThread_borrowed_unsignedInt_ptrConst_input_band_pixel[1]:source_y,floor(local_assist_workerThread_owned_point_value_state_center_pixel.y-local_assist_workerThread_owned_double_value_length_reach_pixel))};
    Point local_assist_workerThread_owned_point_value_state_end_pixel={
        fmin(local_assist_workerThread_borrowed_unsignedInt_ptrConst_input_band_pixel?local_assist_workerThread_borrowed_unsignedInt_ptrConst_input_band_pixel[2]:source_x+(double)width,ceil(local_assist_workerThread_owned_point_value_state_center_pixel.x+local_assist_workerThread_owned_double_value_length_reach_pixel)),
        fmin(local_assist_workerThread_borrowed_unsignedInt_ptrConst_input_band_pixel?local_assist_workerThread_borrowed_unsignedInt_ptrConst_input_band_pixel[3]:source_y+(double)height,ceil(local_assist_workerThread_owned_point_value_state_center_pixel.y+local_assist_workerThread_owned_double_value_length_reach_pixel))};
    /* Aim for eight samples per module on a minimum-size QR. Never
       magnify a single sensor pixel beyond that sampling pitch. */
    double local_assist_workerThread_owned_double_value_state_magnification_x=fmin(8.,ceil((8.*21/sqrt(8.))/local_assist_workerThread_owned_double_value_length_radius_pixel));
    double local_assist_workerThread_owned_double_value_length_width_pixel=(local_assist_workerThread_owned_point_value_state_end_pixel.x-local_assist_workerThread_owned_point_value_state_origin_pixel.x-1)*local_assist_workerThread_owned_double_value_state_magnification_x;
    double local_assist_workerThread_owned_double_value_length_height_pixel=(local_assist_workerThread_owned_point_value_state_end_pixel.y-local_assist_workerThread_owned_point_value_state_origin_pixel.y-1)*local_assist_workerThread_owned_double_value_state_magnification_x;
    if (!(local_assist_workerThread_owned_double_value_length_width_pixel>=2 && local_assist_workerThread_owned_double_value_length_width_pixel<=MAX_SAMPLING_SIDE &&
          local_assist_workerThread_owned_double_value_length_height_pixel>=2 && local_assist_workerThread_owned_double_value_length_height_pixel<=MAX_SAMPLING_SIDE)) return NULL;
    if (!prepare((int)local_assist_workerThread_owned_double_value_length_width_pixel,(int)local_assist_workerThread_owned_double_value_length_height_pixel,1)) return NULL;
    double local_assist_workerThread_owned_double_value_state_step_pixel=1./local_assist_workerThread_owned_double_value_state_magnification_x;
    extract(work,(unsigned)(local_assist_workerThread_owned_point_value_state_origin_pixel.x-source_x),
                 (unsigned)(local_assist_workerThread_owned_point_value_state_origin_pixel.y-source_y),local_assist_workerThread_owned_double_value_state_step_pixel);
    for (int local_assist_workerThread_owned_int_value_index_pass_element=0;local_assist_workerThread_owned_int_value_index_pass_element<2 && !ambiguity;local_assist_workerThread_owned_int_value_index_pass_element++) {
        if (local_assist_workerThread_owned_int_value_index_pass_element) {
            local_filter(qr->image,(int)local_assist_workerThread_owned_double_value_state_magnification_x,SHARPEN);
            memcpy(work,qr->image,qw*qh);
        }
        quirc_begin(qr,NULL,NULL);
        read_area(work,ORIGINAL,local_assist_workerThread_owned_double_value_state_step_pixel,local_assist_workerThread_owned_double_value_input_halfWidth_x,local_assist_workerThread_owned_double_value_input_halfHeight_x,0,&local_assist_workerThread_owned_point_value_state_origin_pixel);
        if (!ambiguity) read_area(quirc_begin(qr,NULL,NULL),file_hybrid_workerThread_x_enumFilter_value_input_hybrid_x,
            local_assist_workerThread_owned_double_value_state_step_pixel,local_assist_workerThread_owned_double_value_input_halfWidth_x,local_assist_workerThread_owned_double_value_input_halfHeight_x,0,&local_assist_workerThread_owned_point_value_state_origin_pixel);
        if (!ambiguity) read_area(quirc_begin(qr,NULL,NULL),LOCAL,
            local_assist_workerThread_owned_double_value_state_step_pixel,local_assist_workerThread_owned_double_value_input_halfWidth_x,local_assist_workerThread_owned_double_value_input_halfHeight_x,0,&local_assist_workerThread_owned_point_value_state_origin_pixel);
    }
    if (*payload && parameter_assist_workerThread_owned_int_value_index_slot_x>=0)
        internal_candidate_workerThread_x_void_function_result_store_x(internal_assist_workerThread_owned_point_value_state_center_millimeter.x,internal_assist_workerThread_owned_point_value_state_center_millimeter.y);
    return payload;
}

const char *retry_region(int parameter_assist_workerThread_owned_int_value_index_slot_x,
                         double parameter_assist_workerThread_owned_double_value_input_horizontal_x,
                         double parameter_assist_workerThread_owned_double_value_input_vertical_x,
                         double parameter_assist_workerThread_owned_double_value_input_edgeHorizontal_x,
                         double parameter_assist_workerThread_owned_double_value_input_edgeVertical_x) {
    if (internal_assist_workerThread_owned_int_value_index_slot_x==-2 || parameter_assist_workerThread_owned_int_value_index_slot_x!=internal_assist_workerThread_owned_int_value_index_slot_x) return NULL;
    internal_assist_workerThread_x_void_function_result_clear_x();
    const char *local_assist_workerThread_borrowed_char_ptrConst_result_payload_byte=NULL;
    /* A tray crop is always checked against this frame's calibrated
       volume, including when its search centre came from the gyro. */
    if (internal_motion_workerThread_owned_double_array57_state_projection_x[8]) {
        Point local_assist_workerThread_owned_point_value_state_prediction_x=internal_motion_workerThread_x_point_function_result_predict_pixel(
            (Point){parameter_assist_workerThread_owned_double_value_input_horizontal_x,parameter_assist_workerThread_owned_double_value_input_vertical_x},parameter_assist_workerThread_owned_int_value_index_slot_x>=0);
        Point local_assist_workerThread_owned_point_value_state_endpoint_x=internal_motion_workerThread_x_point_function_result_predict_pixel(
            (Point){parameter_assist_workerThread_owned_double_value_input_edgeHorizontal_x,parameter_assist_workerThread_owned_double_value_input_edgeVertical_x},parameter_assist_workerThread_owned_int_value_index_slot_x>=0);
        if (parameter_assist_workerThread_owned_int_value_index_slot_x>=0) {
            local_assist_workerThread_owned_point_value_state_prediction_x=internal_candidate_workerThread_x_point_function_result_unproject_millimeter(local_assist_workerThread_owned_point_value_state_prediction_x);
            local_assist_workerThread_owned_point_value_state_endpoint_x=internal_candidate_workerThread_x_point_function_result_unproject_millimeter(local_assist_workerThread_owned_point_value_state_endpoint_x);
        }
        local_assist_workerThread_borrowed_char_ptrConst_result_payload_byte=
            internal_assist_workerThread_borrowed_char_functionPtrConst_result_readRegion_byte(parameter_assist_workerThread_owned_int_value_index_slot_x,
            local_assist_workerThread_owned_point_value_state_prediction_x.x,local_assist_workerThread_owned_point_value_state_prediction_x.y,local_assist_workerThread_owned_point_value_state_endpoint_x.x,local_assist_workerThread_owned_point_value_state_endpoint_x.y);
    }
    if (!*payload && !ambiguity)
        local_assist_workerThread_borrowed_char_ptrConst_result_payload_byte=
            internal_assist_workerThread_borrowed_char_functionPtrConst_result_readRegion_byte(parameter_assist_workerThread_owned_int_value_index_slot_x,
            parameter_assist_workerThread_owned_double_value_input_horizontal_x,parameter_assist_workerThread_owned_double_value_input_vertical_x,parameter_assist_workerThread_owned_double_value_input_edgeHorizontal_x,parameter_assist_workerThread_owned_double_value_input_edgeVertical_x);
    if (!parameter_assist_workerThread_owned_int_value_index_slot_x && !*payload && unresolved && !ambiguity) ambiguity=2;
    if (*payload || ambiguity) internal_candidate_workerThread_x_void_function_result_clear_x();
    return local_assist_workerThread_borrowed_char_ptrConst_result_payload_byte;
}
