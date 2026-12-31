#include "draw.h"
#include "label.h"
#include "factory.h"
#include <shellapi.h>
#include <stdlib.h>
#include <limits.h>

char *label_read_manifest_give_byte(const wchar_t *bor_filePath_elem) {
    FILE *own_file = _wfopen(bor_filePath_elem, L"rb");
    if (!own_file)
        return NULL;
    char *own_fileContent_byte = NULL;
    int64_t length_byte = _fseeki64(own_file, 0, SEEK_END) ? -1 : _ftelli64(own_file);
    if (length_byte >= 0 && length_byte < INT_MAX && !_fseeki64(own_file, 0, SEEK_SET)) {
        own_fileContent_byte = malloc((size_t)length_byte + 1);
        if (own_fileContent_byte) {
            size_t readLength_byte = fread(own_fileContent_byte, 1, (size_t)length_byte, own_file);
            own_fileContent_byte[readLength_byte] = 0;
            if (readLength_byte != (size_t)length_byte || memchr(own_fileContent_byte, 0, readLength_byte) ||
                !MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, own_fileContent_byte, -1, NULL, 0)) {
                free(own_fileContent_byte);
                own_fileContent_byte = NULL;
            }
        }
    }
    fclose(own_file);
    return own_fileContent_byte;
}

