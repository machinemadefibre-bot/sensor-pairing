/* Evaluate actual QR indexing, type selection and plate row bounds. */
#include "job.h"
#include <assert.h>
static void validate_preview(unsigned labelMode, unsigned codeCount, unsigned codeIndex);
void proof_validate_module(unsigned moduleCount, unsigned moduleColumnIndex_col,
                           unsigned moduleRowIndex_row) {
    __CPROVER_assume(moduleCount >= 21 && moduleCount <= 177 && moduleColumnIndex_col < moduleCount &&
                     moduleRowIndex_row < moduleCount);
    unsigned char own_moduleBuffer_byte[job_maximumCodeLength_byte];
    own_moduleBuffer_byte[0] = (unsigned char)moduleCount;
    unsigned moduleOffset_bit = moduleCount * moduleRowIndex_row + moduleColumnIndex_col;
    unsigned moduleValue_bit =
        job_get_module_bit(own_moduleBuffer_byte, (int)moduleColumnIndex_col, (int)moduleRowIndex_row);
    assert(1 + moduleOffset_bit / 8 < job_maximumCodeLength_byte);
    assert(moduleValue_bit ==
           ((own_moduleBuffer_byte[1 + moduleOffset_bit / 8] & (1u << (moduleOffset_bit % 8))) != 0));
}
void proof_validate_layout(unsigned templateIndex, unsigned rowIndex_row, unsigned hasCollector,
                           unsigned labelMode, unsigned codeCount, unsigned codeIndex) {
    validate_preview(labelMode, codeCount, codeIndex);
    __CPROVER_assume(templateIndex < job_layoutCount_elem && hasCollector <= 1);
    if (job_is_dualFace((int)templateIndex)) {
        unsigned faceCapacity_elem = templateIndex == job_frontLayout ? 16 : 24;
        __CPROVER_assume(rowIndex_row < faceCapacity_elem);
        unsigned faceCodeIndex = job_firstSensorIndex_elem + rowIndex_row;
        assert(faceCodeIndex < job_firstSensorIndex_elem + faceCapacity_elem);
        assert(!job_get_deviceType_bor_byte((int)templateIndex, (int)rowIndex_row));
        assert(job_get_trayWidth_mm((int)templateIndex) == 460);
        job_labelCenter faceCenter = job_calculate_plateCenter((int)faceCodeIndex, false);
        assert(faceCenter.horizontalCenter_mm >= 28 && faceCenter.horizontalCenter_mm <= 154);
        assert(faceCenter.verticalCenter_mm >= 21 && faceCenter.verticalCenter_mm <= 203);
        return;
    }
    __CPROVER_assume(!job_is_secondPass((int)templateIndex) || !hasCollector);
    unsigned slotCount = templateIndex == job_threePointCable || templateIndex == job_threePointBusbar ||
                                 templateIndex == job_fifteenPointSecondPass
                             ? 3
                         : templateIndex == job_sixPoint || templateIndex == job_eighteenPointSecondPass ? 6
                         : templateIndex == job_ninePoint                                                ? 9
                                                                                                         : 12;
    __CPROVER_assume(rowIndex_row < slotCount + hasCollector);
    unsigned trayCodeIndex = 5 + rowIndex_row - hasCollector;
    assert(4 <= trayCodeIndex && trayCodeIndex < 17);
    const job_matrixCode own_standardCode = {0};
    job_labelSize deviceLabelSize = job_get_stickerSize(&own_standardCode, false),
                  markerLabelSize = job_get_stickerSize(&own_standardCode, true);
    const job_matrixCode own_clipCode = {.isClip = true};
    const job_labelSize clipLabelSize = job_get_stickerSize(&own_clipCode, false);
    assert(clipLabelSize.symbolSide_mm == 5.56 && clipLabelSize.margin_mm == .5 &&
           job_calculate_cutSize_mm(clipLabelSize) == 6.56);
    assert(deviceLabelSize.symbolSide_mm == 10 && deviceLabelSize.margin_mm == 2 &&
           job_calculate_cutSize_mm(deviceLabelSize) == 14);
    assert(markerLabelSize.symbolSide_mm == 18 && markerLabelSize.margin_mm == 4 &&
           job_calculate_cutSize_mm(markerLabelSize) == 26);
    job_labelCenter labelCenter = job_calculate_plateCenter((int)trayCodeIndex, hasCollector != 0);
    assert(labelCenter.horizontalCenter_mm >= 28 && labelCenter.horizontalCenter_mm <= 154 &&
           labelCenter.verticalCenter_mm >= 21 && labelCenter.verticalCenter_mm <= 125);
    assert(labelCenter.horizontalCenter_mm + 34 < 210 && labelCenter.verticalCenter_mm + 16 < 169 - 16);
    assert(job_calculate_cutSize_mm(deviceLabelSize) / 2 + 3 < 11 &&
           13 + 2 < 26 - job_calculate_cutSize_mm(deviceLabelSize) / 2 - 3);
    job_labelCenter cornerCenter = job_calculate_cornerCenter((int)(rowIndex_row % 4), hasCollector != 0);
    assert(cornerCenter.horizontalCenter_mm > 16 && cornerCenter.horizontalCenter_mm < 210 - 16 &&
           cornerCenter.verticalCenter_mm >= 16 && cornerCenter.verticalCenter_mm + 16 < 279);
    if (rowIndex_row < hasCollector)
        assert(labelCenter.horizontalCenter_mm == 91 && labelCenter.verticalCenter_mm == 21);
    else {
        assert(labelCenter.horizontalCenter_mm == 28 + 63 * (int)((rowIndex_row - hasCollector) % 3));
        assert(labelCenter.verticalCenter_mm ==
               21 + 26 * (int)(hasCollector + (rowIndex_row - hasCollector) / 3));
    }
    if (trayCodeIndex == 4) {
        assert(rowIndex_row == 0 && hasCollector == 1);
        return;
    }
    int sensorIndex = (int)trayCodeIndex - 5;
    const char *bor_deviceType_byte = job_get_deviceType_bor_byte((int)templateIndex, sensorIndex);
    if (templateIndex == job_customLayout) {
        assert(!bor_deviceType_byte);
        return;
    }
    assert(bor_deviceType_byte && bor_deviceType_byte[0] == 'S' && bor_deviceType_byte[2] == 0);
    char typeCharacter_byte = bor_deviceType_byte[1];
    assert(typeCharacter_byte ==
           (templateIndex == job_threePointCable || job_is_secondPass((int)templateIndex) ? '2'
            : templateIndex == job_threePointBusbar                                       ? '3'
            : templateIndex == job_twelvePointContact                                     ? '1'
            : sensorIndex / 3 == 3                                                        ? '3'
            : sensorIndex / 3 == 2                                                        ? '2'
                                                                                          : '1'));
}

