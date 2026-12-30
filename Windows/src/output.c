#include "label.h"
#include "draw.h"
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include <fcntl.h>
extern unsigned char *ext_rasterImage_call_compress_pixelBuffer_x_give_uChrPtr_byte(
    const file_graphics_call_x_recPage_val_als_page_x *, bool, unsigned long *);
extern bool ext_rasterImage_call_write_rasterImage_x_x_bool_x(FILE *,const file_job_call_x_recJob_val_als_job_x *,size_t);

static void int_output_call_write_documentObject_x_x_void_x(FILE *prm_output_call_bor_file_ptr_hdl_outputFile_x,
    int64_t *prm_output_call_bor_i64_ptr_io_objectOffsetTable_byte,
    size_t prm_output_call_x_size_val_idx_objectIndex_elem) {
    prm_output_call_bor_i64_ptr_io_objectOffsetTable_byte[prm_output_call_x_size_val_idx_objectIndex_elem] =
        _ftelli64(prm_output_call_bor_file_ptr_hdl_outputFile_x);
    fprintf(prm_output_call_bor_file_ptr_hdl_outputFile_x,"%zu 0 obj\n",prm_output_call_x_size_val_idx_objectIndex_elem);
}
static bool int_output_call_write_documentPage_x_x_bool_x(FILE *prm_output_call_bor_file_ptr_hdl_outputFile_x,
    int64_t *prm_output_call_bor_i64_ptr_io_objectOffsetTable_byte,
    const file_job_call_x_recJob_val_als_job_x *prm_output_call_bor_job_ptrC_in_job_x,
    size_t prm_output_call_x_size_val_idx_pageIndex_page) {
    file_graphics_call_x_recPage_val_als_page_x loc_output_call_x_page_val_res_page_x;
    /* The backdrop and annotations are rasterized. All QR modules remain vectors. */
    if(!ext_graphics_call_draw_page_x_x_bool_x(&loc_output_call_x_page_val_res_page_x,
           prm_output_call_bor_job_ptrC_in_job_x,
           prm_output_call_x_size_val_idx_pageIndex_page,
           8,
           true))
        return false;
    unsigned long loc_output_call_x_ul_val_len_length_byte;
    unsigned char *loc_output_call_own_uChr_ptr_res_compressedData_byte = ext_rasterImage_call_compress_pixelBuffer_x_give_uChrPtr_byte(
        &loc_output_call_x_page_val_res_page_x, false, &loc_output_call_x_ul_val_len_length_byte);
    if(!loc_output_call_own_uChr_ptr_res_compressedData_byte) {
        ext_graphics_call_release_page_x_x_void_x(&loc_output_call_x_page_val_res_page_x);
        return false;
    }
    double loc_output_call_x_dbl_val_size_width_mm =
               loc_output_call_x_page_val_res_page_x.fld_graphics_call_x_int_val_size_width_px /
               loc_output_call_x_page_val_res_page_x.fld_graphics_call_x_dbl_val_ratio_scale_pxPerMm,
           loc_output_call_x_dbl_val_size_height_mm =
               loc_output_call_x_page_val_res_page_x.fld_graphics_call_x_int_val_size_height_px /
               loc_output_call_x_page_val_res_page_x.fld_graphics_call_x_dbl_val_ratio_scale_pxPerMm,
           loc_output_call_x_dbl_val_ratio_conversionRatio_pointPerMm = 72 / 25.4;
    size_t loc_output_call_x_size_val_idx_firstObjectIndex_elem=4+4*prm_output_call_x_size_val_idx_pageIndex_page;
    int_output_call_write_documentObject_x_x_void_x(prm_output_call_bor_file_ptr_hdl_outputFile_x,
        prm_output_call_bor_i64_ptr_io_objectOffsetTable_byte,
        loc_output_call_x_size_val_idx_firstObjectIndex_elem);
    fprintf(prm_output_call_bor_file_ptr_hdl_outputFile_x,
        "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 %.6f %.6f] "
        "/Resources << /XObject << /Bg %zu 0 R >> >> /Contents %zu 0 R >>\nendobj\n",
        loc_output_call_x_dbl_val_size_width_mm * loc_output_call_x_dbl_val_ratio_conversionRatio_pointPerMm,
        loc_output_call_x_dbl_val_size_height_mm * loc_output_call_x_dbl_val_ratio_conversionRatio_pointPerMm,
        loc_output_call_x_size_val_idx_firstObjectIndex_elem + 1,
        loc_output_call_x_size_val_idx_firstObjectIndex_elem + 2);
    int_output_call_write_documentObject_x_x_void_x(prm_output_call_bor_file_ptr_hdl_outputFile_x,
        prm_output_call_bor_i64_ptr_io_objectOffsetTable_byte,
        loc_output_call_x_size_val_idx_firstObjectIndex_elem + 1);
    fprintf(prm_output_call_bor_file_ptr_hdl_outputFile_x,
        "<< /Type /XObject /Subtype /Image /Width %d /Height %d /ColorSpace /DeviceRGB "
        "/BitsPerComponent 8 /Filter /FlateDecode /Length %lu >>\nstream\n",
        loc_output_call_x_page_val_res_page_x.fld_graphics_call_x_int_val_size_width_px,
        loc_output_call_x_page_val_res_page_x.fld_graphics_call_x_int_val_size_height_px,
        loc_output_call_x_ul_val_len_length_byte);
    fwrite(loc_output_call_own_uChr_ptr_res_compressedData_byte,
        1,
        loc_output_call_x_ul_val_len_length_byte,
        prm_output_call_bor_file_ptr_hdl_outputFile_x);
    free(loc_output_call_own_uChr_ptr_res_compressedData_byte);
    fputs("\nendstream\nendobj\n",prm_output_call_bor_file_ptr_hdl_outputFile_x);
    int_output_call_write_documentObject_x_x_void_x(prm_output_call_bor_file_ptr_hdl_outputFile_x,
        prm_output_call_bor_i64_ptr_io_objectOffsetTable_byte,
        loc_output_call_x_size_val_idx_firstObjectIndex_elem + 2);
    fprintf(prm_output_call_bor_file_ptr_hdl_outputFile_x,
        "<< /Length %zu 0 R >>\nstream\n",
        loc_output_call_x_size_val_idx_firstObjectIndex_elem + 3);
    int64_t loc_output_call_x_i64_val_off_startOffset_byte=_ftelli64(prm_output_call_bor_file_ptr_hdl_outputFile_x);
    fprintf(prm_output_call_bor_file_ptr_hdl_outputFile_x,
        "q %.6f 0 0 %.6f 0 0 cm /Bg Do Q\n"
        "q %.9f 0 0 %.9f 0 %.6f cm 0 g\n",
        loc_output_call_x_dbl_val_size_width_mm * loc_output_call_x_dbl_val_ratio_conversionRatio_pointPerMm,
        loc_output_call_x_dbl_val_size_height_mm * loc_output_call_x_dbl_val_ratio_conversionRatio_pointPerMm,
        loc_output_call_x_dbl_val_ratio_conversionRatio_pointPerMm,
        -loc_output_call_x_dbl_val_ratio_conversionRatio_pointPerMm,
        loc_output_call_x_dbl_val_size_height_mm * loc_output_call_x_dbl_val_ratio_conversionRatio_pointPerMm);
    ext_graphics_call_draw_vectorOverlay_x_x_void_x(&loc_output_call_x_page_val_res_page_x,
        prm_output_call_bor_job_ptrC_in_job_x,
        prm_output_call_x_size_val_idx_pageIndex_page,
        prm_output_call_bor_file_ptr_hdl_outputFile_x);
    ext_graphics_call_release_page_x_x_void_x(&loc_output_call_x_page_val_res_page_x);
    fputs("Q\n",prm_output_call_bor_file_ptr_hdl_outputFile_x);
    int64_t loc_output_call_x_i64_val_len_length_byte =
        _ftelli64(prm_output_call_bor_file_ptr_hdl_outputFile_x) - loc_output_call_x_i64_val_off_startOffset_byte;
    fputs("\nendstream\nendobj\n",prm_output_call_bor_file_ptr_hdl_outputFile_x);
    int_output_call_write_documentObject_x_x_void_x(prm_output_call_bor_file_ptr_hdl_outputFile_x,
        prm_output_call_bor_i64_ptr_io_objectOffsetTable_byte,
        loc_output_call_x_size_val_idx_firstObjectIndex_elem + 3);
    fprintf(prm_output_call_bor_file_ptr_hdl_outputFile_x,"%lld\nendobj\n",(long long)loc_output_call_x_i64_val_len_length_byte);
    return !ferror(prm_output_call_bor_file_ptr_hdl_outputFile_x);
}

