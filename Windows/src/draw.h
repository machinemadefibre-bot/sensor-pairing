#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include "job.h"
typedef struct {
    HDC fld_graphics_call_own_hdc_val_hdl_deviceContext_x;
    HBITMAP fld_graphics_call_own_hbitmap_val_hdl_bitmap_x;
    HGDIOBJ fld_graphics_call_bor_hgdiobj_val_hdl_previousObject_x;
    unsigned char *fld_graphics_call_bor_uChr_ptr_graphics_pixelBuffer_byte;
    int fld_graphics_call_x_int_val_size_width_px,fld_graphics_call_x_int_val_size_height_px;
    double fld_graphics_call_x_dbl_val_ratio_scale_pxPerMm, fld_graphics_call_x_dbl_val_graphics_horizontalCenter_mm,
        fld_graphics_call_x_dbl_val_graphics_verticalCenter_mm;
    FILE *fld_graphics_call_bor_file_ptr_hdl_vectorStream_x;
    bool fld_graphics_call_x_bool_val_flag_hasFailed_x;
    bool fld_graphics_call_x_bool_val_flag_hasTransparency_x;
} file_graphics_call_x_recPage_val_als_page_x;
size_t ext_graphics_call_calculate_pageCount_x_x_size_page(
    const file_job_call_x_recJob_val_als_job_x *prm_graphics_call_bor_job_ptrC_in_job_x);
bool ext_graphics_call_draw_page_x_x_bool_x(file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_out_page_x,
    const file_job_call_x_recJob_val_als_job_x *prm_graphics_call_bor_job_ptrC_in_job_x,
    size_t prm_graphics_call_x_size_val_idx_pageIndex_page,
    int prm_graphics_call_x_int_val_ratio_scale_pxPerMm,
    bool prm_graphics_call_x_bool_val_flag_shouldPrint_x);
bool ext_graphics_call_draw_preview_x_x_bool_x(file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_out_page_x,
    const file_job_call_x_recJob_val_als_job_x *prm_graphics_call_bor_job_ptrC_in_job_x,
    size_t prm_graphics_call_x_size_val_idx_pageIndex_page,
    bool prm_graphics_call_x_bool_val_flag_shouldDrawSticker_x);
bool ext_graphics_call_draw_stickerSheet_x_x_bool_x(HDC prm_graphics_call_bor_hdc_val_hdl_deviceContext_x,
    const file_job_call_x_recJob_val_als_job_x *prm_graphics_call_bor_job_ptrC_in_job_x,
    size_t prm_graphics_call_x_size_val_idx_pageIndex_page);
void ext_graphics_call_release_page_x_x_void_x(file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_io_page_x);
void ext_graphics_call_draw_vectorOverlay_x_x_void_x(
    file_graphics_call_x_recPage_val_als_page_x *prm_graphics_call_bor_page_ptr_io_page_x,
    const file_job_call_x_recJob_val_als_job_x *prm_graphics_call_bor_job_ptrC_in_job_x,
    size_t prm_graphics_call_x_size_val_idx_pageIndex_page,
    FILE *prm_graphics_call_bor_file_ptr_hdl_vectorStream_x);
enum {
    file_graphics_call_x_int_val_cnst_portableDocumentFormat_x,
    file_graphics_call_x_int_val_cnst_portableNetworkGraphic_x,
    file_graphics_call_x_int_val_cnst_scalableVectorGraphic_x
};
int ext_output_call_get_fileFormat_x_x_int_x(const wchar_t *prm_output_call_bor_wChr_ptrC_in_fileExtension_elem);
bool ext_output_call_write_image_x_x_bool_x(const file_job_call_x_recJob_val_als_job_x *prm_output_call_bor_job_ptrC_in_job_x,
    const wchar_t *prm_output_call_bor_wChr_ptrC_in_filePath_elem,
    int prm_output_call_x_int_val_in_imageFormat_x,
    size_t prm_output_call_x_size_val_idx_outputIndex_elem);
