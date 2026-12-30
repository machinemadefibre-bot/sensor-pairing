#include "draw.h"
#include <zlib.h>
#include <stdlib.h>

static void int_rasterImage_call_encode_bigEndianValue_x_x_void_x(
    unsigned char *prm_rasterImage_call_bor_uChr_ptr_out_destinationBuffer_byte, uint32_t prm_rasterImage_call_x_u32_val_in_value_x) {
    prm_rasterImage_call_bor_uChr_ptr_out_destinationBuffer_byte[0] = (unsigned char)(prm_rasterImage_call_x_u32_val_in_value_x >> 24);
    prm_rasterImage_call_bor_uChr_ptr_out_destinationBuffer_byte[1] = (unsigned char)(prm_rasterImage_call_x_u32_val_in_value_x >> 16);
    prm_rasterImage_call_bor_uChr_ptr_out_destinationBuffer_byte[2] = (unsigned char)(prm_rasterImage_call_x_u32_val_in_value_x >> 8);
    prm_rasterImage_call_bor_uChr_ptr_out_destinationBuffer_byte[3] = (unsigned char)prm_rasterImage_call_x_u32_val_in_value_x;
}
static void int_rasterImage_call_write_imageChunk_x_x_void_x(FILE *prm_rasterImage_call_bor_file_ptr_hdl_outputFile_x,
    const char *prm_rasterImage_call_bor_char_ptrC_in_chunkType_byte,
    unsigned char *prm_rasterImage_call_bor_uChr_ptr_in_buffer_byte,
    uint32_t prm_rasterImage_call_x_u32_val_len_length_byte) {
    unsigned char loc_rasterImage_call_own_uChr_arr4_buffer_encodedValue_byte[4];
    int_rasterImage_call_encode_bigEndianValue_x_x_void_x(
        loc_rasterImage_call_own_uChr_arr4_buffer_encodedValue_byte, prm_rasterImage_call_x_u32_val_len_length_byte);
    fwrite(loc_rasterImage_call_own_uChr_arr4_buffer_encodedValue_byte, 1, 4, prm_rasterImage_call_bor_file_ptr_hdl_outputFile_x);
    fwrite(prm_rasterImage_call_bor_char_ptrC_in_chunkType_byte,1,4,prm_rasterImage_call_bor_file_ptr_hdl_outputFile_x);
    uint32_t loc_rasterImage_call_x_u32_val_res_cyclicRedundancyCheck_x =
        crc32(0, (const unsigned char *)prm_rasterImage_call_bor_char_ptrC_in_chunkType_byte, 4);
    if(prm_rasterImage_call_x_u32_val_len_length_byte) {
        loc_rasterImage_call_x_u32_val_res_cyclicRedundancyCheck_x = crc32(loc_rasterImage_call_x_u32_val_res_cyclicRedundancyCheck_x,
            prm_rasterImage_call_bor_uChr_ptr_in_buffer_byte,
            prm_rasterImage_call_x_u32_val_len_length_byte);
        fwrite(prm_rasterImage_call_bor_uChr_ptr_in_buffer_byte,
            1,
            prm_rasterImage_call_x_u32_val_len_length_byte,
            prm_rasterImage_call_bor_file_ptr_hdl_outputFile_x);
    }
    int_rasterImage_call_encode_bigEndianValue_x_x_void_x(
        loc_rasterImage_call_own_uChr_arr4_buffer_encodedValue_byte, loc_rasterImage_call_x_u32_val_res_cyclicRedundancyCheck_x);
    fwrite(loc_rasterImage_call_own_uChr_arr4_buffer_encodedValue_byte, 1, 4, prm_rasterImage_call_bor_file_ptr_hdl_outputFile_x);
}

