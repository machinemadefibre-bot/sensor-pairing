#include "label.h"
#include "draw.h"
#include <stdlib.h>

static file_job_call_x_recJob_val_als_job_x int_label_call_x_job_val_res_job_x;
static file_graphics_call_x_recPage_val_als_page_x int_label_call_x_page_val_res_previewPage_x;

void label_end(void){
    ext_graphics_call_release_page_x_x_void_x(&int_label_call_x_page_val_res_previewPage_x);
    ext_job_call_release_job_x_x_void_x(&int_label_call_x_job_val_res_job_x);
    ext_encoding_call_deinitialize_encoder_x_x_void_x();
}

int label_start(void){
    label_end();
    int loc_label_call_x_int_val_stat_resultCode_x=ext_encoding_call_initialize_encoder_x_x_int_x();
    if(!loc_label_call_x_int_val_stat_resultCode_x)return 0;
    ext_encoding_call_deinitialize_encoder_x_x_void_x();
    return loc_label_call_x_int_val_stat_resultCode_x+10;
}

void label_free(char *prm_label_call_take_char_ptr_in_codeText_byte){free(prm_label_call_take_char_ptr_in_codeText_byte);}
int label_slots(int prm_label_call_x_int_val_idx_templateIndex_elem){
    if((unsigned)prm_label_call_x_int_val_idx_templateIndex_elem>=file_job_call_x_int_val_cnst_layoutCount_elem)return 0;
    return int_job_call_is_secondPass_x_x_bool_x(prm_label_call_x_int_val_idx_templateIndex_elem)
               ? -ext_job_any_x_int_arr9C_cnt_templateSlotCount_elem[prm_label_call_x_int_val_idx_templateIndex_elem]
               : ext_job_any_x_int_arr9C_cnt_templateSlotCount_elem[prm_label_call_x_int_val_idx_templateIndex_elem];
}

const wchar_t *label_build(int prm_label_call_x_int_val_in_labelMode_x,
    int prm_label_call_x_int_val_idx_templateIndex_elem,
    int prm_label_call_x_int_val_idx_deviceTypeIndex_elem,
    int prm_label_call_x_int_val_flag_hasCollector_x,
    int prm_label_call_x_int_val_flag_hasEnhancedCorrection_x,
    char *prm_label_call_bor_char_ptr_io_manifestText_byte) {
    return label_build_cabinet(prm_label_call_x_int_val_in_labelMode_x,
        prm_label_call_x_int_val_idx_templateIndex_elem,
        prm_label_call_x_int_val_idx_deviceTypeIndex_elem,
        prm_label_call_x_int_val_flag_hasCollector_x,
        prm_label_call_x_int_val_flag_hasEnhancedCorrection_x,
        prm_label_call_bor_char_ptr_io_manifestText_byte,
        NULL);
}

const wchar_t *label_build_cabinet(int prm_label_call_x_int_val_in_labelMode_x,
    int prm_label_call_x_int_val_idx_templateIndex_elem,
    int prm_label_call_x_int_val_idx_deviceTypeIndex_elem,
    int prm_label_call_x_int_val_flag_hasCollector_x,
    int prm_label_call_x_int_val_flag_hasEnhancedCorrection_x,
    char *prm_label_call_bor_char_ptr_io_manifestText_byte,
    const char *prm_label_call_bor_char_ptrC_in_cabinetModel_byte) {
    return label_build_payload(prm_label_call_x_int_val_in_labelMode_x,
        prm_label_call_x_int_val_idx_templateIndex_elem,
        prm_label_call_x_int_val_idx_deviceTypeIndex_elem,
        prm_label_call_x_int_val_flag_hasCollector_x,
        prm_label_call_x_int_val_flag_hasEnhancedCorrection_x,
        prm_label_call_bor_char_ptr_io_manifestText_byte,
        prm_label_call_bor_char_ptrC_in_cabinetModel_byte,
        NULL);
}

