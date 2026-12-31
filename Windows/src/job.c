#include "job.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *const job_bor_cornerPayload_elem[] = {"MOLD|12P_V1|TL", "MOLD|12P_V1|TR", "MOLD|12P_V1|BR",
                                                  "MOLD|12P_V1|BL"};
const char *const job_bor_deviceType_elem[] = {"S1", "S2", "S3", "S4", "GW", NULL};
const int job_templateSlotCount[job_layoutCount_elem] = {3, 3, 6, 9, 12, 12, 3, 6, 12, 16, 24};

void job_release_printJob(job_printJob *bor_job) {
    for (size_t codeIndex = 0; codeIndex < bor_job->codeCount; codeIndex++)
        free(bor_job->own_codeArray_elem[codeIndex].own_codeText_byte);
    free(bor_job->own_codeArray_elem);
    for (int sensorIndex = 0; sensorIndex < job_trayRowCount_row * job_phaseCount_elem; sensorIndex++)
        free(bor_job->own_installationPosition_elem[sensorIndex]);
    free(bor_job->own_cabinetModel_byte);
    *bor_job = (job_printJob){0};
}

static const wchar_t *job_encode_deviceCode_bor_elem(job_matrixCode *bor_destinationCode,
                                                     const char *bor_manifestRow_byte,
                                                     const char *bor_deviceType_byte,
                                                     bool hasEnhancedCorrection, unsigned markerMode) {
    if (!*bor_manifestRow_byte || !strcmp(bor_manifestRow_byte, "-"))
        return NULL;
    if (strpbrk(bor_manifestRow_byte, "|{:/"))
        bor_deviceType_byte = NULL;
    size_t length_byte = strlen(bor_manifestRow_byte);
    if (length_byte > job_maximumCodeLength_byte)
        return L"超过二维码容量";
    size_t capacity_byte = length_byte + 1 + (bor_deviceType_byte ? 6 : 0);
    bor_destinationCode->own_codeText_byte = malloc(capacity_byte);
    if (!bor_destinationCode->own_codeText_byte)
        return L"内存不足";
    if (bor_deviceType_byte)
        snprintf(bor_destinationCode->own_codeText_byte, capacity_byte, "YT|%s|%s", bor_deviceType_byte,
                 bor_manifestRow_byte);
    else
        memcpy(bor_destinationCode->own_codeText_byte, bor_manifestRow_byte, capacity_byte);
    return encoding_encode_matrixCode(bor_destinationCode->own_moduleBuffer_byte,
                                      bor_destinationCode->own_codeText_byte, hasEnhancedCorrection,
                                      markerMode)
               ? NULL
               : L"无法编码，请检查数据长度";
}

/* V3 counts UTF-8 model bytes before the optional shared tray data. */
static const wchar_t *job_create_cornerMarker_bor_elem(job_printJob *bor_job,
                                                       job_configuration configuration) {
    const int layoutIndex = configuration.templateIndex;
    const char *bor_cabinetModel_byte = configuration.bor_cabinetModel_byte;
    const char *bor_additionalPayload_byte = configuration.bor_extraPayload_byte;
    bool hasAdditionalPayload = bor_additionalPayload_byte && *bor_additionalPayload_byte;
    if (bor_cabinetModel_byte && *bor_cabinetModel_byte) {
        bor_job->own_cabinetModel_byte = _strdup(bor_cabinetModel_byte);
        if (!bor_job->own_cabinetModel_byte)
            return L"内存不足";
    } else if (hasAdditionalPayload)
        return L"请填写柜型";
    for (int cornerIndex = 0; cornerIndex < job_cornerCount_elem; cornerIndex++) {
        char own_cornerPayload_byte[job_maximumCodeLength_byte + 1];
        const char *bor_markerText_byte = job_bor_cornerPayload_elem[cornerIndex];
        if (job_is_dualFace(layoutIndex)) {
            snprintf(own_cornerPayload_byte, sizeof own_cornerPayload_byte, "M%c%s",
                     layoutIndex == job_frontLayout ? 'F' : 'B',
                     bor_markerText_byte + sizeof("MOLD|12P_V1|") - 1);
            bor_markerText_byte = own_cornerPayload_byte;
        } else if (bor_job->own_cabinetModel_byte) {
            bor_markerText_byte += sizeof("MOLD|12P_V1|") - 1;
            int payloadLength_byte =
                snprintf(own_cornerPayload_byte, sizeof own_cornerPayload_byte, "V3:%s:%zu:%s%s",
                         bor_markerText_byte, strlen(bor_cabinetModel_byte), bor_cabinetModel_byte,
                         hasAdditionalPayload ? bor_additionalPayload_byte : "");
            if ((unsigned)payloadLength_byte > job_maximumCodeLength_byte)
                return L"定位码超过二维码容量";
            bor_markerText_byte = own_cornerPayload_byte;
        }
        const wchar_t *bor_errorMessage_elem = job_encode_deviceCode_bor_elem(
            bor_job->own_codeArray_elem + bor_job->codeCount++, bor_markerText_byte, NULL,
            configuration.hasEnhancedCorrection,
            job_is_dualFace(layoutIndex) ? 2u : (unsigned)(bor_job->own_cabinetModel_byte != NULL));
        if (bor_errorMessage_elem)
            return bor_errorMessage_elem;
    }
    return NULL;
}

