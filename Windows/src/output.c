#include "label.h"
#include "draw.h"
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include <fcntl.h>
extern unsigned char *rasterImage_compress_pixelBuffer_give_byte(const graphics_page *, bool,
                                                                 unsigned long *);
extern bool graphics_write_rasterImage(FILE *, const job_printJob *, size_t);

static void write_documentObject(FILE *bor_outputFile, int64_t *bor_objectOffsetTable_byte,
                                 size_t objectIndex) {
    bor_objectOffsetTable_byte[objectIndex] = _ftelli64(bor_outputFile);
    fprintf(bor_outputFile, "%zu 0 obj\n", objectIndex);
}
static bool write_documentPage(FILE *bor_outputFile, int64_t *bor_objectOffsetTable_byte,
                               const job_printJob *bor_job, size_t pageIndex_page) {
    graphics_page page;
    /* The backdrop and annotations are rasterized. All QR modules remain vectors. */
    if (!graphics_render_page(&page, bor_job, pageIndex_page, 8, true))
        return false;
    unsigned long compressedLength_byte;
    unsigned char *own_compressedData_byte =
        rasterImage_compress_pixelBuffer_give_byte(&page, false, &compressedLength_byte);
    if (!own_compressedData_byte) {
        graphics_release_page(&page);
        return false;
    }
    double width_mm = page.width_px / page.scale_pxPerMm, height_mm = page.height_px / page.scale_pxPerMm,
           conversionRatio_pointPerMm = 72 / 25.4;
    size_t firstObjectIndex = 4 + 4 * pageIndex_page;
    write_documentObject(bor_outputFile, bor_objectOffsetTable_byte, firstObjectIndex);
    fprintf(bor_outputFile,
            "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 %.6f %.6f] "
            "/Resources << /XObject << /Bg %zu 0 R >> >> /Contents %zu 0 R >>\nendobj\n",
            width_mm * conversionRatio_pointPerMm, height_mm * conversionRatio_pointPerMm,
            firstObjectIndex + 1, firstObjectIndex + 2);
    write_documentObject(bor_outputFile, bor_objectOffsetTable_byte, firstObjectIndex + 1);
    fprintf(bor_outputFile,
            "<< /Type /XObject /Subtype /Image /Width %d /Height %d /ColorSpace /DeviceRGB "
            "/BitsPerComponent 8 /Filter /FlateDecode /Length %lu >>\nstream\n",
            page.width_px, page.height_px, compressedLength_byte);
    fwrite(own_compressedData_byte, 1, compressedLength_byte, bor_outputFile);
    free(own_compressedData_byte);
    fputs("\nendstream\nendobj\n", bor_outputFile);
    write_documentObject(bor_outputFile, bor_objectOffsetTable_byte, firstObjectIndex + 2);
    fprintf(bor_outputFile, "<< /Length %zu 0 R >>\nstream\n", firstObjectIndex + 3);
    int64_t startOffset_byte = _ftelli64(bor_outputFile);
    fprintf(bor_outputFile,
            "q %.6f 0 0 %.6f 0 0 cm /Bg Do Q\n"
            "q %.9f 0 0 %.9f 0 %.6f cm 0 g\n",
            width_mm * conversionRatio_pointPerMm, height_mm * conversionRatio_pointPerMm,
            conversionRatio_pointPerMm, -conversionRatio_pointPerMm, height_mm * conversionRatio_pointPerMm);
    graphics_render_vectorOverlay(&page, bor_job, pageIndex_page, bor_outputFile);
    graphics_release_page(&page);
    fputs("Q\n", bor_outputFile);
    int64_t streamLength_byte = _ftelli64(bor_outputFile) - startOffset_byte;
    fputs("\nendstream\nendobj\n", bor_outputFile);
    write_documentObject(bor_outputFile, bor_objectOffsetTable_byte, firstObjectIndex + 3);
    fprintf(bor_outputFile, "%lld\nendobj\n", (long long)streamLength_byte);
    return !ferror(bor_outputFile);
}