const wchar_t *label_build_payload(int prm_label_call_x_int_val_in_labelMode_x,
    int prm_label_call_x_int_val_idx_templateIndex_elem,
    int prm_label_call_x_int_val_idx_deviceTypeIndex_elem,
    int prm_label_call_x_int_val_flag_hasCollector_x,
    int prm_label_call_x_int_val_flag_hasEnhancedCorrection_x,
    char *prm_label_call_bor_char_ptr_io_manifestText_byte,
    const char *prm_label_call_bor_char_ptrC_in_cabinetModel_byte,
    const char *prm_label_call_bor_char_ptrC_in_extraPayload_byte) {
    ext_graphics_call_release_page_x_x_void_x(&int_label_call_x_page_val_res_previewPage_x);
    ext_job_call_release_job_x_x_void_x(&int_label_call_x_job_val_res_job_x);
    if(!prm_label_call_bor_char_ptr_io_manifestText_byte ||
        (unsigned)prm_label_call_x_int_val_in_labelMode_x > file_job_call_x_int_val_cnst_markerMode_x ||
        (prm_label_call_x_int_val_in_labelMode_x == file_job_call_x_int_val_cnst_plateMode_x &&
            (unsigned)prm_label_call_x_int_val_idx_templateIndex_elem >= file_job_call_x_int_val_cnst_layoutCount_elem) ||
        (prm_label_call_x_int_val_in_labelMode_x == file_job_call_x_int_val_cnst_deviceMode_x &&
            (unsigned)prm_label_call_x_int_val_idx_deviceTypeIndex_elem >= 6))
        return L"请检查制码参数";
    file_job_call_x_recConfiguration_val_als_configuration_x loc_label_call_x_configuration_val_cfg_configuration_x = {
        prm_label_call_x_int_val_in_labelMode_x,
        prm_label_call_x_int_val_idx_templateIndex_elem,
        prm_label_call_x_int_val_idx_deviceTypeIndex_elem,
        prm_label_call_x_int_val_flag_hasCollector_x &&
            !int_job_call_is_secondPass_x_x_bool_x(prm_label_call_x_int_val_idx_templateIndex_elem),
        prm_label_call_x_int_val_flag_hasEnhancedCorrection_x,
        prm_label_call_bor_char_ptrC_in_cabinetModel_byte,
        prm_label_call_bor_char_ptrC_in_extraPayload_byte};
    const wchar_t *loc_label_call_bor_wChr_ptrC_err_errorMessage_elem =
        ext_job_call_create_job_x_bor_wChrPtrC_elem(&int_label_call_x_job_val_res_job_x,
            loc_label_call_x_configuration_val_cfg_configuration_x,
            prm_label_call_bor_char_ptr_io_manifestText_byte);
    if(loc_label_call_bor_wChr_ptrC_err_errorMessage_elem)ext_job_call_release_job_x_x_void_x(&int_label_call_x_job_val_res_job_x);
    return loc_label_call_bor_wChr_ptrC_err_errorMessage_elem;
}

int label_count(void){return (int)int_label_call_x_job_val_res_job_x.fld_job_call_x_size_val_cnt_codeCount_elem;}
int label_dimensions(int prm_label_call_x_int_val_in_anchorMode_x,
    int *prm_label_call_bor_int_ptr_out_margin_mm,
    int *prm_label_call_bor_int_ptr_out_cutSize_mm) {
    file_job_call_x_recLabelSize_val_als_labelSize_x loc_label_call_x_labelSize_val_size_labelSize_x =
        prm_label_call_x_int_val_in_anchorMode_x == 2
            ? (file_job_call_x_recLabelSize_val_als_labelSize_x){20, 3}
            : int_job_call_get_labelSize_x_x_labelSize_x(prm_label_call_x_int_val_in_anchorMode_x != 0);
    *prm_label_call_bor_int_ptr_out_margin_mm=loc_label_call_x_labelSize_val_size_labelSize_x.fld_job_call_x_int_val_size_margin_mm;
    *prm_label_call_bor_int_ptr_out_cutSize_mm =
        int_job_call_calculate_cutSize_x_x_int_mm(loc_label_call_x_labelSize_val_size_labelSize_x);
    return loc_label_call_x_labelSize_val_size_labelSize_x.fld_job_call_x_int_val_size_symbolSide_mm;
}
int label_sticker_count(void){return (int)int_job_call_calculate_stickerCount_x_x_size_elem(&int_label_call_x_job_val_res_job_x);}
int label_pages(void){return (int)ext_graphics_call_calculate_pageCount_x_x_size_page(&int_label_call_x_job_val_res_job_x);}
int label_page_size(void){return file_job_call_x_int_val_cnst_labelCountPerPage_elem;}

const char *label_text(int prm_label_call_x_int_val_idx_codeIndex_elem){
    return (size_t)prm_label_call_x_int_val_idx_codeIndex_elem <
                   int_label_call_x_job_val_res_job_x.fld_job_call_x_size_val_cnt_codeCount_elem
               ? int_label_call_x_job_val_res_job_x
                     .fld_job_call_own_matrixCode_ptr_job_codeArray_elem[prm_label_call_x_int_val_idx_codeIndex_elem]
                     .fld_job_call_own_char_ptr_encoding_codeText_byte
               : NULL;
}

