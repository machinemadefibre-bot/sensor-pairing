#pragma once
#include <stddef.h>

/* Single-threaded. Run a standalone command or a start/build/.../end session. */
__declspec(dllexport) int label_command(void);
__declspec(dllexport) int label_start(void);
__declspec(dllexport) void label_end(void);
__declspec(dllexport) char *label_read(const wchar_t *prm_commandLine_call_bor_wChr_ptrC_in_filePath_elem);
__declspec(dllexport) void label_free(char *prm_label_call_take_char_ptr_in_codeText_byte);

/* Build consumes a mutable NUL-terminated UTF-8 buffer, retaining no pointer to it.
 * On failure returns a static message. Negative slots denote a second tray. */
__declspec(dllexport) const wchar_t *label_build(int prm_label_call_x_int_val_in_labelMode_x,
    int prm_label_call_x_int_val_idx_templateIndex_elem,
    int prm_label_call_x_int_val_idx_deviceTypeIndex_elem,
    int prm_label_call_x_int_val_flag_hasCollector_x,
    int prm_label_call_x_int_val_flag_hasEnhancedCorrection_x,
    char *prm_label_call_bor_char_ptr_io_manifestText_byte);
__declspec(dllexport) const wchar_t *label_build_cabinet(int prm_label_call_x_int_val_in_labelMode_x,
    int prm_label_call_x_int_val_idx_templateIndex_elem,
    int prm_label_call_x_int_val_idx_deviceTypeIndex_elem,
    int prm_label_call_x_int_val_flag_hasCollector_x,
    int prm_label_call_x_int_val_flag_hasEnhancedCorrection_x,
    char *prm_label_call_bor_char_ptr_io_manifestText_byte,
    const char *prm_label_call_bor_char_ptrC_in_cabinetModel_byte);
__declspec(dllexport) const wchar_t *label_build_payload(int prm_label_call_x_int_val_in_labelMode_x,
    int prm_label_call_x_int_val_idx_templateIndex_elem,
    int prm_label_call_x_int_val_idx_deviceTypeIndex_elem,
    int prm_label_call_x_int_val_flag_hasCollector_x,
    int prm_label_call_x_int_val_flag_hasEnhancedCorrection_x,
    char *prm_label_call_bor_char_ptr_io_manifestText_byte,
    const char *prm_label_call_bor_char_ptrC_in_cabinetModel_byte,
    const char *prm_label_call_bor_char_ptrC_in_extraPayload_byte);
__declspec(dllexport) int label_slots(int prm_label_call_x_int_val_idx_templateIndex_elem);
__declspec(dllexport) int label_count(void);
__declspec(dllexport) int label_dimensions(int prm_label_call_x_int_val_in_anchorMode_x,
    int *prm_label_call_bor_int_ptr_out_margin_mm,
    int *prm_label_call_bor_int_ptr_out_cutSize_mm);
__declspec(dllexport) int label_sticker_count(void);
__declspec(dllexport) int label_pages(void);
__declspec(dllexport) int label_page_size(void);

/* Borrowed until next build/end. A new preview also replaces the previous BGRA. */
__declspec(dllexport) const char *label_text(int prm_label_call_x_int_val_idx_codeIndex_elem);
__declspec(dllexport) const unsigned char *label_preview(int prm_label_call_x_int_val_idx_pageIndex_page,
    int *prm_label_call_bor_int_ptr_out_width_px,
    int *prm_label_call_bor_int_ptr_out_height_px);
__declspec(dllexport) const unsigned char *label_stickers(int prm_label_call_x_int_val_idx_pageIndex_page,
    int *prm_label_call_bor_int_ptr_out_width_px,
    int *prm_label_call_bor_int_ptr_out_height_px);
__declspec(dllexport) int label_save(const wchar_t *prm_label_call_bor_wChr_ptrC_in_filePath_elem,
    int prm_label_call_x_int_val_in_imageFormat_x,
    int prm_label_call_x_int_val_idx_outputIndex_elem);

__declspec(dllexport) int label_save_list(
    const wchar_t *prm_output_call_bor_wChr_ptrC_in_filePath_elem, const char *prm_output_call_bor_char_ptrC_in_manifestText_byte);
