/* ZXing HybridBinarizer (Copyright 2009 ZXing authors, Apache-2.0).
   C adaptation. Store 8x8 black points in the inactive quirc label plane.
   Only the first ceil(width/8)*ceil(height/8) cells are needed. The
   subsequent grid_identify_binaryImage call overwrites this scratch space. */
static void hybrid_wrk_binarize_image(uint8_t *bor_binary_px) {
    int columnCount_elem=(vision_wrk_decoderWidth_px+7)/8, rowCount_elem=(vision_wrk_decoderHeight_px+7)/8;
    quirc_pixel_t *bor_threshold_elem=vision_wrk_own_decoder->pixels;
    for (int blockRowIndex_elem=0;blockRowIndex_elem<rowCount_elem;blockRowIndex_elem++) {
        int topOffset_px=blockRowIndex_elem*8+8>vision_wrk_decoderHeight_px?vision_wrk_decoderHeight_px-8:blockRowIndex_elem*8;
        for (int blockColumnIndex_elem=0;blockColumnIndex_elem<columnCount_elem;blockColumnIndex_elem++) {
            int leftOffset_px=blockColumnIndex_elem*8+8>vision_wrk_decoderWidth_px?vision_wrk_decoderWidth_px-8:blockColumnIndex_elem*8;
            int minimum=255,maximum=0,sum=0;
            for (int rowIndex_elem=0;rowIndex_elem<8;rowIndex_elem++) {
                const uint8_t *bor_row_px=vision_wrk_own_workBuffer_px+(topOffset_px+rowIndex_elem)*vision_wrk_decoderWidth_px+leftOffset_px;
                for (int columnIndex_elem=0;columnIndex_elem<8;columnIndex_elem++) {
                    int luminance=bor_row_px[columnIndex_elem];
                    if (luminance<minimum) minimum=luminance;
                    if (luminance>maximum) maximum=luminance;
                    sum+=luminance;
                }
            }
            int blockIndex_elem=blockRowIndex_elem*columnCount_elem+blockColumnIndex_elem;
            int threshold=sum/64;
            if (maximum-minimum<=24) {
                threshold=minimum/2;
                if (blockRowIndex_elem && blockColumnIndex_elem) {
                    int neighbor=(bor_threshold_elem[blockIndex_elem-columnCount_elem]+2*bor_threshold_elem[blockIndex_elem-1]+bor_threshold_elem[blockIndex_elem-columnCount_elem-1])/4;
                    if (minimum<neighbor) threshold=neighbor;
                }
            }
            bor_threshold_elem[blockIndex_elem]=(quirc_pixel_t)threshold;
        }
    }
    /* The last row or column of blocks can overlap the previous one.
       The black pixels form a union, independent of traversal order. */
    memset(bor_binary_px,255,vision_wrk_decoderWidth_px*vision_wrk_decoderHeight_px);
    for (int blockRowIndex_elem=0;blockRowIndex_elem<rowCount_elem;blockRowIndex_elem++) {
        int topOffset_px=blockRowIndex_elem*8+8>vision_wrk_decoderHeight_px?vision_wrk_decoderHeight_px-8:blockRowIndex_elem*8;
        int firstRowOffset_elem=blockRowIndex_elem<2?0:blockRowIndex_elem+2>=rowCount_elem?rowCount_elem-5:blockRowIndex_elem-2;
        for (int blockColumnIndex_elem=0;blockColumnIndex_elem<columnCount_elem;blockColumnIndex_elem++) {
            int leftOffset_px=blockColumnIndex_elem*8+8>vision_wrk_decoderWidth_px?vision_wrk_decoderWidth_px-8:blockColumnIndex_elem*8;
            int firstColumnOffset_elem=blockColumnIndex_elem<2?0:blockColumnIndex_elem+2>=columnCount_elem?columnCount_elem-5:blockColumnIndex_elem-2;
            int sum=0;
            for (int rowIndex_elem=0;rowIndex_elem<5;rowIndex_elem++) {
                const quirc_pixel_t *bor_row_elem=bor_threshold_elem+(firstRowOffset_elem+rowIndex_elem)*columnCount_elem+firstColumnOffset_elem;
                for (int columnIndex_elem=0;columnIndex_elem<5;columnIndex_elem++) sum+=bor_row_elem[columnIndex_elem];
            }
            for (int rowIndex_elem=0;rowIndex_elem<8;rowIndex_elem++) {
                int blockIndex_elem=(topOffset_px+rowIndex_elem)*vision_wrk_decoderWidth_px+leftOffset_px;
                for (int columnIndex_elem=0;columnIndex_elem<8;columnIndex_elem++)
                    if (vision_wrk_own_workBuffer_px[blockIndex_elem+columnIndex_elem]<=sum/25) bor_binary_px[blockIndex_elem+columnIndex_elem]=0;
            }
        }
    }
}

static void hybrid_wrk_invert_image(void) {
    for (int columnIndex_elem=0;columnIndex_elem<vision_wrk_decoderWidth_px*vision_wrk_decoderHeight_px;columnIndex_elem++) vision_wrk_own_workBuffer_px[columnIndex_elem]^=255;
}
