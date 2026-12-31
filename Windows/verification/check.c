#include "job.h"
#include <assert.h>
#include <string.h>
#include <wchar.h>
#include <stdio.h>
#include <stdlib.h>
unsigned char *encoding_encode_symbol_bor_byte(unsigned, unsigned);
void *__real_malloc(size_t);
void *__real_calloc(size_t, size_t);
static int allocationFailureStage;
extern char *(*__real___imp__strdup)(const char *);
static char *copy_string_give_byte(const char *bor_sourceString_byte) {
    if (allocationFailureStage == 3) {
        allocationFailureStage = 0;
        return NULL;
    }
    return __real___imp__strdup(bor_sourceString_byte);
}
char *(*__wrap___imp__strdup)(const char *) = copy_string_give_byte;
void *__wrap_malloc(size_t length_byte) {
    if (allocationFailureStage == 1) {
        allocationFailureStage = 0;
        return NULL;
    }
    return __real_malloc(length_byte);
}
void *__wrap_calloc(size_t elementCount, size_t elementSize_byte) {
    if (allocationFailureStage == 2) {
        allocationFailureStage = 0;
        return NULL;
    }
    return __real_calloc(elementCount, elementSize_byte);
}
/* Saved custom manifests carry a gateway placeholder, then twelve named rows. */
static void validate_customManifest(void) {
    static const char *const bor_firstRow_elem[] = {
        "A1\t123\t%25%09母排", "A1\t123\t",    "B1\t123\t", "A1", "A1\t123",
        "A1\t123\t位置\t多余", "A1\t123\t\xff"};
    job_configuration configuration = {.labelMode = job_plateMode, .templateIndex = job_customLayout};
    for (size_t rowIndex = 0; rowIndex < sizeof bor_firstRow_elem / sizeof *bor_firstRow_elem; rowIndex++) {
        char own_manifest_byte[256];
        snprintf(own_manifest_byte, sizeof own_manifest_byte,
                 "槽位\t设备ID\t安装位置\r\n-\t\t\r\n%s\r\nB1\t\t\nC1\t\t\nA2\t\t\nB2\t\t\nC2\t\t\n"
                 "A3\t\t\nB3\t\t\nC3\t\t\nA4\t\t\nB4\t\t\nC4\t\t\n",
                 bor_firstRow_elem[rowIndex]);
        job_printJob printJob;
        const wchar_t *bor_error_elem =
            job_create_printJob_bor_elem(&printJob, configuration, own_manifest_byte);
        assert((bor_error_elem != NULL) == (rowIndex >= 2));
        if (!rowIndex)
            assert(!wcscmp(printJob.own_installationPosition_elem[0], L"%\t母排"));
        job_release_printJob(&printJob);
    }
}

static void validate_dualFace(void) {
    job_printJob printJob;
    job_configuration configuration = {.labelMode = job_plateMode, .templateIndex = job_frontLayout};
    char own_frontManifest_byte[] = "01\t螺帽\tM8\n02\t卡扣\n03\t绝缘塞";
    assert(!job_create_printJob_bor_elem(&printJob, configuration, own_frontManifest_byte));
    assert(!strcmp(printJob.own_codeArray_elem[0].own_codeText_byte, "MFTL"));
    assert(printJob.own_codeArray_elem[job_firstSensorIndex_elem + 1].isClip);
    job_release_printJob(&printJob);
    char own_gateway_byte[] = "YT|GW|01";
    assert(job_create_printJob_bor_elem(&printJob, configuration, own_gateway_byte));
    job_release_printJob(&printJob);
    configuration.templateIndex = job_backLayout;
    char own_wrongFace_byte[] = "01\t卡扣";
    assert(job_create_printJob_bor_elem(&printJob, configuration, own_wrongFace_byte));
    job_release_printJob(&printJob);
    char own_backManifest_byte[] = "01\t柔性标签";
    assert(!job_create_printJob_bor_elem(&printJob, configuration, own_backManifest_byte));
    assert(!strcmp(printJob.own_codeArray_elem[0].own_codeText_byte, "MBTL"));
    job_release_printJob(&printJob);
}

