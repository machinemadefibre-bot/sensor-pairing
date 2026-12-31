#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "qrcodegen.h"

enum { job_plateMode, job_deviceMode, job_markerMode };
enum {
    job_threePointCable,
    job_threePointBusbar,
    job_sixPoint,
    job_ninePoint,
    job_twelvePointContact,
    job_twelvePointCombined,
    job_fifteenPointSecondPass,
    job_eighteenPointSecondPass,
    job_customLayout,
    job_frontLayout,
    job_backLayout,
    job_layoutCount_elem
};
static inline bool job_is_dualFace(int templateIndex) {
    return templateIndex == job_frontLayout || templateIndex == job_backLayout;
}
static inline int job_get_trayWidth_mm(int templateIndex) {
    return job_is_dualFace(templateIndex) ? 460 : 430;
}
enum { job_maximumCodeLength_byte = qrcodegen_BUFFER_LEN_MAX };
enum {
    job_sheetColumnCount_col = 5,
    job_sheetRowCount_row = 7,
    job_labelCountPerPage_elem = job_sheetColumnCount_col * job_sheetRowCount_row
};
enum {
    job_cornerCount_elem = 4,
    job_collectorIndex_elem = job_cornerCount_elem,
    job_firstSensorIndex_elem = job_collectorIndex_elem + 1,
    job_phaseCount_elem = 3,
    job_trayRowCount_row = 4,
    job_trayCodeCount_elem = job_firstSensorIndex_elem + job_phaseCount_elem * job_trayRowCount_row
};
typedef struct {
    int horizontalCenter_mm, verticalCenter_mm;
} job_labelCenter;
typedef struct {
    double symbolSide_mm;
    double margin_mm;
} job_labelSize;
static inline job_labelSize job_get_labelSize(bool isAnchor) {
    return isAnchor ? (job_labelSize){18, 4} : (job_labelSize){10, 2};
}
static inline double job_calculate_captionHeight_mm(const char *bor_cabinetCaption_byte) {
    double textWidth_em = 0;
    for (; *bor_cabinetCaption_byte; bor_cabinetCaption_byte++) {
        unsigned char character_byte = (unsigned char)*bor_cabinetCaption_byte;
        if (character_byte < 128)
            textWidth_em += .72;
        else if (character_byte >= 192)
            textWidth_em += 1;
    }
    return textWidth_em <= 10 ? 2.05 : textWidth_em > 17 ? 1.25 : 21 / textWidth_em;
}
static inline double job_calculate_cutSize_mm(job_labelSize labelSize) {
    return labelSize.symbolSide_mm + 2 * labelSize.margin_mm;
}
static inline job_labelCenter job_calculate_plateCenter(int codeIndex, bool hasCollector) {
    if (codeIndex == job_collectorIndex_elem)
        return (job_labelCenter){91, 21};
    int sensorIndex = codeIndex - job_firstSensorIndex_elem;
    return (job_labelCenter){28 + 63 * (sensorIndex % job_phaseCount_elem),
                             21 + 26 * (hasCollector + sensorIndex / job_phaseCount_elem)};
}
static inline job_labelCenter job_calculate_cornerCenter(int codeIndex, bool isPlate) {
    int horizontalCoordinate_mm = codeIndex == 1 || codeIndex == 2 ? 180 : 30;
    return (job_labelCenter){horizontalCoordinate_mm,
                             isPlate ? (codeIndex < 2 ? 169 : 251) : (codeIndex < 2 ? 29 : 239)};
}
typedef struct {
    int width_mm, height_mm, scale_pxPerMm;
} job_previewArea;
static inline job_previewArea job_calculate_previewArea(int labelMode, int codeCount) {
    int width_mm = 430, height_mm = 512;
    if (labelMode == job_markerMode) {
        width_mm = 210;
        height_mm = 297;
    }
    if (labelMode == job_deviceMode) {
        width_mm =
            40 + 38 * ((codeCount > job_sheetColumnCount_col ? job_sheetColumnCount_col : codeCount) - 1);
        height_mm = 40 + 39 * ((codeCount - 1) / job_sheetColumnCount_col);
    }
    int horizontalScale_pxPerMm = 260 * 6 / width_mm, verticalScale_pxPerMm = 450 * 6 / height_mm;
    return (job_previewArea){width_mm, height_mm,
                             horizontalScale_pxPerMm < verticalScale_pxPerMm ? horizontalScale_pxPerMm
                                                                             : verticalScale_pxPerMm};
}
typedef struct {
    bool isClip;
    char *own_codeText_byte;
    unsigned char own_moduleBuffer_byte[job_maximumCodeLength_byte];
    size_t manifestLine_row;
} job_matrixCode;
static inline job_labelSize job_get_stickerSize(const job_matrixCode *bor_code, bool isAnchor) {
    return bor_code->isClip ? (job_labelSize){5.56, .5} : job_get_labelSize(isAnchor);
}

