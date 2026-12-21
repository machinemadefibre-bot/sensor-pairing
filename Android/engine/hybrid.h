/* ZXing HybridBinarizer (Copyright 2009 ZXing authors, Apache-2.0).
   C adaptation. Store 8x8 black points in the inactive quirc label plane.
   Only the first ceil(width/8)*ceil(height/8) cells are needed. The
   subsequent quirc_end_binary call overwrites this scratch space. */
static void internal_hybrid_workerThread_x_void_function_result_binarize_x(uint8_t *parameter_hybrid_workerThread_borrowed_uint8T_ptr_output_binary_pixel) {
    int local_hybrid_workerThread_owned_int_value_count_column_element=(qw+7)/8, local_hybrid_workerThread_owned_int_value_count_row_element=(qh+7)/8;
    quirc_pixel_t *local_hybrid_workerThread_borrowed_quircPixelT_ptr_inputOutput_threshold_element=qr->pixels;
    for (int local_hybrid_workerThread_owned_int_value_index_blockRow_element=0;local_hybrid_workerThread_owned_int_value_index_blockRow_element<local_hybrid_workerThread_owned_int_value_count_row_element;local_hybrid_workerThread_owned_int_value_index_blockRow_element++) {
        int local_hybrid_workerThread_owned_int_value_offset_top_pixel=local_hybrid_workerThread_owned_int_value_index_blockRow_element*8+8>qh?qh-8:local_hybrid_workerThread_owned_int_value_index_blockRow_element*8;
        for (int local_hybrid_workerThread_owned_int_value_index_blockColumn_element=0;local_hybrid_workerThread_owned_int_value_index_blockColumn_element<local_hybrid_workerThread_owned_int_value_count_column_element;local_hybrid_workerThread_owned_int_value_index_blockColumn_element++) {
            int local_hybrid_workerThread_owned_int_value_offset_left_pixel=local_hybrid_workerThread_owned_int_value_index_blockColumn_element*8+8>qw?qw-8:local_hybrid_workerThread_owned_int_value_index_blockColumn_element*8;
            int local_hybrid_workerThread_owned_int_value_state_minimum_x=255,local_hybrid_workerThread_owned_int_value_state_maximum_x=0,local_hybrid_workerThread_owned_int_value_state_sum_x=0;
            for (int local_hybrid_workerThread_owned_int_value_index_row_element=0;local_hybrid_workerThread_owned_int_value_index_row_element<8;local_hybrid_workerThread_owned_int_value_index_row_element++) {
                const uint8_t *local_hybrid_workerThread_borrowed_uint8T_ptrConst_input_row_pixel=work+(local_hybrid_workerThread_owned_int_value_offset_top_pixel+local_hybrid_workerThread_owned_int_value_index_row_element)*qw+local_hybrid_workerThread_owned_int_value_offset_left_pixel;
                for (int local_hybrid_workerThread_owned_int_value_index_column_element=0;local_hybrid_workerThread_owned_int_value_index_column_element<8;local_hybrid_workerThread_owned_int_value_index_column_element++) {
                    int local_hybrid_workerThread_owned_int_value_state_luminance_x=local_hybrid_workerThread_borrowed_uint8T_ptrConst_input_row_pixel[local_hybrid_workerThread_owned_int_value_index_column_element];
                    if (local_hybrid_workerThread_owned_int_value_state_luminance_x<local_hybrid_workerThread_owned_int_value_state_minimum_x) local_hybrid_workerThread_owned_int_value_state_minimum_x=local_hybrid_workerThread_owned_int_value_state_luminance_x;
                    if (local_hybrid_workerThread_owned_int_value_state_luminance_x>local_hybrid_workerThread_owned_int_value_state_maximum_x) local_hybrid_workerThread_owned_int_value_state_maximum_x=local_hybrid_workerThread_owned_int_value_state_luminance_x;
                    local_hybrid_workerThread_owned_int_value_state_sum_x+=local_hybrid_workerThread_owned_int_value_state_luminance_x;
                }
            }
            int local_hybrid_workerThread_owned_int_value_index_block_element=local_hybrid_workerThread_owned_int_value_index_blockRow_element*local_hybrid_workerThread_owned_int_value_count_column_element+local_hybrid_workerThread_owned_int_value_index_blockColumn_element;
            int local_hybrid_workerThread_owned_int_value_result_threshold_x=local_hybrid_workerThread_owned_int_value_state_sum_x/64;
            if (local_hybrid_workerThread_owned_int_value_state_maximum_x-local_hybrid_workerThread_owned_int_value_state_minimum_x<=24) {
                local_hybrid_workerThread_owned_int_value_result_threshold_x=local_hybrid_workerThread_owned_int_value_state_minimum_x/2;
                if (local_hybrid_workerThread_owned_int_value_index_blockRow_element && local_hybrid_workerThread_owned_int_value_index_blockColumn_element) {
                    int local_hybrid_workerThread_owned_int_value_state_neighbor_x=(local_hybrid_workerThread_borrowed_quircPixelT_ptr_inputOutput_threshold_element[local_hybrid_workerThread_owned_int_value_index_block_element-local_hybrid_workerThread_owned_int_value_count_column_element]+2*local_hybrid_workerThread_borrowed_quircPixelT_ptr_inputOutput_threshold_element[local_hybrid_workerThread_owned_int_value_index_block_element-1]+local_hybrid_workerThread_borrowed_quircPixelT_ptr_inputOutput_threshold_element[local_hybrid_workerThread_owned_int_value_index_block_element-local_hybrid_workerThread_owned_int_value_count_column_element-1])/4;
                    if (local_hybrid_workerThread_owned_int_value_state_minimum_x<local_hybrid_workerThread_owned_int_value_state_neighbor_x) local_hybrid_workerThread_owned_int_value_result_threshold_x=local_hybrid_workerThread_owned_int_value_state_neighbor_x;
                }
            }
            local_hybrid_workerThread_borrowed_quircPixelT_ptr_inputOutput_threshold_element[local_hybrid_workerThread_owned_int_value_index_block_element]=(quirc_pixel_t)local_hybrid_workerThread_owned_int_value_result_threshold_x;
        }
    }
    /* The last row or column of blocks can overlap the previous one.
       The black pixels form a union, independent of traversal order. */
    memset(parameter_hybrid_workerThread_borrowed_uint8T_ptr_output_binary_pixel,255,qw*qh);
    for (int local_hybrid_workerThread_owned_int_value_index_blockRow_element=0;local_hybrid_workerThread_owned_int_value_index_blockRow_element<local_hybrid_workerThread_owned_int_value_count_row_element;local_hybrid_workerThread_owned_int_value_index_blockRow_element++) {
        int local_hybrid_workerThread_owned_int_value_offset_top_pixel=local_hybrid_workerThread_owned_int_value_index_blockRow_element*8+8>qh?qh-8:local_hybrid_workerThread_owned_int_value_index_blockRow_element*8;
        int local_hybrid_workerThread_owned_int_value_offset_firstRow_element=local_hybrid_workerThread_owned_int_value_index_blockRow_element<2?0:local_hybrid_workerThread_owned_int_value_index_blockRow_element+2>=local_hybrid_workerThread_owned_int_value_count_row_element?local_hybrid_workerThread_owned_int_value_count_row_element-5:local_hybrid_workerThread_owned_int_value_index_blockRow_element-2;
        for (int local_hybrid_workerThread_owned_int_value_index_blockColumn_element=0;local_hybrid_workerThread_owned_int_value_index_blockColumn_element<local_hybrid_workerThread_owned_int_value_count_column_element;local_hybrid_workerThread_owned_int_value_index_blockColumn_element++) {
            int local_hybrid_workerThread_owned_int_value_offset_left_pixel=local_hybrid_workerThread_owned_int_value_index_blockColumn_element*8+8>qw?qw-8:local_hybrid_workerThread_owned_int_value_index_blockColumn_element*8;
            int local_hybrid_workerThread_owned_int_value_offset_firstColumn_element=local_hybrid_workerThread_owned_int_value_index_blockColumn_element<2?0:local_hybrid_workerThread_owned_int_value_index_blockColumn_element+2>=local_hybrid_workerThread_owned_int_value_count_column_element?local_hybrid_workerThread_owned_int_value_count_column_element-5:local_hybrid_workerThread_owned_int_value_index_blockColumn_element-2;
            int local_hybrid_workerThread_owned_int_value_state_sum_x=0;
            for (int local_hybrid_workerThread_owned_int_value_index_row_element=0;local_hybrid_workerThread_owned_int_value_index_row_element<5;local_hybrid_workerThread_owned_int_value_index_row_element++) {
                const quirc_pixel_t *local_hybrid_workerThread_borrowed_quircPixelT_ptrConst_input_row_element=local_hybrid_workerThread_borrowed_quircPixelT_ptr_inputOutput_threshold_element+(local_hybrid_workerThread_owned_int_value_offset_firstRow_element+local_hybrid_workerThread_owned_int_value_index_row_element)*local_hybrid_workerThread_owned_int_value_count_column_element+local_hybrid_workerThread_owned_int_value_offset_firstColumn_element;
                for (int local_hybrid_workerThread_owned_int_value_index_column_element=0;local_hybrid_workerThread_owned_int_value_index_column_element<5;local_hybrid_workerThread_owned_int_value_index_column_element++) local_hybrid_workerThread_owned_int_value_state_sum_x+=local_hybrid_workerThread_borrowed_quircPixelT_ptrConst_input_row_element[local_hybrid_workerThread_owned_int_value_index_column_element];
            }
            for (int local_hybrid_workerThread_owned_int_value_index_row_element=0;local_hybrid_workerThread_owned_int_value_index_row_element<8;local_hybrid_workerThread_owned_int_value_index_row_element++) {
                int local_hybrid_workerThread_owned_int_value_index_block_element=(local_hybrid_workerThread_owned_int_value_offset_top_pixel+local_hybrid_workerThread_owned_int_value_index_row_element)*qw+local_hybrid_workerThread_owned_int_value_offset_left_pixel;
                for (int local_hybrid_workerThread_owned_int_value_index_column_element=0;local_hybrid_workerThread_owned_int_value_index_column_element<8;local_hybrid_workerThread_owned_int_value_index_column_element++)
                    if (work[local_hybrid_workerThread_owned_int_value_index_block_element+local_hybrid_workerThread_owned_int_value_index_column_element]<=local_hybrid_workerThread_owned_int_value_state_sum_x/25) parameter_hybrid_workerThread_borrowed_uint8T_ptr_output_binary_pixel[local_hybrid_workerThread_owned_int_value_index_block_element+local_hybrid_workerThread_owned_int_value_index_column_element]=0;
            }
        }
    }
}

static void internal_hybrid_workerThread_x_void_function_result_invert_x(void) {
    for (int local_hybrid_workerThread_owned_int_value_index_column_element=0;local_hybrid_workerThread_owned_int_value_index_column_element<qw*qh;local_hybrid_workerThread_owned_int_value_index_column_element++) work[local_hybrid_workerThread_owned_int_value_index_column_element]^=255;
}
