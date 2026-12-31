#pragma once
#include <stddef.h>

/* Single-threaded. Run a standalone command or one session between initialization and deinitialization. */
__declspec(dllexport) int label_process_command(void);
__declspec(dllexport) int label_initialize_session(void);
__declspec(dllexport) void label_deinitialize_session(void);
__declspec(dllexport) char *label_read_manifest_give_byte(const wchar_t *bor_filePath_elem);
__declspec(dllexport) void label_free_text(char *take_codeText_byte);

/* Job creation consumes a mutable NUL-terminated UTF-8 buffer, retaining no pointer to it.
 * On failure returns a static message. Negative slots denote a second tray. */
__declspec(dllexport) const wchar_t *label_create_job_bor_elem(int labelMode, int templateIndex,
                                                               int deviceTypeIndex, int hasCollector,
                                                               int hasEnhancedCorrection,
                                                               char *bor_manifestText_byte);
__declspec(dllexport) const wchar_t *label_create_cabinetJob_bor_elem(int labelMode, int templateIndex,
                                                                      int deviceTypeIndex, int hasCollector,
                                                                      int hasEnhancedCorrection,
                                                                      char *bor_manifestText_byte,
                                                                      const char *bor_cabinetModel_byte);
__declspec(dllexport) const wchar_t *label_create_payloadJob_bor_elem(
    int labelMode, int templateIndex, int deviceTypeIndex, int hasCollector, int hasEnhancedCorrection,
    char *bor_manifestText_byte, const char *bor_cabinetModel_byte, const char *bor_extraPayload_byte,
    int isTabular);
__declspec(dllexport) int label_get_slotCount_elem(int templateIndex);
__declspec(dllexport) int label_get_codeCount_elem(void);
__declspec(dllexport) int label_get_deviceSizeMask(void);
__declspec(dllexport) int label_get_symbolWidth_mm(int anchorMode, int *bor_margin_mm, int *bor_cutSize_mm);
__declspec(dllexport) int label_get_stickerCount_elem(void);
__declspec(dllexport) int label_get_pageCount_page(void);
__declspec(dllexport) int label_get_pageCapacity_elem(void);

/* Borrowed until the next job or session teardown. A new preview also replaces the previous BGRA. */
__declspec(dllexport) const char *label_get_codeText_bor_byte(int codeIndex);
__declspec(dllexport) const unsigned char *label_get_preview_bor_byte(int pageIndex_page, int *bor_width_px, int *bor_height_px);
__declspec(dllexport) const unsigned char *label_get_stickerPreview_bor_byte(int pageIndex_page, int *bor_width_px,
                                                     int *bor_height_px);
__declspec(dllexport) int label_write_image(const wchar_t *bor_filePath_elem, int imageFormat,
                                            int outputIndex);

__declspec(dllexport) int label_write_manifest(const wchar_t *bor_filePath_elem,
                                               const char *bor_manifestText_byte);