static bool int_output_call_write_portableDocument_x_x_bool_x(FILE *prm_output_call_bor_file_ptr_hdl_outputFile_x,
    const file_job_call_x_recJob_val_als_job_x *prm_output_call_bor_job_ptrC_in_job_x) {
    size_t loc_output_call_x_size_val_cnt_pageCount_page =
               ext_graphics_call_calculate_pageCount_x_x_size_page(prm_output_call_bor_job_ptrC_in_job_x),
           loc_output_call_x_size_val_cnt_objectCount_elem = 4 + 4 * loc_output_call_x_size_val_cnt_pageCount_page;
    int64_t *loc_output_call_own_i64_ptr_res_objectOffsetTable_byte =
        calloc(loc_output_call_x_size_val_cnt_objectCount_elem, sizeof(*loc_output_call_own_i64_ptr_res_objectOffsetTable_byte));
    if(!loc_output_call_own_i64_ptr_res_objectOffsetTable_byte)return false;
    fputs("%PDF-1.5\n%\xe2\xe3\xcf\xd3\n",prm_output_call_bor_file_ptr_hdl_outputFile_x);
    int_output_call_write_documentObject_x_x_void_x(
        prm_output_call_bor_file_ptr_hdl_outputFile_x, loc_output_call_own_i64_ptr_res_objectOffsetTable_byte, 1);
    fputs("<< /Type /Catalog /Pages 2 0 R /ViewerPreferences << /PrintScaling /None >> >>\nendobj\n",
        prm_output_call_bor_file_ptr_hdl_outputFile_x);
    int_output_call_write_documentObject_x_x_void_x(
        prm_output_call_bor_file_ptr_hdl_outputFile_x, loc_output_call_own_i64_ptr_res_objectOffsetTable_byte, 2);
    fprintf(prm_output_call_bor_file_ptr_hdl_outputFile_x,
        "<< /Type /Pages /Count %zu /Kids [",
        loc_output_call_x_size_val_cnt_pageCount_page);
    for(size_t loc_output_call_x_size_val_idx_pageIndex_page = 0;
        loc_output_call_x_size_val_idx_pageIndex_page < loc_output_call_x_size_val_cnt_pageCount_page;
        loc_output_call_x_size_val_idx_pageIndex_page++)
        fprintf(prm_output_call_bor_file_ptr_hdl_outputFile_x, "%zu 0 R ", 4 + 4 * loc_output_call_x_size_val_idx_pageIndex_page);
    fputs("] >>\nendobj\n",prm_output_call_bor_file_ptr_hdl_outputFile_x);
    int_output_call_write_documentObject_x_x_void_x(
        prm_output_call_bor_file_ptr_hdl_outputFile_x, loc_output_call_own_i64_ptr_res_objectOffsetTable_byte, 3);
    fputs("<< /Author (KevinHo) >>\nendobj\n", prm_output_call_bor_file_ptr_hdl_outputFile_x);
    for(size_t loc_output_call_x_size_val_idx_pageIndex_page = 0;
        loc_output_call_x_size_val_idx_pageIndex_page < loc_output_call_x_size_val_cnt_pageCount_page;
        loc_output_call_x_size_val_idx_pageIndex_page++)
        if(!int_output_call_write_documentPage_x_x_bool_x(prm_output_call_bor_file_ptr_hdl_outputFile_x,
               loc_output_call_own_i64_ptr_res_objectOffsetTable_byte,
               prm_output_call_bor_job_ptrC_in_job_x,
               loc_output_call_x_size_val_idx_pageIndex_page)) {
            free(loc_output_call_own_i64_ptr_res_objectOffsetTable_byte);
            return false;
        }
    int64_t loc_output_call_x_i64_val_off_crossReferenceOffset_byte=_ftelli64(prm_output_call_bor_file_ptr_hdl_outputFile_x);
    fprintf(prm_output_call_bor_file_ptr_hdl_outputFile_x,
        "xref\n0 %zu\n0000000000 65535 f \n",
        loc_output_call_x_size_val_cnt_objectCount_elem);
    for(size_t loc_output_call_x_size_val_idx_objectIndex_elem = 1;
        loc_output_call_x_size_val_idx_objectIndex_elem < loc_output_call_x_size_val_cnt_objectCount_elem;
        loc_output_call_x_size_val_idx_objectIndex_elem++)
        fprintf(prm_output_call_bor_file_ptr_hdl_outputFile_x,
            "%010lld 00000 n \n",
            (long long)loc_output_call_own_i64_ptr_res_objectOffsetTable_byte[loc_output_call_x_size_val_idx_objectIndex_elem]);
    free(loc_output_call_own_i64_ptr_res_objectOffsetTable_byte);
    fprintf(prm_output_call_bor_file_ptr_hdl_outputFile_x,
        "trailer\n<< /Root 1 0 R /Info 3 0 R /Size %zu >>\nstartxref\n%lld\n%%%%EOF\n",
        loc_output_call_x_size_val_cnt_objectCount_elem,
        (long long)loc_output_call_x_i64_val_off_crossReferenceOffset_byte);
    return !ferror(prm_output_call_bor_file_ptr_hdl_outputFile_x);
}