unsigned char *ext_rasterImage_call_compress_pixelBuffer_x_give_uChrPtr_byte(
    const file_graphics_call_x_recPage_val_als_page_x *prm_rasterImage_call_bor_page_ptrC_in_page_x,
    bool prm_rasterImage_call_x_bool_val_flag_isPortableNetworkGraphic_x,
    unsigned long *prm_rasterImage_call_bor_ul_ptr_out_length_byte) {
    bool loc_rasterImage_call_x_bool_val_flag_hasTransparency_x =
        prm_rasterImage_call_x_bool_val_flag_isPortableNetworkGraphic_x &&
        prm_rasterImage_call_bor_page_ptrC_in_page_x->fld_graphics_call_x_bool_val_flag_hasTransparency_x;
    size_t loc_rasterImage_call_x_size_val_size_bufferSize_byte =
        ((size_t)(3 + loc_rasterImage_call_x_bool_val_flag_hasTransparency_x) *
                prm_rasterImage_call_bor_page_ptrC_in_page_x->fld_graphics_call_x_int_val_size_width_px +
            prm_rasterImage_call_x_bool_val_flag_isPortableNetworkGraphic_x) *
        prm_rasterImage_call_bor_page_ptrC_in_page_x->fld_graphics_call_x_int_val_size_height_px;
    unsigned char *loc_rasterImage_call_own_uChr_ptr_res_rawBuffer_byte=malloc(loc_rasterImage_call_x_size_val_size_bufferSize_byte);
    if(!loc_rasterImage_call_own_uChr_ptr_res_rawBuffer_byte)return NULL;
    unsigned char *loc_rasterImage_call_bor_uChr_ptr_res_destinationCursor_byte=loc_rasterImage_call_own_uChr_ptr_res_rawBuffer_byte;
    const unsigned char *loc_rasterImage_call_bor_uChr_ptrC_res_sourceCursor_byte =
        prm_rasterImage_call_bor_page_ptrC_in_page_x->fld_graphics_call_bor_uChr_ptr_graphics_pixelBuffer_byte;
    for(int loc_rasterImage_call_x_int_val_idx_rowIndex_row = 0;
        loc_rasterImage_call_x_int_val_idx_rowIndex_row <
        prm_rasterImage_call_bor_page_ptrC_in_page_x->fld_graphics_call_x_int_val_size_height_px;
        loc_rasterImage_call_x_int_val_idx_rowIndex_row++) {
        if(prm_rasterImage_call_x_bool_val_flag_isPortableNetworkGraphic_x)
            *loc_rasterImage_call_bor_uChr_ptr_res_destinationCursor_byte++ = 0;
        for(int loc_rasterImage_call_x_int_val_idx_columnIndex_col = 0;
            loc_rasterImage_call_x_int_val_idx_columnIndex_col <
            prm_rasterImage_call_bor_page_ptrC_in_page_x->fld_graphics_call_x_int_val_size_width_px;
            loc_rasterImage_call_x_int_val_idx_columnIndex_col++, loc_rasterImage_call_bor_uChr_ptrC_res_sourceCursor_byte += 4) {
            *loc_rasterImage_call_bor_uChr_ptr_res_destinationCursor_byte++ =
                loc_rasterImage_call_bor_uChr_ptrC_res_sourceCursor_byte[2];
            *loc_rasterImage_call_bor_uChr_ptr_res_destinationCursor_byte++ =
                loc_rasterImage_call_bor_uChr_ptrC_res_sourceCursor_byte[1];
            *loc_rasterImage_call_bor_uChr_ptr_res_destinationCursor_byte++ =
                loc_rasterImage_call_bor_uChr_ptrC_res_sourceCursor_byte[0];
            if(loc_rasterImage_call_x_bool_val_flag_hasTransparency_x)
                *loc_rasterImage_call_bor_uChr_ptr_res_destinationCursor_byte++ =
                    loc_rasterImage_call_bor_uChr_ptrC_res_sourceCursor_byte[3];
        }
    }
    *prm_rasterImage_call_bor_ul_ptr_out_length_byte=compressBound((unsigned long)loc_rasterImage_call_x_size_val_size_bufferSize_byte);
    unsigned char *loc_rasterImage_call_own_uChr_ptr_res_outputBuffer_byte=malloc(*prm_rasterImage_call_bor_ul_ptr_out_length_byte);
    if(loc_rasterImage_call_own_uChr_ptr_res_outputBuffer_byte &&
        compress2(loc_rasterImage_call_own_uChr_ptr_res_outputBuffer_byte,
            prm_rasterImage_call_bor_ul_ptr_out_length_byte,
            loc_rasterImage_call_own_uChr_ptr_res_rawBuffer_byte,
            (unsigned long)loc_rasterImage_call_x_size_val_size_bufferSize_byte,
            Z_BEST_SPEED) != Z_OK) {
        free(loc_rasterImage_call_own_uChr_ptr_res_outputBuffer_byte);
        loc_rasterImage_call_own_uChr_ptr_res_outputBuffer_byte = NULL;
    }
    free(loc_rasterImage_call_own_uChr_ptr_res_rawBuffer_byte);
    return loc_rasterImage_call_own_uChr_ptr_res_outputBuffer_byte;
}

