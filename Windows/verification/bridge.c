/* Exercise the production C interface with resource faults isolated to this driver. */
#include "label.h"
#include "draw.h"
#include "wasm3.h"
#include <assert.h>
#include <stdlib.h>
#include <zlib.h>
static int allocationFailureIndex, zeroedAllocationFailureIndex, shouldFailCompression;
static int setupFailureStage;
IM3Environment __real_m3_NewEnvironment(void);
IM3Runtime __real_m3_NewRuntime(IM3Environment, uint32_t, void *);
M3Result __real_m3_LoadModule(IM3Runtime, IM3Module);
IM3Environment __wrap_m3_NewEnvironment(void) {
    return setupFailureStage == 1 ? NULL : __real_m3_NewEnvironment();
}
IM3Runtime __wrap_m3_NewRuntime(IM3Environment bor_environment, uint32_t stackSize_byte,
                                void *bor_userContext) {
    return setupFailureStage == 2 ? NULL
                                  : __real_m3_NewRuntime(bor_environment, stackSize_byte, bor_userContext);
}
M3Result __wrap_m3_LoadModule(IM3Runtime bor_runtime, IM3Module bor_module) {
    return setupFailureStage == 3 ? "test load failure" : __real_m3_LoadModule(bor_runtime, bor_module);
}
void *__real_malloc(size_t);
void *__real_calloc(size_t, size_t);
int __real_compress2(Bytef *, uLongf *, const Bytef *, uLong, int);
void *__wrap_malloc(size_t length_byte) {
    if (allocationFailureIndex && !--allocationFailureIndex)
        return NULL;
    return __real_malloc(length_byte);
}
void *__wrap_calloc(size_t elementCount, size_t elementSize_byte) {
    if (zeroedAllocationFailureIndex && !--zeroedAllocationFailureIndex)
        return NULL;
    return __real_calloc(elementCount, elementSize_byte);
}
int __wrap_compress2(Bytef *bor_destinationBuffer_byte, uLongf *bor_destinationLength_byte,
                     const Bytef *bor_sourceBuffer_byte, uLong sourceLength_byte, int compressionLevel) {
    return shouldFailCompression
               ? Z_MEM_ERROR
               : __real_compress2(bor_destinationBuffer_byte, bor_destinationLength_byte,
                                  bor_sourceBuffer_byte, sourceLength_byte, compressionLevel);
}
void test_validate_printReceipt(const job_printJob *bor_job);
int main(void) {
    for (setupFailureStage = 3; setupFailureStage; setupFailureStage--)
        assert(label_initialize_session() != 0);
    assert(!label_initialize_session());
    assert(label_get_slotCount_elem(job_fifteenPointSecondPass) == -3 &&
           label_get_slotCount_elem(job_eighteenPointSecondPass) == -6 &&
           label_get_slotCount_elem(job_twelvePointCombined) == 12);
    assert(!label_get_slotCount_elem(-1) && label_get_pageCapacity_elem() == 35);
    int width_px, height_px;
    char own_emptyManifest_byte[] = "", own_slotIdentifier_byte[] = "A";
    char own_dualManifest_byte[] = "YT|S1|123\t卡扣\n-\nYT|S2|234";
    assert(!label_create_job_bor_elem(job_plateMode, job_frontLayout, 0, 0, 0, own_dualManifest_byte));
    assert(label_get_deviceSizeMask() == 3 && label_get_stickerCount_elem() == 2 &&
           !strcmp(label_get_codeText_bor_byte(0), "MFTL"));
    assert(label_get_preview_bor_byte(0, &width_px, &height_px));
    assert(width_px == 1380 && height_px == 1536);
    assert(label_get_symbolWidth_mm(2, &width_px, &height_px) == 20 && width_px == 3 && height_px == 26);
    assert(!label_create_cabinetJob_bor_elem(job_markerMode, 0, 0, 0, 0, own_emptyManifest_byte, "柜:A"));
    assert(!strcmp(label_get_codeText_bor_byte(0), "V3:TL:5:柜:A") &&
           !strcmp(label_get_codeText_bor_byte(3), "V3:BL:5:柜:A"));
    assert(!label_create_job_bor_elem(job_plateMode, job_fifteenPointSecondPass, 0, 1, 0,
                                      own_slotIdentifier_byte));
    assert(!label_get_codeText_bor_byte(4) && !strcmp(label_get_codeText_bor_byte(5), "YT|S2|A"));
    assert(label_get_preview_bor_byte(0, &width_px, &height_px) && width_px == 1290 && height_px == 1536);
    assert(label_get_stickerCount_elem() == 13 &&
           label_get_stickerPreview_bor_byte(0, &width_px, &height_px) && width_px == 1470 &&
           height_px == 2079);
    char own_trayManifest_byte[] = "GW\nA\n-\nB";
    assert(
        !label_create_job_bor_elem(job_plateMode, job_twelvePointCombined, 0, 1, 0, own_trayManifest_byte));
    assert(label_get_stickerCount_elem() == 17 &&
           label_get_stickerPreview_bor_byte(0, &width_px, &height_px) && width_px == 1470 &&
           height_px == 2079);
    assert(label_write_image(L"build/bridge-plate.pdf", graphics_portableDocumentFormat, 0));
    assert(!label_create_job_bor_elem(job_plateMode, job_threePointCable, 0, 0, 0, own_emptyManifest_byte));
    assert(label_get_stickerCount_elem() == 11 &&
           label_write_image(L"build/bridge-empty.pdf", graphics_portableDocumentFormat, 0));
    assert(!label_write_image(L"bad.svg", graphics_scalableVectorGraphic, 0));
    assert(label_create_job_bor_elem(job_deviceMode, 0, 0, 0, 0, own_emptyManifest_byte) &&
           !label_get_codeCount_elem());
    assert(!label_get_stickerCount_elem() &&
           !label_write_image(L"empty.pdf", graphics_portableDocumentFormat, 0));
    assert(!label_get_preview_bor_byte(0, &width_px, &height_px) && !width_px && !height_px &&
           !label_get_pageCount_page());
    assert(label_create_job_bor_elem(job_deviceMode, 0, -1, 0, 0, own_slotIdentifier_byte) &&
           label_create_job_bor_elem(job_plateMode, -1, 0, 0, 0, own_slotIdentifier_byte));
    assert(label_create_job_bor_elem(-1, 0, 0, 0, 0, own_slotIdentifier_byte) &&
           label_create_job_bor_elem(job_markerMode, 0, 0, 0, 0, NULL));
    char own_rawManifest_byte[] = "YT|raw\noriginal";
    assert(!label_create_job_bor_elem(job_deviceMode, 0, 5, 0, 0, own_rawManifest_byte) &&
           label_get_stickerCount_elem() == 2);
    assert(label_get_stickerPreview_bor_byte(0, &width_px, &height_px) && width_px > height_px);
    char own_multiplePageManifest_byte[2 * (job_labelCountPerPage_elem + 1) + 1];
    for (int codeIndex = 0; codeIndex < job_labelCountPerPage_elem + 1; codeIndex++)
        memcpy(own_multiplePageManifest_byte + 2 * codeIndex, "A\n", 2);
    own_multiplePageManifest_byte[sizeof own_multiplePageManifest_byte - 1] = 0;
    assert(!label_create_job_bor_elem(job_deviceMode, 0, 0, 0, 1, own_multiplePageManifest_byte));
    assert(label_get_pageCount_page() == 2 && label_get_codeCount_elem() == 36 &&
           !label_get_codeText_bor_byte(-1));
    assert(label_get_preview_bor_byte(0, &width_px, &height_px) && width_px < height_px);
    const unsigned char *bor_pixelBuffer_byte = label_get_preview_bor_byte(1, &width_px, &height_px);
    assert(bor_pixelBuffer_byte && width_px == 1560 && height_px == width_px &&
           bor_pixelBuffer_byte[3] == 255);
    assert(!label_write_image(L"bad.svg", graphics_scalableVectorGraphic, 36) &&
           !label_write_image(L"bad.png", graphics_portableNetworkGraphic, 2));
    assert(label_write_image(L"bad.svg", graphics_portableDocumentFormat, 0) == -1 &&
           label_write_image(L"bad.svg", -1, 0) == -1);
    assert(label_write_image(L"build/bridge-last.svg", graphics_scalableVectorGraphic, 35) == 1);
    zeroedAllocationFailureIndex = 1;
    assert(label_create_job_bor_elem(job_markerMode, 0, 0, 0, 0, own_emptyManifest_byte));
    allocationFailureIndex = 1;
    assert(label_create_job_bor_elem(job_markerMode, 0, 0, 0, 0, own_emptyManifest_byte));
    assert(!label_create_job_bor_elem(job_markerMode, 0, 0, 0, 0, own_emptyManifest_byte));
    assert(label_get_preview_bor_byte(0, &width_px, &height_px) && width_px == 1470 && height_px == 2079);
    assert(label_get_stickerCount_elem() == 23);
    int margin_mm, cutSize_mm;
    assert(label_get_symbolWidth_mm(0, &margin_mm, &cutSize_mm) == 10 && margin_mm == 2 && cutSize_mm == 14);
    assert(label_get_symbolWidth_mm(1, &margin_mm, &cutSize_mm) == 18 && margin_mm == 4 && cutSize_mm == 26);
    job_printJob markerJob;
    assert(!job_create_printJob_bor_elem(&markerJob, (job_configuration){.labelMode = job_markerMode},
                                         own_emptyManifest_byte));
    HDC own_deviceContext = CreateCompatibleDC(NULL);
    HBITMAP own_bitmap = CreateBitmap(1500, 2100, 1, 1, NULL);
    HGDIOBJ bor_previousBitmap = SelectObject(own_deviceContext, own_bitmap);
    assert(!graphics_render_stickerSheet(NULL, &markerJob, 0) &&
           graphics_render_stickerSheet(own_deviceContext, &markerJob, 0));
    SelectObject(own_deviceContext, bor_previousBitmap);
    DeleteObject(own_bitmap);
    DeleteDC(own_deviceContext);
    test_validate_printReceipt(&markerJob);
    job_release_printJob(&markerJob);
    FILE *own_outputFile = fopen("build/bridge-keep.pdf", "wb");
    assert(own_outputFile);
    fputs("keep", own_outputFile);
    assert(!fclose(own_outputFile));
    for (int faultIndex = 1; faultIndex <= 5; faultIndex++) {
        zeroedAllocationFailureIndex = faultIndex <= 2 ? faultIndex : 0;
        allocationFailureIndex = faultIndex >= 3 && faultIndex <= 4 ? faultIndex - 2 : 0;
        shouldFailCompression = faultIndex == 5;
        assert(!label_write_image(L"build/bridge-keep.pdf", graphics_portableDocumentFormat, 0));
        assert(!zeroedAllocationFailureIndex && !allocationFailureIndex);
    }
    assert(!label_write_image(L"build/bridge-keep.png", graphics_portableNetworkGraphic, 0));
    shouldFailCompression = 0;
    char *own_storedContent_byte = label_read_manifest_give_byte(L"build/bridge-keep.pdf");
    assert(own_storedContent_byte && !strcmp(own_storedContent_byte, "keep"));
    label_free_text(own_storedContent_byte);
    label_deinitialize_session();
    label_deinitialize_session();
    puts("Bridge OK");
    return 0;
}