static void validate_stickerInput(void) {
    job_printJob printJob;
    job_configuration configuration = {.labelMode = job_deviceMode, .deviceTypeIndex = 5, .isTabular = true};
    char own_missingIdentifier_byte[] = "\t卡扣";
    char own_partialShape_byte[] = "01\t卡";
    char own_extraColumn_byte[] = "01\t垫片\tM8\t02";
    char own_wrongSize_byte[] = "01\t垫片\tM1";
    char own_wrongShape_byte[] = "01\t卡扣\tM8";
    char own_blankIdentifier_byte[] = "　\t卡扣";
    char own_spaceIdentifier_byte[] = "\xc2\xa0\t卡扣";
    char *bor_invalidRow_elem[] = {
        own_blankIdentifier_byte, own_spaceIdentifier_byte, own_missingIdentifier_byte, own_partialShape_byte,
        own_extraColumn_byte,     own_wrongSize_byte,       own_wrongShape_byte};
    for (size_t rowIndex = 0; rowIndex < sizeof bor_invalidRow_elem / sizeof *bor_invalidRow_elem;
         rowIndex++) {
        assert(job_create_printJob_bor_elem(&printJob, configuration, bor_invalidRow_elem[rowIndex]));
        job_release_printJob(&printJob);
    }
    char own_manifest_byte[] = "-\t卡扣\r01\t卡扣\r　\r01\t螺帽\tM8";
    assert(!job_create_printJob_bor_elem(&printJob, configuration, own_manifest_byte));
    assert(printJob.codeCount == 2 && printJob.own_codeArray_elem[0].isClip &&
           printJob.own_codeArray_elem[0].manifestLine_row == 2 && !printJob.own_codeArray_elem[1].isClip);
    assert(!strcmp(printJob.own_codeArray_elem[0].own_codeText_byte, "01") &&
           !strcmp(printJob.own_codeArray_elem[1].own_codeText_byte, "01"));
    job_release_printJob(&printJob);
    configuration.labelMode = job_plateMode;
    configuration.templateIndex = job_customLayout;
    char own_savedManifest_byte[] =
        "槽位\t设备ID\t安装位置\t外形\t规格\r\n-\t\t\t\t\r\nA1\tYT|S1|A%"
        "09B\t位置\t卡扣\t\r\nB1\t02\t\t垫片\tM10\r\n"
        "C1\t\t\t\t\nA2\t\t\t\t\nB2\t\t\t\t\nC2\t\t\t\t\nA3\t\t\t\t\nB3\t\t\t\t\nC3\t\t\t\t\n"
        "A4\t\t\t\t\nB4\t\t\t\t\nC4\t\t\t\t";
    char own_invalidGateway_byte[sizeof own_savedManifest_byte + 8];
    const char *bor_gatewayRow_byte = strchr(own_savedManifest_byte, '\n') + 1;
    size_t headerLength_byte = (size_t)(bor_gatewayRow_byte - own_savedManifest_byte);
    snprintf(own_invalidGateway_byte, sizeof own_invalidGateway_byte, "%.*s-\t\t\t卡扣\t%s",
             (int)headerLength_byte, own_savedManifest_byte, strchr(bor_gatewayRow_byte, '\n'));
    assert(!job_create_printJob_bor_elem(&printJob, configuration, own_savedManifest_byte));
    assert(printJob.own_codeArray_elem[job_firstSensorIndex_elem].isClip);
    assert(!strcmp(printJob.own_codeArray_elem[job_firstSensorIndex_elem].own_codeText_byte, "YT|S1|A\tB"));
    job_release_printJob(&printJob);
    assert(job_create_printJob_bor_elem(&printJob, configuration, own_invalidGateway_byte));
    job_release_printJob(&printJob);
    configuration.labelMode = job_deviceMode;
    configuration.isTabular = false;
    char own_rawText_byte[] = "01\t客户原文";
    assert(!job_create_printJob_bor_elem(&printJob, configuration, own_rawText_byte));
    assert(!strcmp(printJob.own_codeArray_elem[0].own_codeText_byte, "01\t客户原文"));
    job_release_printJob(&printJob);
}

