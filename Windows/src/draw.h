#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include "job.h"
typedef struct {
    HDC own_deviceContext;
    HBITMAP own_bitmap;
    HGDIOBJ bor_previousObject;
    unsigned char *bor_pixelBuffer_byte;
    int width_px, height_px;
    double scale_pxPerMm, horizontalCenter_mm, verticalCenter_mm;
    FILE *bor_vectorStream;
    bool hasFailed;
    bool hasTransparency;
} graphics_page;
size_t graphics_calculate_pageCount_page(const job_printJob *bor_job);
bool graphics_render_page(graphics_page *bor_page, const job_printJob *bor_job, size_t pageIndex_page,
                          int scale_pxPerMm, bool shouldPrint);
bool graphics_render_preview(graphics_page *bor_page, const job_printJob *bor_job, size_t pageIndex_page,
                             bool shouldDrawSticker);
bool graphics_render_stickerSheet(HDC bor_deviceContext, const job_printJob *bor_job, size_t pageIndex_page);
void graphics_release_page(graphics_page *bor_page);
void graphics_render_vectorOverlay(graphics_page *bor_page, const job_printJob *bor_job,
                                   size_t pageIndex_page, FILE *bor_vectorStream);
enum { graphics_portableDocumentFormat, graphics_portableNetworkGraphic, graphics_scalableVectorGraphic };
int output_get_fileFormat(const wchar_t *bor_fileExtension_elem);
bool output_write_image(const job_printJob *bor_job, const wchar_t *bor_filePath_elem, int imageFormat,
                        size_t outputIndex);
