/* The frame owns 57 doubles. Two row-major homographies map old
   sensor pixels to new ones and tray mm to old pixels. The last
   thirteen triples hold unique visual anchors in slot_hint order.
   These coordinates select pixels only. They never become matches. */
double *external_motion_workerThread_borrowed_double_functionPtr_result_acquireProjection_x(void) {
    return internal_motion_workerThread_owned_double_array57_state_projection_x;
}

static Point internal_motion_workerThread_x_point_function_result_project_pixel(
    const double *parameter_motion_workerThread_borrowed_double_ptrConst_input_matrix_x,
    Point parameter_motion_workerThread_owned_point_value_input_position_x) {
    double local_motion_workerThread_owned_double_value_state_depth_x=affine(
        parameter_motion_workerThread_borrowed_double_ptrConst_input_matrix_x+6,parameter_motion_workerThread_owned_point_value_input_position_x.x,parameter_motion_workerThread_owned_point_value_input_position_x.y);
    if (!(local_motion_workerThread_owned_double_value_state_depth_x>0)) return (Point){NAN,NAN};
    return (Point){
        affine(parameter_motion_workerThread_borrowed_double_ptrConst_input_matrix_x,parameter_motion_workerThread_owned_point_value_input_position_x.x,parameter_motion_workerThread_owned_point_value_input_position_x.y)/local_motion_workerThread_owned_double_value_state_depth_x,
        affine(parameter_motion_workerThread_borrowed_double_ptrConst_input_matrix_x+3,parameter_motion_workerThread_owned_point_value_input_position_x.x,parameter_motion_workerThread_owned_point_value_input_position_x.y)/local_motion_workerThread_owned_double_value_state_depth_x};
}

static Point internal_motion_workerThread_x_point_function_result_predict_pixel(
    Point parameter_motion_workerThread_owned_point_value_input_position_x,
    int parameter_motion_workerThread_owned_int_value_flag_tray_x) {
    if (parameter_motion_workerThread_owned_int_value_flag_tray_x)
        parameter_motion_workerThread_owned_point_value_input_position_x=internal_motion_workerThread_x_point_function_result_project_pixel(
            internal_motion_workerThread_owned_double_array57_state_projection_x+9,parameter_motion_workerThread_owned_point_value_input_position_x);
    return internal_motion_workerThread_x_point_function_result_project_pixel(
        internal_motion_workerThread_owned_double_array57_state_projection_x,parameter_motion_workerThread_owned_point_value_input_position_x);
}

/* Preserve all full-frame conflict checks. Rescue missing markers
   before the costlier full-frame retries. If still short of three
   corners, seek only registered identities not already observed. */
static void internal_motion_workerThread_x_void_function_result_search_x(void) {
    for (int local_motion_workerThread_owned_int_value_index_reference_element=-4;
         local_motion_workerThread_owned_int_value_index_reference_element<internal_tray_workerThread_owned_int_value_count_reference_element &&
             __builtin_popcount(count)<3 && !fatal;
         ++local_motion_workerThread_owned_int_value_index_reference_element) {
        Point local_motion_workerThread_owned_point_value_state_center_millimeter;
        double local_motion_workerThread_owned_double_value_length_radius_millimeter;
        if (local_motion_workerThread_owned_int_value_index_reference_element<0) {
            if (count&corner_flag(-1-local_motion_workerThread_owned_int_value_index_reference_element)) continue;
            local_motion_workerThread_owned_point_value_state_center_millimeter=metric[-1-local_motion_workerThread_owned_int_value_index_reference_element];
            local_motion_workerThread_owned_double_value_length_radius_millimeter=20./sqrt(8.);
        } else {
            if (internal_tray_workerThread_owned_detection_array13_result_center_pixel[local_motion_workerThread_owned_int_value_index_reference_element].radius) continue;
            const double *local_motion_workerThread_borrowed_double_ptrConst_input_anchor_millimeter=
                internal_motion_workerThread_owned_double_array57_state_projection_x+18+3*local_motion_workerThread_owned_int_value_index_reference_element;
            local_motion_workerThread_owned_point_value_state_center_millimeter=(Point){
                local_motion_workerThread_borrowed_double_ptrConst_input_anchor_millimeter[0],local_motion_workerThread_borrowed_double_ptrConst_input_anchor_millimeter[1]};
            local_motion_workerThread_owned_double_value_length_radius_millimeter=local_motion_workerThread_borrowed_double_ptrConst_input_anchor_millimeter[2];
        }
        Point local_motion_workerThread_owned_point_value_state_center_pixel=internal_motion_workerThread_x_point_function_result_predict_pixel(
            local_motion_workerThread_owned_point_value_state_center_millimeter,1);
        local_motion_workerThread_owned_point_value_state_center_millimeter.x+=local_motion_workerThread_owned_double_value_length_radius_millimeter;
        Point local_motion_workerThread_owned_point_value_state_edge_pixel=internal_motion_workerThread_x_point_function_result_predict_pixel(
            local_motion_workerThread_owned_point_value_state_center_millimeter,1);
        double local_motion_workerThread_owned_double_value_length_reach_pixel=3.*hypot(
            local_motion_workerThread_owned_point_value_state_edge_pixel.x-local_motion_workerThread_owned_point_value_state_center_pixel.x,
            local_motion_workerThread_owned_point_value_state_edge_pixel.y-local_motion_workerThread_owned_point_value_state_center_pixel.y);
        if (!(local_motion_workerThread_owned_point_value_state_center_pixel.x>=0 && local_motion_workerThread_owned_point_value_state_center_pixel.x<width &&
              local_motion_workerThread_owned_point_value_state_center_pixel.y>=0 && local_motion_workerThread_owned_point_value_state_center_pixel.y<height &&
              local_motion_workerThread_owned_double_value_length_reach_pixel>0 && isfinite(local_motion_workerThread_owned_double_value_length_reach_pixel))) continue;
        internal_tray_workerThread_x_void_function_search_region_x(
            local_motion_workerThread_owned_point_value_state_center_pixel,local_motion_workerThread_owned_double_value_length_reach_pixel,1.);
    }
}
