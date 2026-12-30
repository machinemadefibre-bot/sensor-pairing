#include "job.h"
#include <assert.h>
#include <string.h>
#include <stdlib.h>
unsigned char *encode(unsigned,unsigned);
void *__real_malloc(size_t);
void *__real_calloc(size_t,size_t);
static int int_testJob_call_x_int_val_res_allocationFailureStage_x;
extern char *(*__real___imp__strdup)(const char *);
static char *int_testJob_call_copy_string_x_give_charPtr_byte(const char *prm_testJob_call_bor_char_ptrC_in_sourceString_byte){
    if(int_testJob_call_x_int_val_res_allocationFailureStage_x == 3) {
        int_testJob_call_x_int_val_res_allocationFailureStage_x = 0;
        return NULL;
    }
    return __real___imp__strdup(prm_testJob_call_bor_char_ptrC_in_sourceString_byte);
}
char *(*__wrap___imp__strdup)(const char *)=int_testJob_call_copy_string_x_give_charPtr_byte;
void *__wrap_malloc(size_t prm_testJob_call_x_size_val_len_length_byte){
    if(int_testJob_call_x_int_val_res_allocationFailureStage_x == 1) {
        int_testJob_call_x_int_val_res_allocationFailureStage_x = 0;
        return NULL;
    }
    return __real_malloc(prm_testJob_call_x_size_val_len_length_byte);
}
void *__wrap_calloc(size_t prm_testJob_call_x_size_val_cnt_elementCount_elem,size_t prm_testJob_call_x_size_val_size_elementSize_byte){
    if(int_testJob_call_x_int_val_res_allocationFailureStage_x == 2) {
        int_testJob_call_x_int_val_res_allocationFailureStage_x = 0;
        return NULL;
    }
    return __real_calloc(prm_testJob_call_x_size_val_cnt_elementCount_elem,prm_testJob_call_x_size_val_size_elementSize_byte);
}
int main(void){
    file_job_call_x_recJob_val_als_job_x loc_testJob_call_x_job_val_res_job_x;
    char loc_testJob_call_own_char_arr25_buffer_sparseManifest_byte[]="\xef\xbb\xbf" "123\r\n\n999\n-\n  \t001\t\r\n";
    assert(!ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            file_job_call_x_int_val_cnst_plateMode_x, file_job_call_x_int_val_cnst_sixPoint_x, 0, false, true},
        loc_testJob_call_own_char_arr25_buffer_sparseManifest_byte));
    assert(!strcmp(loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[5]
                       .fld_job_call_own_char_ptr_encoding_codeText_byte,
               "YT|S1|123") &&
           !loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[6]
               .fld_job_call_own_char_ptr_encoding_codeText_byte);
    assert(!strcmp(loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[7]
                       .fld_job_call_own_char_ptr_encoding_codeText_byte,
               "YT|S1|999") &&
           !loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[8]
               .fld_job_call_own_char_ptr_encoding_codeText_byte);
    assert(!strcmp(loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[9]
                       .fld_job_call_own_char_ptr_encoding_codeText_byte,
               "YT|S1|001") &&
           !loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[10]
               .fld_job_call_own_char_ptr_encoding_codeText_byte);
    ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    char loc_testJob_call_own_char_arr47_buffer_fullManifest_byte[]="20260088\n01\n02\n03\n04\n05\n06\n07\n08\n09\n10\n11\n12\r\n";
    assert(!ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            file_job_call_x_int_val_cnst_plateMode_x, file_job_call_x_int_val_cnst_twelvePointCombined_x, 0, true, false},
        loc_testJob_call_own_char_arr47_buffer_fullManifest_byte));
    assert(!strcmp(loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[4]
                       .fld_job_call_own_char_ptr_encoding_codeText_byte,
        "YT|GW|20260088"));
    assert(!strcmp(loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[11]
                       .fld_job_call_own_char_ptr_encoding_codeText_byte,
        "YT|S2|07"));
    assert(!strcmp(loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[16]
                       .fld_job_call_own_char_ptr_encoding_codeText_byte,
        "YT|S3|12"));
    ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    char loc_testJob_call_own_char_arr3_buffer_singleIdentifier_byte[]="01";
    assert(!ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            .fld_job_call_x_int_val_setting_labelMode_x = file_job_call_x_int_val_cnst_plateMode_x,
            .fld_job_call_x_int_val_idx_templateIndex_elem = file_job_call_x_int_val_cnst_threePointCable_x},
        loc_testJob_call_own_char_arr3_buffer_singleIdentifier_byte));
    assert(!strcmp(loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[5]
                       .fld_job_call_own_char_ptr_encoding_codeText_byte,
        "YT|S2|01"));
    ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    assert(!ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            .fld_job_call_x_int_val_setting_labelMode_x = file_job_call_x_int_val_cnst_plateMode_x,
            .fld_job_call_x_int_val_idx_templateIndex_elem = file_job_call_x_int_val_cnst_twelvePointContact_x},
        loc_testJob_call_own_char_arr3_buffer_singleIdentifier_byte));
    assert(!strcmp(loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[5]
                       .fld_job_call_own_char_ptr_encoding_codeText_byte,
        "YT|S1|01"));
    ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    char loc_testJob_call_own_char_arr48_buffer_mixedManifest_byte[]="YT|GW|20260088|3A\n-\n \t\nYT|S1|260A1B2C0001|7F\n13";
    assert(!ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            file_job_call_x_int_val_cnst_deviceMode_x, file_job_call_x_int_val_cnst_threePointCable_x, 2, false, false},
        loc_testJob_call_own_char_arr48_buffer_mixedManifest_byte));
    assert(loc_testJob_call_x_job_val_res_job_x.fld_job_call_x_size_val_cnt_codeCount_elem == 3 &&
           !strcmp(loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[1]
                       .fld_job_call_own_char_ptr_encoding_codeText_byte,
               "YT|S1|260A1B2C0001|7F"));
    assert(!strcmp(loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[2]
                       .fld_job_call_own_char_ptr_encoding_codeText_byte,
        "YT|S3|13"));
    ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    char loc_testJob_call_own_char_arr1_buffer_markerInput_byte[]="";
    assert(!ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            .fld_job_call_x_int_val_setting_labelMode_x = file_job_call_x_int_val_cnst_markerMode_x},
        loc_testJob_call_own_char_arr1_buffer_markerInput_byte));
    assert(loc_testJob_call_x_job_val_res_job_x.fld_job_call_x_size_val_cnt_codeCount_elem == 4);
    ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    for(int loc_testJob_call_x_int_val_idx_faultIndex_elem = 1; loc_testJob_call_x_int_val_idx_faultIndex_elem <= 2;
        loc_testJob_call_x_int_val_idx_faultIndex_elem++) {
        int_testJob_call_x_int_val_res_allocationFailureStage_x=loc_testJob_call_x_int_val_idx_faultIndex_elem;
        assert(ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
            (file_job_call_x_recConfiguration_val_als_configuration_x){
                .fld_job_call_x_int_val_setting_labelMode_x = file_job_call_x_int_val_cnst_markerMode_x},
            loc_testJob_call_own_char_arr1_buffer_markerInput_byte));
        assert(!int_testJob_call_x_int_val_res_allocationFailureStage_x);
        ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    }
    char loc_testJob_call_own_char_arr8_buffer_oversizeManifest_byte[]="A\nB\nC\nD";
    assert(ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            .fld_job_call_x_int_val_setting_labelMode_x = file_job_call_x_int_val_cnst_plateMode_x,
            .fld_job_call_x_int_val_idx_templateIndex_elem = file_job_call_x_int_val_cnst_threePointCable_x},
        loc_testJob_call_own_char_arr8_buffer_oversizeManifest_byte));
    ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    assert(ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            .fld_job_call_x_int_val_setting_labelMode_x = file_job_call_x_int_val_cnst_deviceMode_x},
        loc_testJob_call_own_char_arr1_buffer_markerInput_byte));
    ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    assert(!ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            .fld_job_call_x_int_val_setting_labelMode_x = file_job_call_x_int_val_cnst_plateMode_x},
        loc_testJob_call_own_char_arr1_buffer_markerInput_byte));
    ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    char loc_testJob_call_own_char_arr2_buffer_emptySlot_byte[] = "-";
    assert(ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            .fld_job_call_x_int_val_setting_labelMode_x = file_job_call_x_int_val_cnst_deviceMode_x},
        loc_testJob_call_own_char_arr2_buffer_emptySlot_byte));
    ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    char loc_testJob_call_own_char_arr3920_buffer_oversizePayload_byte[file_job_call_x_int_val_cnst_maximumCodeLength_byte + 2];
    memset(loc_testJob_call_own_char_arr3920_buffer_oversizePayload_byte,
        'A',
        sizeof loc_testJob_call_own_char_arr3920_buffer_oversizePayload_byte - 1);
    loc_testJob_call_own_char_arr3920_buffer_oversizePayload_byte[sizeof loc_testJob_call_own_char_arr3920_buffer_oversizePayload_byte -
                                                                  1] = 0;
    assert(ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            .fld_job_call_x_int_val_setting_labelMode_x = file_job_call_x_int_val_cnst_deviceMode_x},
        loc_testJob_call_own_char_arr3920_buffer_oversizePayload_byte));
    ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    assert(ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            .fld_job_call_x_int_val_setting_labelMode_x = file_job_call_x_int_val_cnst_markerMode_x,
            .fld_job_call_bor_char_ptrC_setting_cabinetModel_byte = loc_testJob_call_own_char_arr3920_buffer_oversizePayload_byte},
        loc_testJob_call_own_char_arr1_buffer_markerInput_byte));
    ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    for(int loc_testJob_call_x_int_val_idx_faceIndex_elem = 0; loc_testJob_call_x_int_val_idx_faceIndex_elem < 2;
        ++loc_testJob_call_x_int_val_idx_faceIndex_elem) {
        assert(!ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
            (file_job_call_x_recConfiguration_val_als_configuration_x){
                .fld_job_call_x_int_val_setting_labelMode_x = file_job_call_x_int_val_cnst_markerMode_x,
                .fld_job_call_x_int_val_idx_templateIndex_elem = loc_testJob_call_x_int_val_idx_faceIndex_elem
                    ? file_job_call_x_int_val_cnst_backLayout_x : file_job_call_x_int_val_cnst_frontLayout_x,
                .fld_job_call_x_bool_val_flag_hasEnhancedCorrection_x = loc_testJob_call_x_int_val_idx_faceIndex_elem != 0},
            loc_testJob_call_own_char_arr1_buffer_markerInput_byte));
        assert(!strcmp(loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[2]
                           .fld_job_call_own_char_ptr_encoding_codeText_byte,
            loc_testJob_call_x_int_val_idx_faceIndex_elem ? "MBBR" : "MFBR"));
        assert(loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[2]
                  .fld_job_call_own_uChr_arr3918_buffer_moduleBuffer_byte[0] == 21);
        ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    }
    assert(!ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            .fld_job_call_x_int_val_setting_labelMode_x = file_job_call_x_int_val_cnst_markerMode_x,
            .fld_job_call_bor_char_ptrC_setting_cabinetModel_byte = "A:01"},
        loc_testJob_call_own_char_arr1_buffer_markerInput_byte));
    assert(!strcmp(loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[2]
                       .fld_job_call_own_char_ptr_encoding_codeText_byte,
        "V3:BR:4:A:01"));
    ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    assert(!ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            .fld_job_call_x_int_val_setting_labelMode_x = file_job_call_x_int_val_cnst_markerMode_x,
            .fld_job_call_bor_char_ptrC_setting_cabinetModel_byte = ""},
        loc_testJob_call_own_char_arr1_buffer_markerInput_byte));
    assert(!strcmp(loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[2]
                       .fld_job_call_own_char_ptr_encoding_codeText_byte,
        ext_job_any_bor_char_arr4CPtrC_cnst_cornerPayload_elem[2]));
    ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    assert(!ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            .fld_job_call_x_int_val_setting_labelMode_x = file_job_call_x_int_val_cnst_markerMode_x,
            .fld_job_call_bor_char_ptrC_setting_cabinetModel_byte = "柜:1",
            .fld_job_call_bor_char_ptrC_setting_extraPayload_byte = ":A:B"},
        loc_testJob_call_own_char_arr1_buffer_markerInput_byte));
    assert(!strcmp(loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[1]
                       .fld_job_call_own_char_ptr_encoding_codeText_byte,
               "V3:TR:5:柜:1:A:B") &&
           loc_testJob_call_x_job_val_res_job_x.fld_job_call_own_matrixCode_ptr_job_codeArray_elem[1]
                   .fld_job_call_own_uChr_arr3918_buffer_moduleBuffer_byte[0] == 29);
    ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    assert(ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            .fld_job_call_x_int_val_setting_labelMode_x = file_job_call_x_int_val_cnst_markerMode_x,
            .fld_job_call_bor_char_ptrC_setting_extraPayload_byte = "X"},
        loc_testJob_call_own_char_arr1_buffer_markerInput_byte));
    ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    int_testJob_call_x_int_val_res_allocationFailureStage_x=3;
    assert(ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            .fld_job_call_x_int_val_setting_labelMode_x = file_job_call_x_int_val_cnst_markerMode_x,
            .fld_job_call_bor_char_ptrC_setting_cabinetModel_byte = "A",
            .fld_job_call_bor_char_ptrC_setting_extraPayload_byte = ""},
        loc_testJob_call_own_char_arr1_buffer_markerInput_byte));
    assert(!int_testJob_call_x_int_val_res_allocationFailureStage_x);
    ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    loc_testJob_call_own_char_arr3920_buffer_oversizePayload_byte[2400] = 0;
    assert(ext_job_call_create_job_x_bor_wChrPtrC_elem(&loc_testJob_call_x_job_val_res_job_x,
        (file_job_call_x_recConfiguration_val_als_configuration_x){
            .fld_job_call_x_int_val_setting_labelMode_x = file_job_call_x_int_val_cnst_deviceMode_x},
        loc_testJob_call_own_char_arr3920_buffer_oversizePayload_byte));
    ext_job_call_release_job_x_x_void_x(&loc_testJob_call_x_job_val_res_job_x);
    assert(!encode(0, 0) && !encode(file_job_call_x_int_val_cnst_maximumCodeLength_byte + 1, 1) &&
           !encode(file_job_call_x_int_val_cnst_maximumCodeLength_byte, 1));
    return 0;
}
