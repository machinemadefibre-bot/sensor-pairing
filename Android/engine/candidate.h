/* A proposal is always separate from decoded observations. It carries
   no payload and cannot establish a slot, marker or calibration. */
static Detection internal_candidate_workerThread_owned_detection_value_state_proposal_pixel;
static int internal_candidate_workerThread_owned_int_value_count_support_element;
const Detection *potential(void) {
    return internal_candidate_workerThread_owned_int_value_count_support_element>=2 ? &internal_candidate_workerThread_owned_detection_value_state_proposal_pixel : NULL;
}

static void internal_candidate_workerThread_x_void_function_result_clear_x(void) {
    internal_candidate_workerThread_owned_int_value_count_support_element=0;
}

/* Solve H*(x,y,1) = z*(u,v,1) for a measured sensor point. The usual
   physical ray test runs on this result, never on the proposal centre. */
static Point internal_candidate_workerThread_x_point_function_result_unproject_millimeter(Point parameter_candidate_workerThread_owned_point_value_input_source_pixel) {
    Point local_candidate_workerThread_owned_point_value_state_horizontal_x={project[0][0]-parameter_candidate_workerThread_owned_point_value_input_source_pixel.x*project[2][0],project[1][0]-parameter_candidate_workerThread_owned_point_value_input_source_pixel.y*project[2][0]};
    Point local_candidate_workerThread_owned_point_value_state_vertical_x={project[0][1]-parameter_candidate_workerThread_owned_point_value_input_source_pixel.x*project[2][1],project[1][1]-parameter_candidate_workerThread_owned_point_value_input_source_pixel.y*project[2][1]};
    Point local_candidate_workerThread_owned_point_value_state_offset_x={parameter_candidate_workerThread_owned_point_value_input_source_pixel.x*project[2][2]-project[0][2],parameter_candidate_workerThread_owned_point_value_input_source_pixel.y*project[2][2]-project[1][2]};
    double local_candidate_workerThread_owned_double_value_state_determinant_x=cross(local_candidate_workerThread_owned_point_value_state_horizontal_x,local_candidate_workerThread_owned_point_value_state_vertical_x);
    if (!local_candidate_workerThread_owned_double_value_state_determinant_x) return (Point){NAN,NAN};
    return (Point){cross(local_candidate_workerThread_owned_point_value_state_offset_x,local_candidate_workerThread_owned_point_value_state_vertical_x)/local_candidate_workerThread_owned_double_value_state_determinant_x,cross(local_candidate_workerThread_owned_point_value_state_horizontal_x,local_candidate_workerThread_owned_point_value_state_offset_x)/local_candidate_workerThread_owned_double_value_state_determinant_x};
}

/* Work with undecoded finder centres, including incomplete QR grids.
   A lone finder guides a retry only. A decoded identity always wins.
   The diagonal between BL and TR locates the centre of a complete grid. */
