/* ZXing HybridBinarizer (Copyright 2009 ZXing authors, Apache-2.0).
   C adaptation. Store 8x8 black points in the inactive quirc label plane.
   Only the first ceil(width/8)*ceil(height/8) cells are needed. The
   subsequent quirc_end_binary call overwrites this scratch space. */
static void int_hybrid_wrk_binarize_image_x_x_void_x(uint8_t *prm_hybrid_wrk_bor_u8_ptr_out_binary_px) {
    int loc_hybrid_wrk_x_int_val_cnt_column_elem=(int_vision_wrk_x_int_val_dim_decoderWidth_px+7)/8, loc_hybrid_wrk_x_int_val_cnt_row_elem=(int_vision_wrk_x_int_val_dim_decoderHeight_px+7)/8;
    quirc_pixel_t *loc_hybrid_wrk_bor_quircPixelT_ptr_io_threshold_elem=int_vision_wrk_own_recQuirc_ptr_stat_decoder_x->pixels;
    for (int loc_hybrid_wrk_x_int_val_idx_blockRow_elem=0;loc_hybrid_wrk_x_int_val_idx_blockRow_elem<loc_hybrid_wrk_x_int_val_cnt_row_elem;loc_hybrid_wrk_x_int_val_idx_blockRow_elem++) {
        int loc_hybrid_wrk_x_int_val_off_top_px=loc_hybrid_wrk_x_int_val_idx_blockRow_elem*8+8>int_vision_wrk_x_int_val_dim_decoderHeight_px?int_vision_wrk_x_int_val_dim_decoderHeight_px-8:loc_hybrid_wrk_x_int_val_idx_blockRow_elem*8;
        for (int loc_hybrid_wrk_x_int_val_idx_blockColumn_elem=0;loc_hybrid_wrk_x_int_val_idx_blockColumn_elem<loc_hybrid_wrk_x_int_val_cnt_column_elem;loc_hybrid_wrk_x_int_val_idx_blockColumn_elem++) {
            int loc_hybrid_wrk_x_int_val_off_left_px=loc_hybrid_wrk_x_int_val_idx_blockColumn_elem*8+8>int_vision_wrk_x_int_val_dim_decoderWidth_px?int_vision_wrk_x_int_val_dim_decoderWidth_px-8:loc_hybrid_wrk_x_int_val_idx_blockColumn_elem*8;
            int loc_hybrid_wrk_x_int_val_stat_minimum_x=255,loc_hybrid_wrk_x_int_val_stat_maximum_x=0,loc_hybrid_wrk_x_int_val_stat_sum_x=0;
            for (int loc_hybrid_wrk_x_int_val_idx_row_elem=0;loc_hybrid_wrk_x_int_val_idx_row_elem<8;loc_hybrid_wrk_x_int_val_idx_row_elem++) {
                const uint8_t *loc_hybrid_wrk_bor_u8_ptrC_in_row_px=int_vision_wrk_own_u8_ptr_stat_work_px+(loc_hybrid_wrk_x_int_val_off_top_px+loc_hybrid_wrk_x_int_val_idx_row_elem)*int_vision_wrk_x_int_val_dim_decoderWidth_px+loc_hybrid_wrk_x_int_val_off_left_px;
                for (int loc_hybrid_wrk_x_int_val_idx_column_elem=0;loc_hybrid_wrk_x_int_val_idx_column_elem<8;loc_hybrid_wrk_x_int_val_idx_column_elem++) {
                    int loc_hybrid_wrk_x_int_val_stat_luminance_x=loc_hybrid_wrk_bor_u8_ptrC_in_row_px[loc_hybrid_wrk_x_int_val_idx_column_elem];
                    if (loc_hybrid_wrk_x_int_val_stat_luminance_x<loc_hybrid_wrk_x_int_val_stat_minimum_x) loc_hybrid_wrk_x_int_val_stat_minimum_x=loc_hybrid_wrk_x_int_val_stat_luminance_x;
                    if (loc_hybrid_wrk_x_int_val_stat_luminance_x>loc_hybrid_wrk_x_int_val_stat_maximum_x) loc_hybrid_wrk_x_int_val_stat_maximum_x=loc_hybrid_wrk_x_int_val_stat_luminance_x;
                    loc_hybrid_wrk_x_int_val_stat_sum_x+=loc_hybrid_wrk_x_int_val_stat_luminance_x;
                }
            }
            int loc_hybrid_wrk_x_int_val_idx_block_elem=loc_hybrid_wrk_x_int_val_idx_blockRow_elem*loc_hybrid_wrk_x_int_val_cnt_column_elem+loc_hybrid_wrk_x_int_val_idx_blockColumn_elem;
            int loc_hybrid_wrk_x_int_val_res_threshold_x=loc_hybrid_wrk_x_int_val_stat_sum_x/64;
            if (loc_hybrid_wrk_x_int_val_stat_maximum_x-loc_hybrid_wrk_x_int_val_stat_minimum_x<=24) {
                loc_hybrid_wrk_x_int_val_res_threshold_x=loc_hybrid_wrk_x_int_val_stat_minimum_x/2;
                if (loc_hybrid_wrk_x_int_val_idx_blockRow_elem && loc_hybrid_wrk_x_int_val_idx_blockColumn_elem) {
                    int loc_hybrid_wrk_x_int_val_stat_neighbor_x=(loc_hybrid_wrk_bor_quircPixelT_ptr_io_threshold_elem[loc_hybrid_wrk_x_int_val_idx_block_elem-loc_hybrid_wrk_x_int_val_cnt_column_elem]+2*loc_hybrid_wrk_bor_quircPixelT_ptr_io_threshold_elem[loc_hybrid_wrk_x_int_val_idx_block_elem-1]+loc_hybrid_wrk_bor_quircPixelT_ptr_io_threshold_elem[loc_hybrid_wrk_x_int_val_idx_block_elem-loc_hybrid_wrk_x_int_val_cnt_column_elem-1])/4;
                    if (loc_hybrid_wrk_x_int_val_stat_minimum_x<loc_hybrid_wrk_x_int_val_stat_neighbor_x) loc_hybrid_wrk_x_int_val_res_threshold_x=loc_hybrid_wrk_x_int_val_stat_neighbor_x;
                }
            }
            loc_hybrid_wrk_bor_quircPixelT_ptr_io_threshold_elem[loc_hybrid_wrk_x_int_val_idx_block_elem]=(quirc_pixel_t)loc_hybrid_wrk_x_int_val_res_threshold_x;
        }
    }
    /* The last row or column of blocks can overlap the previous one.
       The black pixels form a union, independent of traversal order. */
    memset(prm_hybrid_wrk_bor_u8_ptr_out_binary_px,255,int_vision_wrk_x_int_val_dim_decoderWidth_px*int_vision_wrk_x_int_val_dim_decoderHeight_px);
    for (int loc_hybrid_wrk_x_int_val_idx_blockRow_elem=0;loc_hybrid_wrk_x_int_val_idx_blockRow_elem<loc_hybrid_wrk_x_int_val_cnt_row_elem;loc_hybrid_wrk_x_int_val_idx_blockRow_elem++) {
        int loc_hybrid_wrk_x_int_val_off_top_px=loc_hybrid_wrk_x_int_val_idx_blockRow_elem*8+8>int_vision_wrk_x_int_val_dim_decoderHeight_px?int_vision_wrk_x_int_val_dim_decoderHeight_px-8:loc_hybrid_wrk_x_int_val_idx_blockRow_elem*8;
        int loc_hybrid_wrk_x_int_val_off_firstRow_elem=loc_hybrid_wrk_x_int_val_idx_blockRow_elem<2?0:loc_hybrid_wrk_x_int_val_idx_blockRow_elem+2>=loc_hybrid_wrk_x_int_val_cnt_row_elem?loc_hybrid_wrk_x_int_val_cnt_row_elem-5:loc_hybrid_wrk_x_int_val_idx_blockRow_elem-2;
        for (int loc_hybrid_wrk_x_int_val_idx_blockColumn_elem=0;loc_hybrid_wrk_x_int_val_idx_blockColumn_elem<loc_hybrid_wrk_x_int_val_cnt_column_elem;loc_hybrid_wrk_x_int_val_idx_blockColumn_elem++) {
            int loc_hybrid_wrk_x_int_val_off_left_px=loc_hybrid_wrk_x_int_val_idx_blockColumn_elem*8+8>int_vision_wrk_x_int_val_dim_decoderWidth_px?int_vision_wrk_x_int_val_dim_decoderWidth_px-8:loc_hybrid_wrk_x_int_val_idx_blockColumn_elem*8;
            int loc_hybrid_wrk_x_int_val_off_firstColumn_elem=loc_hybrid_wrk_x_int_val_idx_blockColumn_elem<2?0:loc_hybrid_wrk_x_int_val_idx_blockColumn_elem+2>=loc_hybrid_wrk_x_int_val_cnt_column_elem?loc_hybrid_wrk_x_int_val_cnt_column_elem-5:loc_hybrid_wrk_x_int_val_idx_blockColumn_elem-2;
            int loc_hybrid_wrk_x_int_val_stat_sum_x=0;
            for (int loc_hybrid_wrk_x_int_val_idx_row_elem=0;loc_hybrid_wrk_x_int_val_idx_row_elem<5;loc_hybrid_wrk_x_int_val_idx_row_elem++) {
                const quirc_pixel_t *loc_hybrid_wrk_bor_quircPixelT_ptrC_in_row_elem=loc_hybrid_wrk_bor_quircPixelT_ptr_io_threshold_elem+(loc_hybrid_wrk_x_int_val_off_firstRow_elem+loc_hybrid_wrk_x_int_val_idx_row_elem)*loc_hybrid_wrk_x_int_val_cnt_column_elem+loc_hybrid_wrk_x_int_val_off_firstColumn_elem;
                for (int loc_hybrid_wrk_x_int_val_idx_column_elem=0;loc_hybrid_wrk_x_int_val_idx_column_elem<5;loc_hybrid_wrk_x_int_val_idx_column_elem++) loc_hybrid_wrk_x_int_val_stat_sum_x+=loc_hybrid_wrk_bor_quircPixelT_ptrC_in_row_elem[loc_hybrid_wrk_x_int_val_idx_column_elem];
            }
            for (int loc_hybrid_wrk_x_int_val_idx_row_elem=0;loc_hybrid_wrk_x_int_val_idx_row_elem<8;loc_hybrid_wrk_x_int_val_idx_row_elem++) {
                int loc_hybrid_wrk_x_int_val_idx_block_elem=(loc_hybrid_wrk_x_int_val_off_top_px+loc_hybrid_wrk_x_int_val_idx_row_elem)*int_vision_wrk_x_int_val_dim_decoderWidth_px+loc_hybrid_wrk_x_int_val_off_left_px;
                for (int loc_hybrid_wrk_x_int_val_idx_column_elem=0;loc_hybrid_wrk_x_int_val_idx_column_elem<8;loc_hybrid_wrk_x_int_val_idx_column_elem++)
                    if (int_vision_wrk_own_u8_ptr_stat_work_px[loc_hybrid_wrk_x_int_val_idx_block_elem+loc_hybrid_wrk_x_int_val_idx_column_elem]<=loc_hybrid_wrk_x_int_val_stat_sum_x/25) prm_hybrid_wrk_bor_u8_ptr_out_binary_px[loc_hybrid_wrk_x_int_val_idx_block_elem+loc_hybrid_wrk_x_int_val_idx_column_elem]=0;
            }
        }
    }
}

static void int_hybrid_wrk_invert_image_x_x_void_x(void) {
    for (int loc_hybrid_wrk_x_int_val_idx_column_elem=0;loc_hybrid_wrk_x_int_val_idx_column_elem<int_vision_wrk_x_int_val_dim_decoderWidth_px*int_vision_wrk_x_int_val_dim_decoderHeight_px;loc_hybrid_wrk_x_int_val_idx_column_elem++) int_vision_wrk_own_u8_ptr_stat_work_px[loc_hybrid_wrk_x_int_val_idx_column_elem]^=255;
}