/* Only the structured list escapes literal percent and tab, once. */
static void job_decode_escapedField_inPl(char *bor_escapedField_byte) {
    char *bor_writeCursor_byte = bor_escapedField_byte;
    while (*bor_escapedField_byte) {
        if (!strncmp(bor_escapedField_byte, "%09", 3)) {
            *bor_writeCursor_byte++ = '\t';
            bor_escapedField_byte += 3;
        } else if (!strncmp(bor_escapedField_byte, "%25", 3)) {
            *bor_writeCursor_byte++ = '%';
            bor_escapedField_byte += 3;
        } else
            *bor_writeCursor_byte++ = *bor_escapedField_byte++;
    }
    *bor_writeCursor_byte = 0;
}

/* Negative slot denotes the separate gateway row. */
static const wchar_t *job_parse_manifestRow_bor_elem(char **bor_deviceIdentifier_byte, int slotIndex,
                                                     bool hasCollector, wchar_t **bor_positionCaption_elem,
                                                     char **bor_stickerFields_byte) {
    char own_slotName_byte[] = {'A' + slotIndex % job_phaseCount_elem, '1' + slotIndex / job_phaseCount_elem,
                                0};
    const char *bor_slotKey_byte = slotIndex < 0 ? (hasCollector ? "GW" : "-") : own_slotName_byte;
    char *bor_separator_byte = strchr(*bor_deviceIdentifier_byte, '\t');
    if (!bor_separator_byte)
        return L"请核对自定义清单列";
    *bor_separator_byte++ = 0;
    if (strcmp(*bor_deviceIdentifier_byte, bor_slotKey_byte))
        return L"请核对槽位顺序和采集器选项";
    *bor_deviceIdentifier_byte = bor_separator_byte;
    bor_separator_byte = strchr(*bor_deviceIdentifier_byte, '\t');
    if (!bor_separator_byte)
        return L"请核对自定义清单列";
    *bor_separator_byte++ = 0;
    bor_separator_byte[strcspn(bor_separator_byte, "\r")] = 0;
    char *bor_fields_byte = strchr(bor_separator_byte, '\t');
    if (bor_stickerFields_byte) {
        if (!bor_fields_byte || !strchr(bor_fields_byte + 1, '\t'))
            return L"请核对自定义清单列";
        *bor_fields_byte++ = 0;
        if (slotIndex < 0 && !hasCollector && strcmp(bor_fields_byte, "\t"))
            return L"请核对采集器行";
        *bor_stickerFields_byte = bor_fields_byte;
    } else if (bor_fields_byte)
        return L"请核对自定义清单列";
    job_decode_escapedField_inPl(*bor_deviceIdentifier_byte);
    if (slotIndex < 0)
        return (*bor_separator_byte || (!hasCollector && **bor_deviceIdentifier_byte)) ? L"请核对采集器行"
                                                                                       : NULL;
    if (!*bor_separator_byte)
        return NULL;
    job_decode_escapedField_inPl(bor_separator_byte);
    int captionLength_elem =
        MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, bor_separator_byte, -1, NULL, 0);
    if (!captionLength_elem)
        return L"请使用 UTF-8 清单";
    *bor_positionCaption_elem = malloc((size_t)captionLength_elem * sizeof(wchar_t));
    if (!*bor_positionCaption_elem)
        return L"内存不足";
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, bor_separator_byte, -1, *bor_positionCaption_elem,
                        captionLength_elem);
    return NULL;
}