static const unsigned char *int_label_call_get_preview_x_bor_uChrPtrC_byte(int prm_label_call_x_int_val_idx_pageIndex_page,
    int *prm_label_call_bor_int_ptr_out_width_px,
    int *prm_label_call_bor_int_ptr_out_height_px,
    bool prm_label_call_x_bool_val_flag_shouldDrawSticker_x) {
    ext_graphics_call_release_page_x_x_void_x(&int_label_call_x_page_val_res_previewPage_x);
    *prm_label_call_bor_int_ptr_out_width_px=*prm_label_call_bor_int_ptr_out_height_px=0;
    if((size_t)prm_label_call_x_int_val_idx_pageIndex_page >=
            ext_graphics_call_calculate_pageCount_x_x_size_page(&int_label_call_x_job_val_res_job_x) ||
        !ext_graphics_call_draw_preview_x_x_bool_x(&int_label_call_x_page_val_res_previewPage_x,
            &int_label_call_x_job_val_res_job_x,
            prm_label_call_x_int_val_idx_pageIndex_page,
            prm_label_call_x_bool_val_flag_shouldDrawSticker_x))
        return NULL;
    *prm_label_call_bor_int_ptr_out_width_px=int_label_call_x_page_val_res_previewPage_x.fld_graphics_call_x_int_val_size_width_px;
    *prm_label_call_bor_int_ptr_out_height_px=int_label_call_x_page_val_res_previewPage_x.fld_graphics_call_x_int_val_size_height_px;
    return int_label_call_x_page_val_res_previewPage_x.fld_graphics_call_bor_uChr_ptr_graphics_pixelBuffer_byte;
}

const unsigned char *label_preview(int prm_label_call_x_int_val_idx_pageIndex_page,
    int *prm_label_call_bor_int_ptr_out_width_px,
    int *prm_label_call_bor_int_ptr_out_height_px) {
    return int_label_call_get_preview_x_bor_uChrPtrC_byte(prm_label_call_x_int_val_idx_pageIndex_page,
        prm_label_call_bor_int_ptr_out_width_px,
        prm_label_call_bor_int_ptr_out_height_px,
        false);
}
const unsigned char *label_stickers(int prm_label_call_x_int_val_idx_pageIndex_page,
    int *prm_label_call_bor_int_ptr_out_width_px,
    int *prm_label_call_bor_int_ptr_out_height_px) {
    return int_label_call_get_preview_x_bor_uChrPtrC_byte(prm_label_call_x_int_val_idx_pageIndex_page,
        prm_label_call_bor_int_ptr_out_width_px,
        prm_label_call_bor_int_ptr_out_height_px,
        true);
}

int label_save(const wchar_t *prm_label_call_bor_wChr_ptrC_in_filePath_elem,
    int prm_label_call_x_int_val_in_imageFormat_x,
    int prm_label_call_x_int_val_idx_outputIndex_elem) {
    if((unsigned)prm_label_call_x_int_val_in_imageFormat_x > file_graphics_call_x_int_val_cnst_scalableVectorGraphic_x ||
        ext_output_call_get_fileFormat_x_x_int_x(wcsrchr(prm_label_call_bor_wChr_ptrC_in_filePath_elem, L'.')) !=
            prm_label_call_x_int_val_in_imageFormat_x)
        return -1;
    if(prm_label_call_x_int_val_in_imageFormat_x == file_graphics_call_x_int_val_cnst_portableDocumentFormat_x &&
        !int_job_call_calculate_stickerCount_x_x_size_elem(&int_label_call_x_job_val_res_job_x))
        return 0;
    if(prm_label_call_x_int_val_in_imageFormat_x==file_graphics_call_x_int_val_cnst_scalableVectorGraphic_x){
        if(int_label_call_x_job_val_res_job_x.fld_job_call_x_configuration_val_cfg_configuration_x
                    .fld_job_call_x_int_val_setting_labelMode_x == file_job_call_x_int_val_cnst_plateMode_x ||
            !label_text(prm_label_call_x_int_val_idx_outputIndex_elem))
            return 0;
    } else if((size_t)prm_label_call_x_int_val_idx_outputIndex_elem >=
              ext_graphics_call_calculate_pageCount_x_x_size_page(&int_label_call_x_job_val_res_job_x))
        return 0;
    return ext_output_call_write_image_x_x_bool_x(&int_label_call_x_job_val_res_job_x,
        prm_label_call_bor_wChr_ptrC_in_filePath_elem,
        prm_label_call_x_int_val_in_imageFormat_x,
        prm_label_call_x_int_val_idx_outputIndex_elem);
}

__declspec(dllexport) int label_device_sizes(void) {
    const file_job_call_x_recJob_val_als_job_x *job = &int_label_call_x_job_val_res_job_x;
    int sizes = 0;
    size_t start = job->fld_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x ==
                   file_job_call_x_int_val_cnst_deviceMode_x ? 0 : file_job_call_x_int_val_cnst_cornerCount_elem;
    for(size_t i=start; i<job->fld_job_call_x_size_val_cnt_codeCount_elem; ++i) {
        const file_job_call_x_recMatrixCode_val_als_matrixCode_x *code = job->fld_job_call_own_matrixCode_ptr_job_codeArray_elem+i;
        if(code->fld_job_call_own_char_ptr_encoding_codeText_byte) sizes |= code->clip ? 2 : 1;
    }
    return sizes;
}