static bool write_portableDocument(FILE *bor_outputFile, const job_printJob *bor_job) {
    size_t pageCount_page = graphics_calculate_pageCount_page(bor_job), objectCount = 4 + 4 * pageCount_page;
    int64_t *own_objectOffsetTable_byte = calloc(objectCount, sizeof(*own_objectOffsetTable_byte));
    if (!own_objectOffsetTable_byte)
        return false;
    fputs("%PDF-1.5\n%\xe2\xe3\xcf\xd3\n", bor_outputFile);
    write_documentObject(bor_outputFile, own_objectOffsetTable_byte, 1);
    fputs("<< /Type /Catalog /Pages 2 0 R /ViewerPreferences << /PrintScaling /None >> >>\nendobj\n",
          bor_outputFile);
    write_documentObject(bor_outputFile, own_objectOffsetTable_byte, 2);
    fprintf(bor_outputFile, "<< /Type /Pages /Count %zu /Kids [", pageCount_page);
    for (size_t pageIndex_page = 0; pageIndex_page < pageCount_page; pageIndex_page++)
        fprintf(bor_outputFile, "%zu 0 R ", 4 + 4 * pageIndex_page);
    fputs("] >>\nendobj\n", bor_outputFile);
    write_documentObject(bor_outputFile, own_objectOffsetTable_byte, 3);
    fputs("<< /Author (KevinHo) >>\nendobj\n", bor_outputFile);
    for (size_t pageIndex_page = 0; pageIndex_page < pageCount_page; pageIndex_page++)
        if (!write_documentPage(bor_outputFile, own_objectOffsetTable_byte, bor_job, pageIndex_page)) {
            free(own_objectOffsetTable_byte);
            return false;
        }
    int64_t crossReferenceOffset_byte = _ftelli64(bor_outputFile);
    fprintf(bor_outputFile, "xref\n0 %zu\n0000000000 65535 f \n", objectCount);
    for (size_t objectIndex = 1; objectIndex < objectCount; objectIndex++)
        fprintf(bor_outputFile, "%010lld 00000 n \n", (long long)own_objectOffsetTable_byte[objectIndex]);
    free(own_objectOffsetTable_byte);
    fprintf(bor_outputFile, "trailer\n<< /Root 1 0 R /Info 3 0 R /Size %zu >>\nstartxref\n%lld\n%%%%EOF\n",
            objectCount, (long long)crossReferenceOffset_byte);
    return !ferror(bor_outputFile);
}

extern bool graphics_write_vectorImage(FILE *, const job_printJob *, size_t);
int output_get_fileFormat(const wchar_t *bor_fileExtension_elem) {
    if (bor_fileExtension_elem) {
        if (!_wcsicmp(bor_fileExtension_elem, L".pdf"))
            return graphics_portableDocumentFormat;
        if (!_wcsicmp(bor_fileExtension_elem, L".png"))
            return graphics_portableNetworkGraphic;
        if (!_wcsicmp(bor_fileExtension_elem, L".svg"))
            return graphics_scalableVectorGraphic;
    }
    return -1;
}
static bool write_output(const job_printJob *bor_job, const wchar_t *bor_filePath_elem, int imageFormat,
                         size_t outputIndex, const char *bor_manifestText_byte) {
    size_t pathCapacity_elem = wcslen(bor_filePath_elem) + 50;
    wchar_t *own_temporaryPath_elem = calloc(pathCapacity_elem, sizeof(*own_temporaryPath_elem));
    if (!own_temporaryPath_elem)
        return false;
    swprintf(own_temporaryPath_elem, pathCapacity_elem, L"%ls.%lu.%llu.part", bor_filePath_elem,
             GetCurrentProcessId(), GetTickCount64());
    HANDLE own_fileHandle =
        CreateFileW(own_temporaryPath_elem, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
    if (own_fileHandle == INVALID_HANDLE_VALUE) {
        free(own_temporaryPath_elem);
        return false;
    }
    int fileDescriptor = _open_osfhandle((intptr_t)own_fileHandle, _O_WRONLY | _O_BINARY);
    FILE *own_outputFile = fileDescriptor >= 0 ? _fdopen(fileDescriptor, "wb") : NULL;
    bool isSuccessful = false;
    if (own_outputFile) {
        isSuccessful = bor_manifestText_byte ? fputs(bor_manifestText_byte, own_outputFile) >= 0
                       : imageFormat == graphics_portableDocumentFormat
                           ? write_portableDocument(own_outputFile, bor_job)
                       : imageFormat == graphics_scalableVectorGraphic
                           ? graphics_write_vectorImage(own_outputFile, bor_job, outputIndex)
                           : graphics_write_rasterImage(own_outputFile, bor_job, outputIndex);
        if (fclose(own_outputFile))
            isSuccessful = false;
        if (isSuccessful)
            isSuccessful = MoveFileExW(own_temporaryPath_elem, bor_filePath_elem,
                                       MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
    } else if (fileDescriptor >= 0)
        _close(fileDescriptor);
    else
        CloseHandle(own_fileHandle);
    if (!isSuccessful)
        DeleteFileW(own_temporaryPath_elem);
    free(own_temporaryPath_elem);
    return isSuccessful;
}

bool output_write_image(const job_printJob *bor_job, const wchar_t *bor_filePath_elem, int imageFormat,
                        size_t outputIndex) {
    return write_output(bor_job, bor_filePath_elem, imageFormat, outputIndex, NULL);
}
int label_write_manifest(const wchar_t *bor_filePath_elem, const char *bor_manifestText_byte) {
    return bor_filePath_elem && bor_manifestText_byte &&
           write_output(NULL, bor_filePath_elem, 0, 0, bor_manifestText_byte);
}
