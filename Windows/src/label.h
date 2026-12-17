#pragma once
#include <stddef.h>

/* Single-threaded. Run a standalone command or a start/build/.../end session. */
__declspec(dllexport) int label_command(void);
__declspec(dllexport) int label_start(void);
__declspec(dllexport) void label_end(void);
__declspec(dllexport) char *label_read(const wchar_t *path);
__declspec(dllexport) void label_free(char *text);

/* Build consumes a mutable NUL-terminated UTF-8 buffer, retaining no pointer to it.
 * On failure returns a static message. Negative slots denote a second tray. */
__declspec(dllexport) const wchar_t *label_build(int mode,int pattern,int type,int gw,int quality,char *utf8);
__declspec(dllexport) const wchar_t *label_build_cabinet(int mode,int pattern,int type,int gw,int quality,char *utf8,const char *parameter_label_callerThread_borrowed_char_ptrConst_input_cabinet_x);
__declspec(dllexport) const wchar_t *label_build_payload(int mode,int pattern,int type,int gw,int quality,char *utf8,const char *parameter_label_callerThread_borrowed_char_ptrConst_input_cabinet_x,const char *parameter_label_callerThread_borrowed_char_ptrConst_input_payload_x);
__declspec(dllexport) int label_slots(int pattern);
__declspec(dllexport) int label_count(void);
__declspec(dllexport) int label_dimensions(int anchor,int *margin,int *cut);
__declspec(dllexport) int label_sticker_count(void);
__declspec(dllexport) int label_pages(void);
__declspec(dllexport) int label_page_size(void);

/* Borrowed until next build/end. A new preview also replaces the previous BGRA. */
__declspec(dllexport) const char *label_text(int index);
__declspec(dllexport) const unsigned char *label_preview(int page,int *width,int *height);
__declspec(dllexport) const unsigned char *label_stickers(int page,int *width,int *height);
__declspec(dllexport) int label_save(const wchar_t *path,int format,int index);

__declspec(dllexport) int label_save_list(const wchar_t *parameter_output_callerThread_borrowed_wcharT_ptrConst_input_path_x,const char *parameter_output_callerThread_borrowed_char_ptrConst_input_list_x);