/* Win32 classifies Unicode space characters independently of the C locale. */
bool job_is_blankText(const char *bor_text_byte) {
    size_t remaining_byte = strlen(bor_text_byte);
    while (remaining_byte) {
        unsigned char leadingByte = (unsigned char)*bor_text_byte;
        int length_byte = leadingByte < 0x80 ? 1 : leadingByte < 0xe0 ? 2 : 3;
        wchar_t character;
        WORD characterType;
        if ((size_t)length_byte > remaining_byte ||
            !MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, bor_text_byte, length_byte, &character, 1) ||
            !GetStringTypeW(CT_CTYPE1, &character, 1, &characterType) || !(characterType & C1_SPACE))
            return false;
        remaining_byte -= length_byte;
        bor_text_byte += length_byte;
    }
    return true;
}

/* Plain text may contain literal tabs. In TSV files the remaining columns
   describe the sticker and must not become part of its payload. */
static const wchar_t *job_parse_stickerFields_bor_elem(char *bor_shape_byte, job_configuration configuration,
                                                       char *bor_separator_byte, bool *bor_isClip) {
    static const char *const bor_shapeName_elem[] = {"螺帽", "垫片", "L型垫片", "螺母",    "直垫片",
                                                     "卡扣", "套环", "绝缘塞",  "柔性标签"};
    static const char *const bor_sizeName_elem[] = {"M8", "M10", "M12", "M14", "M16", "M18", "M20"};
    size_t shapeLength_byte = strcspn(bor_shape_byte, "\t\r");
    size_t shapeIndex = 0;
    while (shapeIndex < sizeof bor_shapeName_elem / sizeof *bor_shapeName_elem &&
           (strlen(bor_shapeName_elem[shapeIndex]) != shapeLength_byte ||
            memcmp(bor_shapeName_elem[shapeIndex], bor_shape_byte, shapeLength_byte)))
        shapeIndex++;
    if (shapeIndex == sizeof bor_shapeName_elem / sizeof *bor_shapeName_elem) {
        if ((configuration.isTabular || !bor_separator_byte) &&
            bor_shape_byte[strspn(bor_shape_byte, " \t\r")])
            return L"请核对传感器外形";
        return NULL;
    }
    char *bor_specification_byte = bor_shape_byte + shapeLength_byte;
    if (*bor_specification_byte == '\t') {
        bor_specification_byte++;
        bor_specification_byte[strcspn(bor_specification_byte, "\r")] = 0;
        if (*bor_specification_byte) {
            size_t sizeIndex = 0;
            while (sizeIndex < sizeof bor_sizeName_elem / sizeof *bor_sizeName_elem &&
                   strcmp(bor_sizeName_elem[sizeIndex], bor_specification_byte))
                sizeIndex++;
            if (shapeIndex >= 5 || sizeIndex == sizeof bor_sizeName_elem / sizeof *bor_sizeName_elem)
                return L"请核对传感器规格";
        }
    }
    if (configuration.labelMode == job_plateMode && job_is_dualFace(configuration.templateIndex) &&
        (configuration.templateIndex == job_backLayout) !=
            !strcmp(bor_shapeName_elem[shapeIndex], "柔性标签"))
        return L"请核对托盘面和传感器外形";
    if (bor_separator_byte)
        *bor_separator_byte = 0;
    *bor_isClip = !strcmp(bor_shapeName_elem[shapeIndex], "卡扣");
    return NULL;
}