/* A nonempty page is selected only after checking its index against pages(). */
static void validate_preview(unsigned labelMode, unsigned codeCount, unsigned codeIndex) {
    __CPROVER_assume(labelMode <= job_markerMode && codeCount > 0 &&
                     codeCount <= job_labelCountPerPage_elem && codeIndex < codeCount);
    job_previewArea previewArea = job_calculate_previewArea((int)labelMode, (int)codeCount);
    int width_px = previewArea.width_mm * previewArea.scale_pxPerMm,
        height_px = previewArea.height_mm * previewArea.scale_pxPerMm;
    assert(previewArea.scale_pxPerMm >= 3 && width_px > 0 && height_px > 0 && width_px <= 1560 &&
           height_px <= 2700);
    assert(width_px * height_px * 4 <= 16848000);
    if (labelMode == job_plateMode) {
        assert(width_px == 1290 && height_px == 1536);
    } else if (labelMode == job_markerMode) {
        assert(previewArea.width_mm == 210 && previewArea.height_mm == 297);
    } else {
        unsigned horizontalCenter_mm = 20 + 38 * (codeIndex % 5),
                 verticalCenter_mm = 20 + 39 * (codeIndex / 5);
        assert(horizontalCenter_mm + 20 <= (unsigned)previewArea.width_mm &&
               verticalCenter_mm + 20 <= (unsigned)previewArea.height_mm);
        assert(previewArea.width_mm <= 192 && previewArea.height_mm <= 274);
    }
}