typedef struct {
    int labelMode, templateIndex, deviceTypeIndex;
    bool hasCollector, hasEnhancedCorrection;
    const char *bor_cabinetModel_byte;
    const char *bor_extraPayload_byte;
    bool isTabular;
} job_configuration;

typedef struct {
    job_configuration configuration;
    job_matrixCode *own_codeArray_elem;
    char *own_cabinetModel_byte;
    size_t codeCount;
    size_t errorLine_row;
    wchar_t *own_installationPosition_elem[job_trayRowCount_row * job_phaseCount_elem];
} job_printJob;
/* A model tray keeps its four markers in the preview. Only marks prints them. */
static inline size_t job_get_firstPrintedCodeIndex_elem(const job_printJob *bor_job) {
    return bor_job->configuration.labelMode == job_plateMode &&
                   (bor_job->own_cabinetModel_byte || job_is_dualFace(bor_job->configuration.templateIndex))
               ? job_cornerCount_elem
               : 0;
}
static inline size_t job_calculate_matrixCodeCount_elem(const job_printJob *bor_job) {
    if (bor_job->configuration.labelMode != job_plateMode)
        return bor_job->codeCount;
    size_t codeCount = 0;
    for (size_t codeIndex = job_get_firstPrintedCodeIndex_elem(bor_job); codeIndex < bor_job->codeCount;
         codeIndex++)
        codeCount += bor_job->own_codeArray_elem[codeIndex].own_codeText_byte != NULL;
    return codeCount;
}
static inline size_t job_calculate_stickerCount_elem(const job_printJob *bor_job) {
    size_t matrixCodeCount = job_calculate_matrixCodeCount_elem(bor_job);
    if (job_is_dualFace(bor_job->configuration.templateIndex) || !matrixCodeCount ||
        job_get_firstPrintedCodeIndex_elem(bor_job) || bor_job->configuration.labelMode == job_deviceMode)
        return matrixCodeCount;
    size_t tagCount = bor_job->configuration.labelMode == job_markerMode
                          ? job_trayCodeCount_elem - job_firstSensorIndex_elem
                          : matrixCodeCount - job_cornerCount_elem;
    return matrixCodeCount + tagCount + job_phaseCount_elem + job_trayRowCount_row;
}
extern const char *const job_bor_cornerPayload_elem[4];
extern const char *const job_bor_deviceType_elem[];
extern const int job_templateSlotCount[job_layoutCount_elem];
static inline bool job_is_secondPass(int templateIndex) {
    return templateIndex == job_fifteenPointSecondPass || templateIndex == job_eighteenPointSecondPass;
}
int encoding_initialize_encoder(void);
void encoding_deinitialize_encoder(void);
bool encoding_encode_matrixCode(unsigned char *bor_destinationBuffer_byte, const char *bor_codeText_byte,
                                bool hasEnhancedCorrection, unsigned markerMode);
bool job_is_blankText(const char *bor_text_byte);
void job_release_printJob(job_printJob *bor_job);
const wchar_t *job_create_printJob_bor_elem(job_printJob *bor_job, job_configuration configuration,
                                            char *bor_manifestText_byte);
static inline int job_get_module_bit(const unsigned char *bor_moduleBuffer_byte, int columnIndex_col,
                                     int rowIndex_row) {
    unsigned moduleOffset_bit = (unsigned)(bor_moduleBuffer_byte[0] * rowIndex_row + columnIndex_col);
    return (bor_moduleBuffer_byte[1 + (moduleOffset_bit >> 3)] >> (moduleOffset_bit & 7)) & 1;
}
static inline const char *job_get_deviceType_bor_byte(int templateIndex, int sensorIndex) {
    if (job_is_dualFace(templateIndex))
        return NULL;
    static const char *const bor_deviceTypeTable_elem[job_customLayout + 1][4] = {{"S2"},
                                                                                  {"S3"},
                                                                                  {"S1", "S1"},
                                                                                  {"S1", "S1", "S2"},
                                                                                  {"S1", "S1", "S1", "S1"},
                                                                                  {"S1", "S1", "S2", "S3"},
                                                                                  {"S2"},
                                                                                  {"S2", "S2"},
                                                                                  {NULL}};
    return bor_deviceTypeTable_elem[templateIndex][sensorIndex / 3];
}