extern bool ext_vectorImage_call_write_vectorImage_x_x_bool_x(FILE *,const file_job_call_x_recJob_val_als_job_x *,size_t);
int ext_output_call_get_fileFormat_x_x_int_x(const wchar_t *prm_output_call_bor_wChr_ptrC_in_fileExtension_elem){
    if(prm_output_call_bor_wChr_ptrC_in_fileExtension_elem){
        if(!_wcsicmp(prm_output_call_bor_wChr_ptrC_in_fileExtension_elem, L".pdf"))
            return file_graphics_call_x_int_val_cnst_portableDocumentFormat_x;
        if(!_wcsicmp(prm_output_call_bor_wChr_ptrC_in_fileExtension_elem, L".png"))
            return file_graphics_call_x_int_val_cnst_portableNetworkGraphic_x;
        if(!_wcsicmp(prm_output_call_bor_wChr_ptrC_in_fileExtension_elem, L".svg"))
            return file_graphics_call_x_int_val_cnst_scalableVectorGraphic_x;
    }
    return -1;
}
static bool int_output_call_write_output_x_x_bool_x(const file_job_call_x_recJob_val_als_job_x *prm_output_call_bor_job_ptrC_in_job_x,
    const wchar_t *prm_output_call_bor_wChr_ptrC_in_filePath_elem,
    int prm_output_call_x_int_val_in_imageFormat_x,
    size_t prm_output_call_x_size_val_idx_outputIndex_elem,
    const char *prm_output_call_bor_char_ptrC_in_manifestText_byte) {
    size_t loc_output_call_x_size_val_cap_pathCapacity_elem=wcslen(prm_output_call_bor_wChr_ptrC_in_filePath_elem)+50;
    wchar_t *loc_output_call_own_wChr_ptr_res_temporaryPath_elem =
        calloc(loc_output_call_x_size_val_cap_pathCapacity_elem, sizeof(*loc_output_call_own_wChr_ptr_res_temporaryPath_elem));
    if(!loc_output_call_own_wChr_ptr_res_temporaryPath_elem)return false;
    swprintf(loc_output_call_own_wChr_ptr_res_temporaryPath_elem,
        loc_output_call_x_size_val_cap_pathCapacity_elem,
        L"%ls.%lu.%llu.part",
        prm_output_call_bor_wChr_ptrC_in_filePath_elem,
        GetCurrentProcessId(),
        GetTickCount64());
    HANDLE loc_output_call_own_handle_val_hdl_fileHandle_x = CreateFileW(
        loc_output_call_own_wChr_ptr_res_temporaryPath_elem, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
    if(loc_output_call_own_handle_val_hdl_fileHandle_x == INVALID_HANDLE_VALUE) {
        free(loc_output_call_own_wChr_ptr_res_temporaryPath_elem);
        return false;
    }
    int loc_output_call_x_int_val_res_fileDescriptor_x =
        _open_osfhandle((intptr_t)loc_output_call_own_handle_val_hdl_fileHandle_x, _O_WRONLY | _O_BINARY);
    FILE *loc_output_call_own_file_ptr_hdl_outputFile_x =
        loc_output_call_x_int_val_res_fileDescriptor_x >= 0 ? _fdopen(loc_output_call_x_int_val_res_fileDescriptor_x, "wb") : NULL;
    bool loc_output_call_x_bool_val_flag_isSuccessful_x=false;
    if(loc_output_call_own_file_ptr_hdl_outputFile_x){
        loc_output_call_x_bool_val_flag_isSuccessful_x =
            prm_output_call_bor_char_ptrC_in_manifestText_byte
                ? fputs(prm_output_call_bor_char_ptrC_in_manifestText_byte, loc_output_call_own_file_ptr_hdl_outputFile_x) >= 0
            : prm_output_call_x_int_val_in_imageFormat_x == file_graphics_call_x_int_val_cnst_portableDocumentFormat_x
                ? int_output_call_write_portableDocument_x_x_bool_x(
                      loc_output_call_own_file_ptr_hdl_outputFile_x, prm_output_call_bor_job_ptrC_in_job_x)
            : prm_output_call_x_int_val_in_imageFormat_x == file_graphics_call_x_int_val_cnst_scalableVectorGraphic_x
                ? ext_vectorImage_call_write_vectorImage_x_x_bool_x(loc_output_call_own_file_ptr_hdl_outputFile_x,
                      prm_output_call_bor_job_ptrC_in_job_x,
                      prm_output_call_x_size_val_idx_outputIndex_elem)
                : ext_rasterImage_call_write_rasterImage_x_x_bool_x(loc_output_call_own_file_ptr_hdl_outputFile_x,
                      prm_output_call_bor_job_ptrC_in_job_x,
                      prm_output_call_x_size_val_idx_outputIndex_elem);
        if(fclose(loc_output_call_own_file_ptr_hdl_outputFile_x))loc_output_call_x_bool_val_flag_isSuccessful_x=false;
        if(loc_output_call_x_bool_val_flag_isSuccessful_x)
            loc_output_call_x_bool_val_flag_isSuccessful_x = MoveFileExW(loc_output_call_own_wChr_ptr_res_temporaryPath_elem,
                                                                 prm_output_call_bor_wChr_ptrC_in_filePath_elem,
                                                                 MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
    }else if(loc_output_call_x_int_val_res_fileDescriptor_x>=0)_close(loc_output_call_x_int_val_res_fileDescriptor_x);
    else CloseHandle(loc_output_call_own_handle_val_hdl_fileHandle_x);
    if(!loc_output_call_x_bool_val_flag_isSuccessful_x)DeleteFileW(loc_output_call_own_wChr_ptr_res_temporaryPath_elem);
    free(loc_output_call_own_wChr_ptr_res_temporaryPath_elem);
    return loc_output_call_x_bool_val_flag_isSuccessful_x;
}

bool ext_output_call_write_image_x_x_bool_x(const file_job_call_x_recJob_val_als_job_x *prm_output_call_bor_job_ptrC_in_job_x,
    const wchar_t *prm_output_call_bor_wChr_ptrC_in_filePath_elem,
    int prm_output_call_x_int_val_in_imageFormat_x,
    size_t prm_output_call_x_size_val_idx_outputIndex_elem) {
    return int_output_call_write_output_x_x_bool_x(prm_output_call_bor_job_ptrC_in_job_x,
        prm_output_call_bor_wChr_ptrC_in_filePath_elem,
        prm_output_call_x_int_val_in_imageFormat_x,
        prm_output_call_x_size_val_idx_outputIndex_elem,
        NULL);
}
int label_save_list(
    const wchar_t *prm_output_call_bor_wChr_ptrC_in_filePath_elem, const char *prm_output_call_bor_char_ptrC_in_manifestText_byte) {
    return prm_output_call_bor_wChr_ptrC_in_filePath_elem && prm_output_call_bor_char_ptrC_in_manifestText_byte &&
           int_output_call_write_output_x_x_bool_x(
               NULL, prm_output_call_bor_wChr_ptrC_in_filePath_elem, 0, 0, prm_output_call_bor_char_ptrC_in_manifestText_byte);
}