/* Consume mutable UTF-8. Empty lines in a tray retain physical positions. */
const wchar_t *job_create_printJob_bor_elem(job_printJob *bor_job, job_configuration configuration,
                                            char *bor_manifestText_byte) {
    if (configuration.labelMode == job_deviceMode)
        configuration.templateIndex = 0;
    const int layoutIndex = configuration.templateIndex;
    if (job_is_dualFace(layoutIndex) && configuration.labelMode != job_deviceMode) {
        configuration.hasCollector = false;
        configuration.bor_cabinetModel_byte = NULL;
        configuration.bor_extraPayload_byte = NULL;
    }
    *bor_job = (job_printJob){.configuration = configuration};
    bor_job->configuration.bor_cabinetModel_byte = NULL;
    bor_job->configuration.bor_extraPayload_byte = NULL;
    if (!strncmp(bor_manifestText_byte, "\xef\xbb\xbf", 3))
        bor_manifestText_byte += 3;
    for (char *bor_cursor_byte = bor_manifestText_byte; *bor_cursor_byte; bor_cursor_byte++)
        if (*bor_cursor_byte == '\r' && bor_cursor_byte[1] != '\n')
            *bor_cursor_byte = '\n';
    size_t lineLength_byte = strlen(bor_manifestText_byte);
    static const char columnHeader_byte[] = "槽位\t设备ID\t安装位置";
    static const char stickerHeader_byte[] = "槽位\t设备ID\t安装位置\t外形\t规格";
    size_t headerLength_byte = strcspn(bor_manifestText_byte, "\r\n");
    bool hasStickerFields = headerLength_byte == sizeof stickerHeader_byte - 1 &&
                            !memcmp(bor_manifestText_byte, stickerHeader_byte, headerLength_byte);
    bool isStructuredManifest =
        configuration.labelMode == job_plateMode && configuration.templateIndex == job_customLayout &&
        (hasStickerFields || (headerLength_byte == sizeof columnHeader_byte - 1 &&
                              !memcmp(bor_manifestText_byte, columnHeader_byte, headerLength_byte)));
    while (lineLength_byte && strchr(isStructuredManifest || configuration.isTabular ? "\r\n" : " \t\r\n",
                                     bor_manifestText_byte[lineLength_byte - 1]))
        bor_manifestText_byte[--lineLength_byte] = 0;
    size_t lineCount_row = (lineLength_byte > 0);
    for (const char *bor_readCursor_byte = bor_manifestText_byte; *bor_readCursor_byte; bor_readCursor_byte++)
        lineCount_row += *bor_readCursor_byte == '\n';
    if (isStructuredManifest) {
        if (lineCount_row != 2 + job_trayRowCount_row * job_phaseCount_elem)
            return L"请核对自定义清单行数";
        bor_manifestText_byte = strchr(bor_manifestText_byte, '\n') + 1;
        lineCount_row--;
    }
    if (configuration.labelMode == job_markerMode)
        lineCount_row = 4;
    if (configuration.labelMode == job_plateMode && !isStructuredManifest &&
        lineCount_row >
            (size_t)(job_templateSlotCount[configuration.templateIndex] + configuration.hasCollector))
        return L"数据行数超过所选槽位，请核对模板和主机";
    if (!lineCount_row && configuration.labelMode != job_plateMode)
        return L"请输入设备 ID";
    size_t codeCapacity_elem =
        configuration.labelMode == job_plateMode
            ? (size_t)(job_is_dualFace(layoutIndex)
                           ? job_firstSensorIndex_elem + job_templateSlotCount[layoutIndex]
                           : job_trayCodeCount_elem)
            : lineCount_row;
    bor_job->own_codeArray_elem = calloc(codeCapacity_elem, sizeof(job_matrixCode));
    if (!bor_job->own_codeArray_elem)
        return L"内存不足";
    const wchar_t *bor_errorMessage_elem = NULL;
    if (configuration.labelMode != job_deviceMode) {
        bor_errorMessage_elem = job_create_cornerMarker_bor_elem(bor_job, configuration);
        if (bor_errorMessage_elem)
            return bor_errorMessage_elem;
        if (configuration.labelMode == job_markerMode)
            return NULL;
        bor_job->codeCount = codeCapacity_elem;
    }
    for (size_t lineIndex_row = 0; lineIndex_row < lineCount_row; lineIndex_row++) {
        char *bor_manifestRow_byte = bor_manifestText_byte;
        bor_manifestText_byte = strchr(bor_manifestRow_byte, '\n');
        if (bor_manifestText_byte)
            *bor_manifestText_byte++ = 0;
        char *bor_stickerFields_byte = NULL;
        if (isStructuredManifest) {
            bor_errorMessage_elem = job_parse_manifestRow_bor_elem(
                &bor_manifestRow_byte, (int)lineIndex_row - 1, configuration.hasCollector,
                lineIndex_row ? &bor_job->own_installationPosition_elem[lineIndex_row - 1] : NULL,
                hasStickerFields ? &bor_stickerFields_byte : NULL);
            if (bor_errorMessage_elem)
                return bor_errorMessage_elem;
            if (!lineIndex_row && !configuration.hasCollector)
                continue;
        }
        /* Split columns before trimming the ID. Escaped custom IDs are already decoded
           and must never be split on a literal tab. */
        bool isClip = false;
        char *bor_separator_byte = isStructuredManifest ? NULL : strchr(bor_manifestRow_byte, '\t');
        if (bor_separator_byte)
            bor_stickerFields_byte = bor_separator_byte + 1;
        if (bor_stickerFields_byte) {
            bor_errorMessage_elem = job_parse_stickerFields_bor_elem(bor_stickerFields_byte, configuration,
                                                                     bor_separator_byte, &isClip);
            if (bor_errorMessage_elem)
                return bor_errorMessage_elem;
            if (bor_stickerFields_byte[strspn(bor_stickerFields_byte, " \t\r")] &&
                (isStructuredManifest || !*bor_separator_byte) && job_is_blankText(bor_manifestRow_byte))
                return L"请输入设备 ID";
        }
        bor_manifestRow_byte += strspn(bor_manifestRow_byte, " \t\r");
        lineLength_byte = strlen(bor_manifestRow_byte);
        while (lineLength_byte && strchr(" \t\r", bor_manifestRow_byte[lineLength_byte - 1]))
            bor_manifestRow_byte[--lineLength_byte] = 0;
        if (job_is_blankText(bor_manifestRow_byte))
            *bor_manifestRow_byte = 0;
        const char *bor_deviceType_byte;
        size_t codeIndex;
        if (configuration.labelMode == job_plateMode) {
            codeIndex = isStructuredManifest
                            ? job_collectorIndex_elem + lineIndex_row
                            : job_firstSensorIndex_elem + lineIndex_row - configuration.hasCollector;
            bor_deviceType_byte =
                codeIndex == job_collectorIndex_elem
                    ? "GW"
                    : job_get_deviceType_bor_byte(configuration.templateIndex,
                                                  (int)codeIndex - job_firstSensorIndex_elem);
        } else {
            if (!*bor_manifestRow_byte || !strcmp(bor_manifestRow_byte, "-"))
                continue;
            codeIndex = bor_job->codeCount++;
            bor_deviceType_byte = job_bor_deviceType_elem[configuration.deviceTypeIndex];
        }
        if (configuration.labelMode == job_plateMode && job_is_dualFace(layoutIndex) &&
            !strncmp(bor_manifestRow_byte, "YT|GW|", 6))
            return L"请单独制作采集器贴纸";
        bor_job->own_codeArray_elem[codeIndex].isClip = isClip;
        bor_job->own_codeArray_elem[codeIndex].manifestLine_row = lineIndex_row + 1;
        bor_errorMessage_elem =
            job_encode_deviceCode_bor_elem(bor_job->own_codeArray_elem + codeIndex, bor_manifestRow_byte,
                                           bor_deviceType_byte, configuration.hasEnhancedCorrection, false);
        if (bor_errorMessage_elem) {
            bor_job->errorLine_row = lineIndex_row + 1;
            return bor_errorMessage_elem;
        }
    }
    if (!bor_job->codeCount)
        return L"请输入设备 ID";
    return NULL;
}
