#include "label.h"
#include "draw.h"
#include <stdlib.h>

static job_printJob activeJob;
static graphics_page previewPage;

void label_deinitialize_session(void) {
    graphics_release_page(&previewPage);
    job_release_printJob(&activeJob);
    encoding_deinitialize_encoder();
}

int label_initialize_session(void) {
    label_deinitialize_session();
    int resultCode = encoding_initialize_encoder();
    if (!resultCode)
        return 0;
    encoding_deinitialize_encoder();
    return resultCode + 10;
}

void label_free_text(char *take_codeText_byte) {
    free(take_codeText_byte);
}
int label_get_slotCount_elem(int templateIndex) {
    if ((unsigned)templateIndex >= job_layoutCount_elem)
        return 0;
    return job_is_secondPass(templateIndex) ? -job_templateSlotCount[templateIndex]
                                            : job_templateSlotCount[templateIndex];
}

const wchar_t *label_create_job_bor_elem(int labelMode, int templateIndex, int deviceTypeIndex,
                                         int hasCollector, int hasEnhancedCorrection,
                                         char *bor_manifestText_byte) {
    return label_create_cabinetJob_bor_elem(labelMode, templateIndex, deviceTypeIndex, hasCollector,
                                            hasEnhancedCorrection, bor_manifestText_byte, NULL);
}

const wchar_t *label_create_cabinetJob_bor_elem(int labelMode, int templateIndex, int deviceTypeIndex,
                                                int hasCollector, int hasEnhancedCorrection,
                                                char *bor_manifestText_byte,
                                                const char *bor_cabinetModel_byte) {
    return label_create_payloadJob_bor_elem(labelMode, templateIndex, deviceTypeIndex, hasCollector,
                                            hasEnhancedCorrection, bor_manifestText_byte,
                                            bor_cabinetModel_byte, NULL, false);
}

const wchar_t *label_create_payloadJob_bor_elem(int labelMode, int templateIndex, int deviceTypeIndex,
                                                int hasCollector, int hasEnhancedCorrection,
                                                char *bor_manifestText_byte,
                                                const char *bor_cabinetModel_byte,
                                                const char *bor_extraPayload_byte, int isTabular) {
    graphics_release_page(&previewPage);
    job_release_printJob(&activeJob);
    if (!bor_manifestText_byte || (unsigned)labelMode > job_markerMode ||
        (labelMode == job_plateMode && (unsigned)templateIndex >= job_layoutCount_elem) ||
        (labelMode == job_deviceMode && (unsigned)deviceTypeIndex >= 6))
        return L"请检查制码参数";
    job_configuration configuration = {labelMode,
                                       templateIndex,
                                       deviceTypeIndex,
                                       hasCollector && !job_is_secondPass(templateIndex),
                                       hasEnhancedCorrection,
                                       bor_cabinetModel_byte,
                                       bor_extraPayload_byte,
                                       isTabular != 0};
    const wchar_t *bor_errorMessage_elem =
        job_create_printJob_bor_elem(&activeJob, configuration, bor_manifestText_byte);
    if (bor_errorMessage_elem)
        job_release_printJob(&activeJob);
    return bor_errorMessage_elem;
}

int label_get_codeCount_elem(void) {
    return (int)activeJob.codeCount;
}
int label_get_symbolWidth_mm(int anchorMode, int *bor_margin_mm, int *bor_cutSize_mm) {
    job_labelSize labelSize = anchorMode == 2 ? (job_labelSize){20, 3} : job_get_labelSize(anchorMode != 0);
    *bor_margin_mm = labelSize.margin_mm;
    *bor_cutSize_mm = job_calculate_cutSize_mm(labelSize);
    return labelSize.symbolSide_mm;
}
int label_get_stickerCount_elem(void) {
    return (int)job_calculate_stickerCount_elem(&activeJob);
}
int label_get_pageCount_page(void) {
    return (int)graphics_calculate_pageCount_page(&activeJob);
}
int label_get_pageCapacity_elem(void) {
    return job_labelCountPerPage_elem;
}

const char *label_get_codeText_bor_byte(int codeIndex) {
    return (size_t)codeIndex < activeJob.codeCount ? activeJob.own_codeArray_elem[codeIndex].own_codeText_byte
                                                   : NULL;
}

static const unsigned char *get_preview_bor_byte(int pageIndex_page, int *bor_width_px, int *bor_height_px,
                                                 bool shouldDrawSticker) {
    graphics_release_page(&previewPage);
    *bor_width_px = *bor_height_px = 0;
    if ((size_t)pageIndex_page >= graphics_calculate_pageCount_page(&activeJob) ||
        !graphics_render_preview(&previewPage, &activeJob, pageIndex_page, shouldDrawSticker))
        return NULL;
    *bor_width_px = previewPage.width_px;
    *bor_height_px = previewPage.height_px;
    return previewPage.bor_pixelBuffer_byte;
}

const unsigned char *label_get_preview_bor_byte(int pageIndex_page, int *bor_width_px, int *bor_height_px) {
    return get_preview_bor_byte(pageIndex_page, bor_width_px, bor_height_px, false);
}
const unsigned char *label_get_stickerPreview_bor_byte(int pageIndex_page, int *bor_width_px,
                                                       int *bor_height_px) {
    return get_preview_bor_byte(pageIndex_page, bor_width_px, bor_height_px, true);
}

int label_write_image(const wchar_t *bor_filePath_elem, int imageFormat, int outputIndex) {
    if ((unsigned)imageFormat > graphics_scalableVectorGraphic ||
        output_get_fileFormat(wcsrchr(bor_filePath_elem, L'.')) != imageFormat)
        return -1;
    if (imageFormat == graphics_portableDocumentFormat && !job_calculate_stickerCount_elem(&activeJob))
        return 0;
    if (imageFormat == graphics_scalableVectorGraphic) {
        if (activeJob.configuration.labelMode == job_plateMode || !label_get_codeText_bor_byte(outputIndex))
            return 0;
    } else if ((size_t)outputIndex >= graphics_calculate_pageCount_page(&activeJob))
        return 0;
    return output_write_image(&activeJob, bor_filePath_elem, imageFormat, outputIndex);
}

int label_get_deviceSizeMask(void) {
    const job_printJob *bor_job = &activeJob;
    int deviceSizeMask = 0;
    size_t firstCodeIndex_elem =
        bor_job->configuration.labelMode == job_deviceMode ? 0 : job_cornerCount_elem;
    for (size_t codeIndex_elem = firstCodeIndex_elem; codeIndex_elem < bor_job->codeCount; ++codeIndex_elem) {
        const job_matrixCode *bor_code = bor_job->own_codeArray_elem + codeIndex_elem;
        if (bor_code->own_codeText_byte)
            deviceSizeMask |= bor_code->isClip ? 2 : 1;
    }
    return deviceSizeMask;
}