static void internal_candidate_workerThread_x_void_function_result_collect_x(const Finder *parameter_candidate_workerThread_borrowed_finder_ptrConst_input_finder_pixel,const uint8_t *parameter_candidate_workerThread_borrowed_uint8T_ptrConst_input_assigned_element,
                     double parameter_candidate_workerThread_owned_double_value_input_scale_x,double parameter_candidate_workerThread_owned_double_value_input_phase_pixel,double parameter_candidate_workerThread_owned_double_value_input_halfWidth_x,double parameter_candidate_workerThread_owned_double_value_input_halfHeight_x) {
    for (int local_candidate_workerThread_owned_int_value_index_first_element=0;local_candidate_workerThread_owned_int_value_index_first_element<qr->num_capstones;local_candidate_workerThread_owned_int_value_index_first_element++) {
        if (parameter_candidate_workerThread_borrowed_uint8T_ptrConst_input_assigned_element[local_candidate_workerThread_owned_int_value_index_first_element]) continue;
        Point local_candidate_workerThread_owned_point_value_state_center_pixel=parameter_candidate_workerThread_borrowed_finder_ptrConst_input_finder_pixel[local_candidate_workerThread_owned_int_value_index_first_element].center;
        double local_candidate_workerThread_owned_double_value_state_radius_pixel=parameter_candidate_workerThread_borrowed_finder_ptrConst_input_finder_pixel[local_candidate_workerThread_owned_int_value_index_first_element].width;
        int local_candidate_workerThread_owned_int_value_count_support_element=1;
        int local_candidate_workerThread_owned_int_value_index_grid_element=qr->capstones[local_candidate_workerThread_owned_int_value_index_first_element].qr_grid;
        if (local_candidate_workerThread_owned_int_value_index_grid_element>=0 && qr->grids[local_candidate_workerThread_owned_int_value_index_grid_element].grid_size>=21) {
            const struct quirc_grid *local_candidate_workerThread_borrowed_structQuircGrid_ptrConst_input_grid_x=qr->grids+local_candidate_workerThread_owned_int_value_index_grid_element;
            Point local_candidate_workerThread_owned_point_value_state_first_pixel=finder_center(&qr->capstones[local_candidate_workerThread_borrowed_structQuircGrid_ptrConst_input_grid_x->caps[0]]);
            Point local_candidate_workerThread_owned_point_value_state_second_pixel=finder_center(&qr->capstones[local_candidate_workerThread_borrowed_structQuircGrid_ptrConst_input_grid_x->caps[2]]);
            local_candidate_workerThread_owned_point_value_state_center_pixel=(Point){(local_candidate_workerThread_owned_point_value_state_first_pixel.x+local_candidate_workerThread_owned_point_value_state_second_pixel.x)*.5,(local_candidate_workerThread_owned_point_value_state_first_pixel.y+local_candidate_workerThread_owned_point_value_state_second_pixel.y)*.5};
            local_candidate_workerThread_owned_double_value_state_radius_pixel=.25*hypot(local_candidate_workerThread_owned_point_value_state_first_pixel.x-local_candidate_workerThread_owned_point_value_state_second_pixel.x,local_candidate_workerThread_owned_point_value_state_first_pixel.y-local_candidate_workerThread_owned_point_value_state_second_pixel.y)*local_candidate_workerThread_borrowed_structQuircGrid_ptrConst_input_grid_x->grid_size/(local_candidate_workerThread_borrowed_structQuircGrid_ptrConst_input_grid_x->grid_size-7);
            local_candidate_workerThread_owned_int_value_count_support_element=3;
        } else {
            for (int local_candidate_workerThread_owned_int_value_index_second_element=0;local_candidate_workerThread_owned_int_value_index_second_element<local_candidate_workerThread_owned_int_value_index_first_element;local_candidate_workerThread_owned_int_value_index_second_element++) {
                if (parameter_candidate_workerThread_borrowed_uint8T_ptrConst_input_assigned_element[local_candidate_workerThread_owned_int_value_index_second_element]) continue;
                double local_candidate_workerThread_owned_double_value_state_width_pixel=parameter_candidate_workerThread_borrowed_finder_ptrConst_input_finder_pixel[local_candidate_workerThread_owned_int_value_index_second_element].width;
                if (fabs(local_candidate_workerThread_owned_double_value_state_radius_pixel-local_candidate_workerThread_owned_double_value_state_width_pixel)>.2*fmax(local_candidate_workerThread_owned_double_value_state_radius_pixel,local_candidate_workerThread_owned_double_value_state_width_pixel)) continue;
                Point local_candidate_workerThread_owned_point_value_state_second_pixel=parameter_candidate_workerThread_borrowed_finder_ptrConst_input_finder_pixel[local_candidate_workerThread_owned_int_value_index_second_element].center;
                double local_candidate_workerThread_owned_double_value_length_diagonal_pixel=hypot(local_candidate_workerThread_owned_point_value_state_center_pixel.x-local_candidate_workerThread_owned_point_value_state_second_pixel.x,local_candidate_workerThread_owned_point_value_state_center_pixel.y-local_candidate_workerThread_owned_point_value_state_second_pixel.y);
                if (local_candidate_workerThread_owned_double_value_length_diagonal_pixel<.8*(local_candidate_workerThread_owned_double_value_state_width_pixel+local_candidate_workerThread_owned_double_value_state_radius_pixel) || local_candidate_workerThread_owned_double_value_length_diagonal_pixel>(local_candidate_workerThread_owned_double_value_state_width_pixel+local_candidate_workerThread_owned_double_value_state_radius_pixel)*(QUIRC_MAX_GRID_SIZE-7)*sqrt(.5)/7) continue;
                local_candidate_workerThread_owned_point_value_state_center_pixel=(Point){(local_candidate_workerThread_owned_point_value_state_center_pixel.x+local_candidate_workerThread_owned_point_value_state_second_pixel.x)*.5,(local_candidate_workerThread_owned_point_value_state_center_pixel.y+local_candidate_workerThread_owned_point_value_state_second_pixel.y)*.5};
                local_candidate_workerThread_owned_double_value_state_radius_pixel=.25*(local_candidate_workerThread_owned_double_value_length_diagonal_pixel+(local_candidate_workerThread_owned_double_value_state_width_pixel+local_candidate_workerThread_owned_double_value_state_radius_pixel)*.5)*sqrt(2.);
                local_candidate_workerThread_owned_int_value_count_support_element=2;
                break;
            }
        }
        if (local_candidate_workerThread_owned_int_value_count_support_element<=internal_candidate_workerThread_owned_int_value_count_support_element) continue;
        local_candidate_workerThread_owned_double_value_state_radius_pixel*=parameter_candidate_workerThread_owned_double_value_input_scale_x;
        if (internal_tray_workerThread_owned_int_value_state_closeUp_x) {
            local_candidate_workerThread_owned_point_value_state_center_pixel.x*=parameter_candidate_workerThread_owned_double_value_input_scale_x;
            local_candidate_workerThread_owned_point_value_state_center_pixel.y*=parameter_candidate_workerThread_owned_double_value_input_scale_x;
        } else {
            Point local_candidate_workerThread_owned_point_value_state_offset_millimeter={(local_candidate_workerThread_owned_point_value_state_center_pixel.x+parameter_candidate_workerThread_owned_double_value_input_phase_pixel-qw*.5)*parameter_candidate_workerThread_owned_double_value_input_scale_x,(local_candidate_workerThread_owned_point_value_state_center_pixel.y+parameter_candidate_workerThread_owned_double_value_input_phase_pixel-qh*.5)*parameter_candidate_workerThread_owned_double_value_input_scale_x};
            if (!internal_volume_workerThread_x_int_function_result_unique_x(local_candidate_workerThread_owned_point_value_state_offset_millimeter,parameter_candidate_workerThread_owned_double_value_input_halfWidth_x,parameter_candidate_workerThread_owned_double_value_input_halfHeight_x)) continue;
            Point local_candidate_workerThread_owned_point_value_state_center_millimeter={internal_volume_workerThread_owned_point_value_state_origin_x.x+local_candidate_workerThread_owned_point_value_state_offset_millimeter.x,
                             internal_volume_workerThread_owned_point_value_state_origin_x.y+local_candidate_workerThread_owned_point_value_state_offset_millimeter.y};
            local_candidate_workerThread_owned_point_value_state_center_pixel=map(local_candidate_workerThread_owned_point_value_state_center_millimeter.x,local_candidate_workerThread_owned_point_value_state_center_millimeter.y);
            Point local_candidate_workerThread_owned_point_value_state_right_pixel=map(local_candidate_workerThread_owned_point_value_state_center_millimeter.x+local_candidate_workerThread_owned_double_value_state_radius_pixel,local_candidate_workerThread_owned_point_value_state_center_millimeter.y);
            Point local_candidate_workerThread_owned_point_value_state_down_pixel=map(local_candidate_workerThread_owned_point_value_state_center_millimeter.x,local_candidate_workerThread_owned_point_value_state_center_millimeter.y+local_candidate_workerThread_owned_double_value_state_radius_pixel);
            local_candidate_workerThread_owned_double_value_state_radius_pixel=fmax(hypot(local_candidate_workerThread_owned_point_value_state_right_pixel.x-local_candidate_workerThread_owned_point_value_state_center_pixel.x,local_candidate_workerThread_owned_point_value_state_right_pixel.y-local_candidate_workerThread_owned_point_value_state_center_pixel.y),hypot(local_candidate_workerThread_owned_point_value_state_down_pixel.x-local_candidate_workerThread_owned_point_value_state_center_pixel.x,local_candidate_workerThread_owned_point_value_state_down_pixel.y-local_candidate_workerThread_owned_point_value_state_center_pixel.y));
        }
        if (!(local_candidate_workerThread_owned_point_value_state_center_pixel.x>=source_x && local_candidate_workerThread_owned_point_value_state_center_pixel.y>=source_y &&
              local_candidate_workerThread_owned_point_value_state_center_pixel.x-source_x<width && local_candidate_workerThread_owned_point_value_state_center_pixel.y-source_y<height && isfinite(local_candidate_workerThread_owned_double_value_state_radius_pixel) && local_candidate_workerThread_owned_double_value_state_radius_pixel>0)) continue;
        internal_candidate_workerThread_owned_detection_value_state_proposal_pixel=(Detection){local_candidate_workerThread_owned_point_value_state_center_pixel.x,local_candidate_workerThread_owned_point_value_state_center_pixel.y,local_candidate_workerThread_owned_double_value_state_radius_pixel};
        internal_candidate_workerThread_owned_int_value_count_support_element=local_candidate_workerThread_owned_int_value_count_support_element;
    }
}