static int process_command(int argumentCount, wchar_t **bor_argumentVector_elem, bool shouldPrint,
                           job_printJob *bor_job) {
    job_configuration configuration = {0};
    char own_cabinetModel_byte[job_maximumCodeLength_byte + 1];
    char own_extraPayload_byte[job_maximumCodeLength_byte + 1];
    if (argumentCount >= 4 && !_wcsicmp(bor_argumentVector_elem[2], L"--model")) {
        if (_wcsicmp(bor_argumentVector_elem[1], L"marks") && _wcsicmp(bor_argumentVector_elem[1], L"plate"))
            return 2;
        if (!WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, bor_argumentVector_elem[3], -1,
                                 own_cabinetModel_byte, sizeof own_cabinetModel_byte, NULL, NULL))
            return 4;
        configuration.bor_cabinetModel_byte = own_cabinetModel_byte;
        bor_argumentVector_elem[3] = bor_argumentVector_elem[1];
        bor_argumentVector_elem += 2;
        argumentCount -= 2;
        if (argumentCount >= 4 && !_wcsicmp(bor_argumentVector_elem[2], L"--payload")) {
            if (!WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, bor_argumentVector_elem[3], -1,
                                     own_extraPayload_byte, sizeof own_extraPayload_byte, NULL, NULL))
                return 4;
            configuration.bor_extraPayload_byte = own_extraPayload_byte;
            bor_argumentVector_elem[3] = bor_argumentVector_elem[1];
            bor_argumentVector_elem += 2;
            argumentCount -= 2;
        }
    }
    if (argumentCount >= 3 && !_wcsicmp(bor_argumentVector_elem[1], L"marks") &&
        (!_wcsicmp(bor_argumentVector_elem[2], L"FRONT16") ||
         !_wcsicmp(bor_argumentVector_elem[2], L"BACK24"))) {
        configuration.templateIndex =
            !_wcsicmp(bor_argumentVector_elem[2], L"FRONT16") ? job_frontLayout : job_backLayout;
        bor_argumentVector_elem[2] = bor_argumentVector_elem[1];
        bor_argumentVector_elem++;
        argumentCount--;
    }
    int expectedArgumentCount = argumentCount >= 2 && !_wcsicmp(bor_argumentVector_elem[1], L"marks") ? 2 : 4;
    if (argumentCount > expectedArgumentCount + !shouldPrint &&
        (!_wcsicmp(bor_argumentVector_elem[argumentCount - 1], L"Q") ||
         !_wcsicmp(bor_argumentVector_elem[argumentCount - 1], L"M"))) {
        configuration.hasEnhancedCorrection = !_wcsicmp(bor_argumentVector_elem[argumentCount - 1], L"Q");
        argumentCount--;
    }
    if (argumentCount < 2 + !shouldPrint)
        return 2;
    size_t codeIndex = 0;
    const wchar_t *bor_outputPath_elem = shouldPrint ? NULL : bor_argumentVector_elem[--argumentCount];
    if (argumentCount == 2 && !_wcsicmp(bor_argumentVector_elem[1], L"marks")) {
        configuration.labelMode = job_markerMode;
    } else if (!shouldPrint && argumentCount == 3 && !_wcsicmp(bor_argumentVector_elem[1], L"marks")) {
        configuration.labelMode = job_markerMode;
        while (codeIndex < 4 && _wcsicmp(bor_argumentVector_elem[2],
                                         (const wchar_t *[]){L"TL", L"TR", L"BR", L"BL"}[codeIndex]))
            codeIndex++;
        if (codeIndex == 4)
            return 2;
    } else if (argumentCount == 4) {
        if (!_wcsicmp(bor_argumentVector_elem[1], L"plate")) {
            configuration.labelMode = job_plateMode;
            const wchar_t *bor_templateName_elem[job_layoutCount_elem] = {
                L"3", L"3B", L"6", L"9", L"12A", L"12B", L"15-2", L"18-2", L"CUSTOM", L"FRONT16", L"BACK24"};
            const wchar_t *bor_collectorSuffix_elem = wcschr(bor_argumentVector_elem[2], L'+');
            configuration.hasCollector =
                bor_collectorSuffix_elem && !_wcsicmp(bor_collectorSuffix_elem, L"+GW");
            if (bor_collectorSuffix_elem && !configuration.hasCollector)
                return 2;
            size_t templateNameLength_elem =
                configuration.hasCollector ? (size_t)(bor_collectorSuffix_elem - bor_argumentVector_elem[2])
                                           : wcslen(bor_argumentVector_elem[2]);
            while (configuration.templateIndex < job_layoutCount_elem &&
                   (templateNameLength_elem != wcslen(bor_templateName_elem[configuration.templateIndex]) ||
                    _wcsnicmp(bor_argumentVector_elem[2], bor_templateName_elem[configuration.templateIndex],
                              templateNameLength_elem)))
                configuration.templateIndex++;
            if (configuration.templateIndex == job_layoutCount_elem ||
                (configuration.hasCollector && job_is_secondPass(configuration.templateIndex)))
                return 2;
        } else if (!_wcsicmp(bor_argumentVector_elem[1], L"device")) {
            configuration.labelMode = job_deviceMode;
            const wchar_t *bor_deviceTypeName_elem[] = {L"S1", L"S2", L"S3", L"S4", L"GW", L"RAW"};
            while (
                configuration.deviceTypeIndex < 6 &&
                _wcsicmp(bor_argumentVector_elem[2], bor_deviceTypeName_elem[configuration.deviceTypeIndex]))
                configuration.deviceTypeIndex++;
            if (configuration.deviceTypeIndex == 6)
                return 2;
        } else
            return 2;
    } else
        return 2;
    int imageFormat = shouldPrint ? graphics_portableDocumentFormat
                                  : output_get_fileFormat(wcsrchr(bor_outputPath_elem, L'.'));
    if (imageFormat < 0 ||
        (configuration.labelMode == job_plateMode && imageFormat == graphics_scalableVectorGraphic))
        return 2;
    char *own_manifestText_byte = configuration.labelMode == job_markerMode
                                      ? _strdup("")
                                      : label_read_manifest_give_byte(bor_argumentVector_elem[3]);
    if (!own_manifestText_byte)
        return 3;
    if (configuration.labelMode != job_markerMode) {
        const char *bor_content_byte = own_manifestText_byte;
        if (!strncmp(bor_content_byte, "\xef\xbb\xbf", 3))
            bor_content_byte += 3;
        if (job_is_blankText(bor_content_byte)) {
            free(own_manifestText_byte);
            return 4;
        }
        const wchar_t *bor_extension_elem = wcsrchr(bor_argumentVector_elem[3], L'.');
        configuration.isTabular = bor_extension_elem && !_wcsicmp(bor_extension_elem, L".tsv");
    }
    const wchar_t *bor_errorMessage_elem =
        job_create_printJob_bor_elem(bor_job, configuration, own_manifestText_byte);
    free(own_manifestText_byte);
    bool isValidRange =
        imageFormat == graphics_scalableVectorGraphic
            ? (configuration.labelMode == job_markerMode ? argumentCount == 3 : bor_job->codeCount == 1)
            : (configuration.labelMode != job_markerMode || argumentCount == 2) &&
                  (imageFormat != graphics_portableNetworkGraphic ||
                   graphics_calculate_pageCount_page(bor_job) == 1);
    if (bor_errorMessage_elem || !isValidRange ||
        (imageFormat == graphics_portableDocumentFormat && !job_calculate_stickerCount_elem(bor_job)))
        return 4;
    return shouldPrint || output_write_image(bor_job, bor_outputPath_elem, imageFormat, codeIndex) ? 0 : 5;
}

int label_process_command(void) {
    int argumentCount = 0;
    wchar_t **own_argumentVector_elem = CommandLineToArgvW(GetCommandLineW(), &argumentCount);
    if (!own_argumentVector_elem)
        return 2;
    bool shouldPrint = argumentCount > 1 && !_wcsicmp(own_argumentVector_elem[1], L"print");
    int printArgumentCount = shouldPrint ? 4 : 0;
    job_printJob printJob = {0};
    int resultCode = label_initialize_session();
    if (!resultCode)
        resultCode =
            argumentCount > printArgumentCount
                ? process_command(argumentCount - printArgumentCount,
                                  own_argumentVector_elem + printArgumentCount, shouldPrint, &printJob)
                : 2;
    if (shouldPrint && argumentCount > printArgumentCount)
        resultCode =
            factory_process_printJob(own_argumentVector_elem[2], own_argumentVector_elem[3],
                                     own_argumentVector_elem[4], resultCode ? NULL : &printJob, resultCode);
    job_release_printJob(&printJob);
    LocalFree(own_argumentVector_elem);
    label_deinitialize_session();
    return resultCode;
}