int main(void) {
    validate_stickerInput();
    validate_customManifest();
    validate_dualFace();
    job_printJob printJob;
    char own_sparseManifest_byte[] = "\xef\xbb\xbf"
                                     "123\r\n\n999\n-\n  \t001\t\r\n";
    assert(!job_create_printJob_bor_elem(&printJob,
                                         (job_configuration){job_plateMode, job_sixPoint, 0, false, true},
                                         own_sparseManifest_byte));
    assert(!strcmp(printJob.own_codeArray_elem[5].own_codeText_byte, "YT|S1|123") &&
           !printJob.own_codeArray_elem[6].own_codeText_byte);
    assert(!strcmp(printJob.own_codeArray_elem[7].own_codeText_byte, "YT|S1|999") &&
           !printJob.own_codeArray_elem[8].own_codeText_byte);
    assert(!strcmp(printJob.own_codeArray_elem[9].own_codeText_byte, "YT|S1|001") &&
           !printJob.own_codeArray_elem[10].own_codeText_byte);
    job_release_printJob(&printJob);
    char own_fullManifest_byte[] = "20260088\n01\n02\n03\n04\n05\n06\n07\n08\n09\n10\n11\n12\r\n";
    assert(!job_create_printJob_bor_elem(
        &printJob, (job_configuration){job_plateMode, job_twelvePointCombined, 0, true, false},
        own_fullManifest_byte));
    assert(!strcmp(printJob.own_codeArray_elem[4].own_codeText_byte, "YT|GW|20260088"));
    assert(!strcmp(printJob.own_codeArray_elem[11].own_codeText_byte, "YT|S2|07"));
    assert(!strcmp(printJob.own_codeArray_elem[16].own_codeText_byte, "YT|S3|12"));
    job_release_printJob(&printJob);
    char own_singleIdentifier_byte[] = "01";
    assert(!job_create_printJob_bor_elem(
        &printJob, (job_configuration){.labelMode = job_plateMode, .templateIndex = job_threePointCable},
        own_singleIdentifier_byte));
    assert(!strcmp(printJob.own_codeArray_elem[5].own_codeText_byte, "YT|S2|01"));
    job_release_printJob(&printJob);
    assert(!job_create_printJob_bor_elem(
        &printJob, (job_configuration){.labelMode = job_plateMode, .templateIndex = job_twelvePointContact},
        own_singleIdentifier_byte));
    assert(!strcmp(printJob.own_codeArray_elem[5].own_codeText_byte, "YT|S1|01"));
    job_release_printJob(&printJob);
    char own_mixedManifest_byte[] = "YT|GW|20260088|3A\n-\n \t\nYT|S1|260A1B2C0001|7F\n13";
    assert(!job_create_printJob_bor_elem(
        &printJob, (job_configuration){job_deviceMode, job_threePointCable, 2, false, false},
        own_mixedManifest_byte));
    assert(printJob.codeCount == 3 &&
           !strcmp(printJob.own_codeArray_elem[1].own_codeText_byte, "YT|S1|260A1B2C0001|7F"));
    assert(!strcmp(printJob.own_codeArray_elem[2].own_codeText_byte, "YT|S3|13"));
    job_release_printJob(&printJob);
    char own_markerInput_byte[] = "";
    assert(!job_create_printJob_bor_elem(&printJob, (job_configuration){.labelMode = job_markerMode},
                                         own_markerInput_byte));
    assert(printJob.codeCount == 4);
    job_release_printJob(&printJob);
    for (int faultIndex = 1; faultIndex <= 2; faultIndex++) {
        allocationFailureStage = faultIndex;
        assert(job_create_printJob_bor_elem(&printJob, (job_configuration){.labelMode = job_markerMode},
                                            own_markerInput_byte));
        assert(!allocationFailureStage);
        job_release_printJob(&printJob);
    }
    char own_oversizeManifest_byte[] = "A\nB\nC\nD";
    assert(job_create_printJob_bor_elem(
        &printJob, (job_configuration){.labelMode = job_plateMode, .templateIndex = job_threePointCable},
        own_oversizeManifest_byte));
    job_release_printJob(&printJob);
    assert(job_create_printJob_bor_elem(&printJob, (job_configuration){.labelMode = job_deviceMode},
                                        own_markerInput_byte));
    job_release_printJob(&printJob);
    assert(!job_create_printJob_bor_elem(&printJob, (job_configuration){.labelMode = job_plateMode},
                                         own_markerInput_byte));
    job_release_printJob(&printJob);
    char own_emptySlot_byte[] = "-";
    assert(job_create_printJob_bor_elem(&printJob, (job_configuration){.labelMode = job_deviceMode},
                                        own_emptySlot_byte));
    job_release_printJob(&printJob);
    char own_oversizePayload_byte[job_maximumCodeLength_byte + 2];
    memset(own_oversizePayload_byte, 'A', sizeof own_oversizePayload_byte - 1);
    own_oversizePayload_byte[sizeof own_oversizePayload_byte - 1] = 0;
    assert(job_create_printJob_bor_elem(&printJob, (job_configuration){.labelMode = job_deviceMode},
                                        own_oversizePayload_byte));
    job_release_printJob(&printJob);
    assert(job_create_printJob_bor_elem(
        &printJob,
        (job_configuration){.labelMode = job_markerMode, .bor_cabinetModel_byte = own_oversizePayload_byte},
        own_markerInput_byte));
    job_release_printJob(&printJob);
    for (int faceIndex = 0; faceIndex < 2; ++faceIndex) {
        assert(!job_create_printJob_bor_elem(
            &printJob,
            (job_configuration){.labelMode = job_markerMode,
                                .templateIndex = faceIndex ? job_backLayout : job_frontLayout,
                                .hasEnhancedCorrection = faceIndex != 0},
            own_markerInput_byte));
        assert(!strcmp(printJob.own_codeArray_elem[2].own_codeText_byte, faceIndex ? "MBBR" : "MFBR"));
        assert(printJob.own_codeArray_elem[2].own_moduleBuffer_byte[0] == 21);
        job_release_printJob(&printJob);
    }
    assert(!job_create_printJob_bor_elem(
        &printJob, (job_configuration){.labelMode = job_markerMode, .bor_cabinetModel_byte = "A:01"},
        own_markerInput_byte));
    assert(!strcmp(printJob.own_codeArray_elem[2].own_codeText_byte, "V3:BR:4:A:01"));
    job_release_printJob(&printJob);
    assert(!job_create_printJob_bor_elem(
        &printJob, (job_configuration){.labelMode = job_markerMode, .bor_cabinetModel_byte = ""},
        own_markerInput_byte));
    assert(!strcmp(printJob.own_codeArray_elem[2].own_codeText_byte, job_bor_cornerPayload_elem[2]));
    job_release_printJob(&printJob);
    assert(!job_create_printJob_bor_elem(&printJob,
                                         (job_configuration){.labelMode = job_markerMode,
                                                             .bor_cabinetModel_byte = "柜:1",
                                                             .bor_extraPayload_byte = ":A:B"},
                                         own_markerInput_byte));
    assert(!strcmp(printJob.own_codeArray_elem[1].own_codeText_byte, "V3:TR:5:柜:1:A:B") &&
           printJob.own_codeArray_elem[1].own_moduleBuffer_byte[0] == 29);
    job_release_printJob(&printJob);
    assert(job_create_printJob_bor_elem(
        &printJob, (job_configuration){.labelMode = job_markerMode, .bor_extraPayload_byte = "X"},
        own_markerInput_byte));
    job_release_printJob(&printJob);
    allocationFailureStage = 3;
    assert(job_create_printJob_bor_elem(&printJob,
                                        (job_configuration){.labelMode = job_markerMode,
                                                            .bor_cabinetModel_byte = "A",
                                                            .bor_extraPayload_byte = ""},
                                        own_markerInput_byte));
    assert(!allocationFailureStage);
    job_release_printJob(&printJob);
    own_oversizePayload_byte[2400] = 0;
    assert(job_create_printJob_bor_elem(&printJob, (job_configuration){.labelMode = job_deviceMode},
                                        own_oversizePayload_byte));
    job_release_printJob(&printJob);
    assert(!encoding_encode_symbol_bor_byte(0, 0) &&
           !encoding_encode_symbol_bor_byte(job_maximumCodeLength_byte + 1, 1) &&
           !encoding_encode_symbol_bor_byte(job_maximumCodeLength_byte, 1));
    return 0;
}