bool ext_rasterImage_call_write_rasterImage_x_x_bool_x(FILE *prm_rasterImage_call_bor_file_ptr_hdl_outputFile_x,
    const file_job_call_x_recJob_val_als_job_x *prm_rasterImage_call_bor_job_ptrC_in_job_x,
    size_t prm_rasterImage_call_x_size_val_idx_pageIndex_page) {
    file_graphics_call_x_recPage_val_als_page_x loc_rasterImage_call_x_page_val_res_page_x;
    if(!ext_graphics_call_draw_page_x_x_bool_x(&loc_rasterImage_call_x_page_val_res_page_x,
           prm_rasterImage_call_bor_job_ptrC_in_job_x,
           prm_rasterImage_call_x_size_val_idx_pageIndex_page,
           prm_rasterImage_call_bor_job_ptrC_in_job_x->fld_job_call_x_configuration_val_cfg_configuration_x
                       .fld_job_call_x_int_val_setting_labelMode_x == file_job_call_x_int_val_cnst_plateMode_x
               ? 10
               : 16,
           false))
        return false;
    unsigned long loc_rasterImage_call_x_ul_val_len_length_byte;
    unsigned char *loc_rasterImage_call_own_uChr_ptr_res_compressedBuffer_byte =
        ext_rasterImage_call_compress_pixelBuffer_x_give_uChrPtr_byte(
            &loc_rasterImage_call_x_page_val_res_page_x, true, &loc_rasterImage_call_x_ul_val_len_length_byte);
    if(loc_rasterImage_call_own_uChr_ptr_res_compressedBuffer_byte){
        unsigned char loc_rasterImage_call_own_uChr_arr13_buffer_imageHeader_byte[13] = {0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            8,
            loc_rasterImage_call_x_page_val_res_page_x.fld_graphics_call_x_bool_val_flag_hasTransparency_x ? 6 : 2},
                      loc_rasterImage_call_own_uChr_arr9_buffer_pixelDensity_byte[9];
        int_rasterImage_call_encode_bigEndianValue_x_x_void_x(loc_rasterImage_call_own_uChr_arr13_buffer_imageHeader_byte,
            loc_rasterImage_call_x_page_val_res_page_x.fld_graphics_call_x_int_val_size_width_px);
        int_rasterImage_call_encode_bigEndianValue_x_x_void_x(loc_rasterImage_call_own_uChr_arr13_buffer_imageHeader_byte + 4,
            loc_rasterImage_call_x_page_val_res_page_x.fld_graphics_call_x_int_val_size_height_px);
        int_rasterImage_call_encode_bigEndianValue_x_x_void_x(loc_rasterImage_call_own_uChr_arr9_buffer_pixelDensity_byte,
            (uint32_t)(loc_rasterImage_call_x_page_val_res_page_x.fld_graphics_call_x_dbl_val_ratio_scale_pxPerMm * 1000));
        int_rasterImage_call_encode_bigEndianValue_x_x_void_x(loc_rasterImage_call_own_uChr_arr9_buffer_pixelDensity_byte + 4,
            (uint32_t)(loc_rasterImage_call_x_page_val_res_page_x.fld_graphics_call_x_dbl_val_ratio_scale_pxPerMm * 1000));
        loc_rasterImage_call_own_uChr_arr9_buffer_pixelDensity_byte[8] = 1;
        fwrite("\211PNG\r\n\032\n",1,8,prm_rasterImage_call_bor_file_ptr_hdl_outputFile_x);
        int_rasterImage_call_write_imageChunk_x_x_void_x(prm_rasterImage_call_bor_file_ptr_hdl_outputFile_x,
            "IHDR",
            loc_rasterImage_call_own_uChr_arr13_buffer_imageHeader_byte,
            13);
        int_rasterImage_call_write_imageChunk_x_x_void_x(
            prm_rasterImage_call_bor_file_ptr_hdl_outputFile_x, "pHYs", loc_rasterImage_call_own_uChr_arr9_buffer_pixelDensity_byte, 9);
        int_rasterImage_call_write_imageChunk_x_x_void_x(prm_rasterImage_call_bor_file_ptr_hdl_outputFile_x,
            "IDAT",
            loc_rasterImage_call_own_uChr_ptr_res_compressedBuffer_byte,
            loc_rasterImage_call_x_ul_val_len_length_byte);
        int_rasterImage_call_write_imageChunk_x_x_void_x(prm_rasterImage_call_bor_file_ptr_hdl_outputFile_x, "IEND", NULL, 0);
    }
    ext_graphics_call_release_page_x_x_void_x(&loc_rasterImage_call_x_page_val_res_page_x);
    bool loc_rasterImage_call_x_bool_val_flag_isSuccessful_x =
        loc_rasterImage_call_own_uChr_ptr_res_compressedBuffer_byte && !ferror(prm_rasterImage_call_bor_file_ptr_hdl_outputFile_x);
    free(loc_rasterImage_call_own_uChr_ptr_res_compressedBuffer_byte);
    return loc_rasterImage_call_x_bool_val_flag_isSuccessful_x;
}
