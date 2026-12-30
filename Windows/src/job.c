#include "job.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *const ext_job_any_bor_char_arr4CPtrC_cnst_cornerPayload_elem[] = {
    "MOLD|12P_V1|TL", "MOLD|12P_V1|TR", "MOLD|12P_V1|BR", "MOLD|12P_V1|BL"};
const char *const ext_job_any_bor_char_arr6CPtrC_cnst_deviceType_elem[]={"S1","S2","S3","S4","GW",NULL};
const int ext_job_any_x_int_arr9C_cnt_templateSlotCount_elem[file_job_call_x_int_val_cnst_layoutCount_elem]={3,3,6,9,12,12,3,6,12,16,24};

void ext_job_call_release_job_x_x_void_x(file_job_call_x_recJob_val_als_job_x *prm_job_call_bor_job_ptr_io_job_x){
    for(size_t loc_job_call_x_size_val_idx_codeIndex_elem = 0;
        loc_job_call_x_size_val_idx_codeIndex_elem < prm_job_call_bor_job_ptr_io_job_x->fld_job_call_x_size_val_cnt_codeCount_elem;
        loc_job_call_x_size_val_idx_codeIndex_elem++)
        free(prm_job_call_bor_job_ptr_io_job_x
                ->fld_job_call_own_matrixCode_ptr_job_codeArray_elem[loc_job_call_x_size_val_idx_codeIndex_elem]
                .fld_job_call_own_char_ptr_encoding_codeText_byte);
    free(prm_job_call_bor_job_ptr_io_job_x->fld_job_call_own_matrixCode_ptr_job_codeArray_elem);
    for(int loc_job_call_x_int_val_idx_sensorIndex_elem = 0;
        loc_job_call_x_int_val_idx_sensorIndex_elem <
        file_job_call_x_int_val_cnst_trayRowCount_row * file_job_call_x_int_val_cnst_phaseCount_elem;
        loc_job_call_x_int_val_idx_sensorIndex_elem++)
        free(prm_job_call_bor_job_ptr_io_job_x
                ->fld_job_call_own_wChr_arr12Ptr_buffer_installationPosition_elem[loc_job_call_x_int_val_idx_sensorIndex_elem]);
    free(prm_job_call_bor_job_ptr_io_job_x->fld_job_call_own_char_ptr_job_cabinetModel_byte);
    *prm_job_call_bor_job_ptr_io_job_x=(file_job_call_x_recJob_val_als_job_x){0};
}

static const wchar_t *int_job_call_encode_deviceCode_x_bor_wChrPtrC_elem(
    file_job_call_x_recMatrixCode_val_als_matrixCode_x *prm_job_call_bor_matrixCode_ptr_out_destinationCode_x,
    const char *prm_job_call_bor_char_ptrC_in_manifestRow_byte,
    const char *prm_job_call_bor_char_ptrC_in_deviceType_byte,
    bool prm_job_call_x_bool_val_flag_hasEnhancedCorrection_x,
    unsigned prm_job_call_x_uint_val_cfg_markerMode_x) {
    if (!*prm_job_call_bor_char_ptrC_in_manifestRow_byte || !strcmp(prm_job_call_bor_char_ptrC_in_manifestRow_byte,"-")) return NULL;
    if (strpbrk(prm_job_call_bor_char_ptrC_in_manifestRow_byte,"|{:/")) prm_job_call_bor_char_ptrC_in_deviceType_byte=NULL;
    size_t loc_job_call_x_size_val_len_length_byte=strlen(prm_job_call_bor_char_ptrC_in_manifestRow_byte);
    if (loc_job_call_x_size_val_len_length_byte>file_job_call_x_int_val_cnst_maximumCodeLength_byte) return L"超过二维码容量";
    size_t loc_job_call_x_size_val_cap_capacity_byte =
        loc_job_call_x_size_val_len_length_byte + 1 + (prm_job_call_bor_char_ptrC_in_deviceType_byte ? 6 : 0);
    prm_job_call_bor_matrixCode_ptr_out_destinationCode_x->fld_job_call_own_char_ptr_encoding_codeText_byte =
        malloc(loc_job_call_x_size_val_cap_capacity_byte);
    if (!prm_job_call_bor_matrixCode_ptr_out_destinationCode_x->fld_job_call_own_char_ptr_encoding_codeText_byte) return L"内存不足";
    if(prm_job_call_bor_char_ptrC_in_deviceType_byte)
        snprintf(prm_job_call_bor_matrixCode_ptr_out_destinationCode_x->fld_job_call_own_char_ptr_encoding_codeText_byte,
            loc_job_call_x_size_val_cap_capacity_byte,
            "YT|%s|%s",
            prm_job_call_bor_char_ptrC_in_deviceType_byte,
            prm_job_call_bor_char_ptrC_in_manifestRow_byte);
    else
        memcpy(prm_job_call_bor_matrixCode_ptr_out_destinationCode_x->fld_job_call_own_char_ptr_encoding_codeText_byte,
            prm_job_call_bor_char_ptrC_in_manifestRow_byte,
            loc_job_call_x_size_val_cap_capacity_byte);
    return ext_encoding_call_encode_matrixCode_x_x_bool_x(
               prm_job_call_bor_matrixCode_ptr_out_destinationCode_x->fld_job_call_own_uChr_arr3918_buffer_moduleBuffer_byte,
               prm_job_call_bor_matrixCode_ptr_out_destinationCode_x->fld_job_call_own_char_ptr_encoding_codeText_byte,
               prm_job_call_x_bool_val_flag_hasEnhancedCorrection_x,
               prm_job_call_x_uint_val_cfg_markerMode_x)
               ? NULL
               : L"无法编码，请检查数据长度";
}

/* V3 counts UTF-8 model bytes before the optional shared tray data. */
static const wchar_t *int_job_call_create_cornerMarker_x_bor_wChrPtrC_elem(
    file_job_call_x_recJob_val_als_job_x *prm_job_call_bor_job_ptr_io_job_x,
    file_job_call_x_recConfiguration_val_als_configuration_x prm_job_call_x_configuration_val_cfg_configuration_x) {
    const int loc_job_call_x_int_val_idx_layoutIndex_elem = prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_templateIndex_elem;
    const char *loc_job_call_bor_char_ptrC_res_cabinetModel_byte =
        prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_bor_char_ptrC_setting_cabinetModel_byte;
    const char *loc_job_call_bor_char_ptrC_res_additionalPayload_byte =
        prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_bor_char_ptrC_setting_extraPayload_byte;
    bool loc_job_call_x_bool_val_flag_hasAdditionalPayload_x =
        loc_job_call_bor_char_ptrC_res_additionalPayload_byte && *loc_job_call_bor_char_ptrC_res_additionalPayload_byte;
    if(loc_job_call_bor_char_ptrC_res_cabinetModel_byte && *loc_job_call_bor_char_ptrC_res_cabinetModel_byte){
        prm_job_call_bor_job_ptr_io_job_x->fld_job_call_own_char_ptr_job_cabinetModel_byte =
            _strdup(loc_job_call_bor_char_ptrC_res_cabinetModel_byte);
        if(!prm_job_call_bor_job_ptr_io_job_x->fld_job_call_own_char_ptr_job_cabinetModel_byte)return L"内存不足";
    }else if(loc_job_call_x_bool_val_flag_hasAdditionalPayload_x)return L"请填写柜型";
    for(int loc_job_call_x_int_val_idx_cornerIndex_elem = 0;
        loc_job_call_x_int_val_idx_cornerIndex_elem < file_job_call_x_int_val_cnst_cornerCount_elem;
        loc_job_call_x_int_val_idx_cornerIndex_elem++) {
        char loc_job_call_own_char_arr3919_buffer_cornerPayload_byte[file_job_call_x_int_val_cnst_maximumCodeLength_byte+1];
        const char *loc_job_call_bor_char_ptrC_res_markerText_byte =
            ext_job_any_bor_char_arr4CPtrC_cnst_cornerPayload_elem[loc_job_call_x_int_val_idx_cornerIndex_elem];
        if(int_job_call_is_dualFace_x_x_bool_x(loc_job_call_x_int_val_idx_layoutIndex_elem)){
            snprintf(loc_job_call_own_char_arr3919_buffer_cornerPayload_byte, sizeof loc_job_call_own_char_arr3919_buffer_cornerPayload_byte,
                "M%c%s", loc_job_call_x_int_val_idx_layoutIndex_elem == file_job_call_x_int_val_cnst_frontLayout_x ? 'F' : 'B',
                loc_job_call_bor_char_ptrC_res_markerText_byte + sizeof("MOLD|12P_V1|")-1);
            loc_job_call_bor_char_ptrC_res_markerText_byte = loc_job_call_own_char_arr3919_buffer_cornerPayload_byte;
        }else if(prm_job_call_bor_job_ptr_io_job_x->fld_job_call_own_char_ptr_job_cabinetModel_byte){
            loc_job_call_bor_char_ptrC_res_markerText_byte+=sizeof("MOLD|12P_V1|")-1;
            int loc_job_call_x_int_val_len_payloadLength_byte =
                snprintf(loc_job_call_own_char_arr3919_buffer_cornerPayload_byte,
                    sizeof loc_job_call_own_char_arr3919_buffer_cornerPayload_byte,
                    "V3:%s:%zu:%s%s",
                    loc_job_call_bor_char_ptrC_res_markerText_byte,
                    strlen(loc_job_call_bor_char_ptrC_res_cabinetModel_byte),
                    loc_job_call_bor_char_ptrC_res_cabinetModel_byte,
                    loc_job_call_x_bool_val_flag_hasAdditionalPayload_x ? loc_job_call_bor_char_ptrC_res_additionalPayload_byte : "");
            if((unsigned)loc_job_call_x_int_val_len_payloadLength_byte > file_job_call_x_int_val_cnst_maximumCodeLength_byte)
                return L"定位码超过二维码容量";
            loc_job_call_bor_char_ptrC_res_markerText_byte=loc_job_call_own_char_arr3919_buffer_cornerPayload_byte;
        }
        const wchar_t *loc_job_call_bor_wChr_ptrC_err_errorMessage_elem = int_job_call_encode_deviceCode_x_bor_wChrPtrC_elem(
            prm_job_call_bor_job_ptr_io_job_x->fld_job_call_own_matrixCode_ptr_job_codeArray_elem +
                prm_job_call_bor_job_ptr_io_job_x->fld_job_call_x_size_val_cnt_codeCount_elem++,
            loc_job_call_bor_char_ptrC_res_markerText_byte,
            NULL,
            prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_bool_val_flag_hasEnhancedCorrection_x,
            int_job_call_is_dualFace_x_x_bool_x(loc_job_call_x_int_val_idx_layoutIndex_elem) ? 2u :
                (unsigned)(prm_job_call_bor_job_ptr_io_job_x->fld_job_call_own_char_ptr_job_cabinetModel_byte != NULL));
        if(loc_job_call_bor_wChr_ptrC_err_errorMessage_elem)return loc_job_call_bor_wChr_ptrC_err_errorMessage_elem;
    }
    return NULL;
}

/* Only the structured list escapes literal percent and tab, once. */
static void int_job_call_decode_escapedField_inPl_x_void_x(char *prm_job_call_bor_char_ptr_io_escapedField_byte){
    char *loc_job_call_bor_char_ptr_res_writeCursor_byte=prm_job_call_bor_char_ptr_io_escapedField_byte;
    while(*prm_job_call_bor_char_ptr_io_escapedField_byte){
        if(!strncmp(prm_job_call_bor_char_ptr_io_escapedField_byte,"%09",3)){
            *loc_job_call_bor_char_ptr_res_writeCursor_byte++='\t';
            prm_job_call_bor_char_ptr_io_escapedField_byte+=3;
        }else if(!strncmp(prm_job_call_bor_char_ptr_io_escapedField_byte,"%25",3)){
            *loc_job_call_bor_char_ptr_res_writeCursor_byte++='%';
            prm_job_call_bor_char_ptr_io_escapedField_byte+=3;
        }else *loc_job_call_bor_char_ptr_res_writeCursor_byte++=*prm_job_call_bor_char_ptr_io_escapedField_byte++;
    }
    *loc_job_call_bor_char_ptr_res_writeCursor_byte=0;
}

/* Negative slot denotes the separate gateway row. */
static const wchar_t *int_job_call_parse_manifestRow_x_bor_wChrPtrC_elem(char **prm_job_call_bor_char_ptrPtr_io_deviceIdentifier_byte,
    int prm_job_call_x_int_val_idx_slotIndex_elem,
    bool prm_job_call_x_bool_val_flag_hasCollector_x,
    wchar_t **prm_job_call_bor_wChr_ptrPtr_out_positionCaption_elem) {
    char loc_job_call_own_char_arr3_buffer_slotName_byte[] = {
        'A' + prm_job_call_x_int_val_idx_slotIndex_elem % file_job_call_x_int_val_cnst_phaseCount_elem,
        '1' + prm_job_call_x_int_val_idx_slotIndex_elem / file_job_call_x_int_val_cnst_phaseCount_elem,
        0};
    const char *loc_job_call_bor_char_ptrC_res_slotKey_byte = prm_job_call_x_int_val_idx_slotIndex_elem < 0
                                                                  ? (prm_job_call_x_bool_val_flag_hasCollector_x ? "GW" : "-")
                                                                  : loc_job_call_own_char_arr3_buffer_slotName_byte;
    char *loc_job_call_bor_char_ptr_res_separator_byte=strchr(*prm_job_call_bor_char_ptrPtr_io_deviceIdentifier_byte,'\t');
    if(!loc_job_call_bor_char_ptr_res_separator_byte)return L"请核对自定义清单列";
    *loc_job_call_bor_char_ptr_res_separator_byte++=0;
    if(strcmp(*prm_job_call_bor_char_ptrPtr_io_deviceIdentifier_byte, loc_job_call_bor_char_ptrC_res_slotKey_byte))
        return L"请核对槽位顺序和采集器选项";
    *prm_job_call_bor_char_ptrPtr_io_deviceIdentifier_byte=loc_job_call_bor_char_ptr_res_separator_byte;
    loc_job_call_bor_char_ptr_res_separator_byte=strchr(*prm_job_call_bor_char_ptrPtr_io_deviceIdentifier_byte,'\t');
    if(!loc_job_call_bor_char_ptr_res_separator_byte)return L"请核对自定义清单列";
    *loc_job_call_bor_char_ptr_res_separator_byte++=0;
    loc_job_call_bor_char_ptr_res_separator_byte[strcspn(loc_job_call_bor_char_ptr_res_separator_byte,"\r")]=0;
    if(strchr(loc_job_call_bor_char_ptr_res_separator_byte,'\t'))return L"请核对自定义清单列";
    int_job_call_decode_escapedField_inPl_x_void_x(*prm_job_call_bor_char_ptrPtr_io_deviceIdentifier_byte);
    if(prm_job_call_x_int_val_idx_slotIndex_elem < 0)
        return (*loc_job_call_bor_char_ptr_res_separator_byte ||
                   (!prm_job_call_x_bool_val_flag_hasCollector_x && **prm_job_call_bor_char_ptrPtr_io_deviceIdentifier_byte))
                   ? L"请核对采集器行"
                   : NULL;
    if(!*loc_job_call_bor_char_ptr_res_separator_byte)return NULL;
    int_job_call_decode_escapedField_inPl_x_void_x(loc_job_call_bor_char_ptr_res_separator_byte);
    int loc_job_call_x_int_val_len_captionLength_elem =
        MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, loc_job_call_bor_char_ptr_res_separator_byte, -1, NULL, 0);
    if(!loc_job_call_x_int_val_len_captionLength_elem)return L"请使用 UTF-8 清单";
    *prm_job_call_bor_wChr_ptrPtr_out_positionCaption_elem =
        malloc((size_t)loc_job_call_x_int_val_len_captionLength_elem * sizeof(wchar_t));
    if(!*prm_job_call_bor_wChr_ptrPtr_out_positionCaption_elem)return L"内存不足";
    MultiByteToWideChar(CP_UTF8,
        MB_ERR_INVALID_CHARS,
        loc_job_call_bor_char_ptr_res_separator_byte,
        -1,
        *prm_job_call_bor_wChr_ptrPtr_out_positionCaption_elem,
        loc_job_call_x_int_val_len_captionLength_elem);
    return NULL;
}

/* Consume mutable UTF-8. Empty lines in a tray retain physical positions. */
const wchar_t *ext_job_call_create_job_x_bor_wChrPtrC_elem(file_job_call_x_recJob_val_als_job_x *prm_job_call_bor_job_ptr_out_job_x,
    file_job_call_x_recConfiguration_val_als_configuration_x prm_job_call_x_configuration_val_cfg_configuration_x,
    char *prm_job_call_bor_char_ptr_io_manifestText_byte) {
    if(prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x == file_job_call_x_int_val_cnst_deviceMode_x) prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_templateIndex_elem = 0;
    const int loc_job_call_x_int_val_idx_layoutIndex_elem = prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_templateIndex_elem;
    if (int_job_call_is_dualFace_x_x_bool_x(loc_job_call_x_int_val_idx_layoutIndex_elem) && prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x != file_job_call_x_int_val_cnst_deviceMode_x) {
        prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_bool_val_flag_hasCollector_x = false;
        prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_bor_char_ptrC_setting_cabinetModel_byte = NULL;
        prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_bor_char_ptrC_setting_extraPayload_byte = NULL;
    }
    *prm_job_call_bor_job_ptr_out_job_x = (file_job_call_x_recJob_val_als_job_x){
        .fld_job_call_x_configuration_val_cfg_configuration_x = prm_job_call_x_configuration_val_cfg_configuration_x};
    prm_job_call_bor_job_ptr_out_job_x->fld_job_call_x_configuration_val_cfg_configuration_x
        .fld_job_call_bor_char_ptrC_setting_cabinetModel_byte = NULL;
    prm_job_call_bor_job_ptr_out_job_x->fld_job_call_x_configuration_val_cfg_configuration_x
        .fld_job_call_bor_char_ptrC_setting_extraPayload_byte = NULL;
    if (!strncmp(prm_job_call_bor_char_ptr_io_manifestText_byte,"\xef\xbb\xbf",3)) prm_job_call_bor_char_ptr_io_manifestText_byte+=3;
    size_t loc_job_call_x_size_val_len_lineLength_byte=strlen(prm_job_call_bor_char_ptr_io_manifestText_byte);
    static const char loc_job_call_x_char_arr29C_buffer_columnHeader_byte[]="槽位\t设备ID\t安装位置";
    bool loc_job_call_x_bool_val_flag_isStructuredManifest_x =
        prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x ==
            file_job_call_x_int_val_cnst_plateMode_x &&
        prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_templateIndex_elem ==
            file_job_call_x_int_val_cnst_customLayout_x &&
        !strncmp(prm_job_call_bor_char_ptr_io_manifestText_byte,
            loc_job_call_x_char_arr29C_buffer_columnHeader_byte,
            sizeof loc_job_call_x_char_arr29C_buffer_columnHeader_byte - 1) &&
        (prm_job_call_bor_char_ptr_io_manifestText_byte[sizeof loc_job_call_x_char_arr29C_buffer_columnHeader_byte - 1] == '\n' ||
            !strncmp(prm_job_call_bor_char_ptr_io_manifestText_byte + sizeof loc_job_call_x_char_arr29C_buffer_columnHeader_byte - 1,
                "\r\n",
                2));
    while(loc_job_call_x_size_val_len_lineLength_byte &&
          strchr(loc_job_call_x_bool_val_flag_isStructuredManifest_x ? "\r\n" : " \t\r\n",
              prm_job_call_bor_char_ptr_io_manifestText_byte[loc_job_call_x_size_val_len_lineLength_byte - 1]))
        prm_job_call_bor_char_ptr_io_manifestText_byte[--loc_job_call_x_size_val_len_lineLength_byte] = 0;
    size_t loc_job_call_x_size_val_cnt_lineCount_row=(loc_job_call_x_size_val_len_lineLength_byte>0);
    for(const char *loc_job_call_bor_char_ptrC_res_readCursor_byte = prm_job_call_bor_char_ptr_io_manifestText_byte;
        *loc_job_call_bor_char_ptrC_res_readCursor_byte;
        loc_job_call_bor_char_ptrC_res_readCursor_byte++)
        loc_job_call_x_size_val_cnt_lineCount_row += *loc_job_call_bor_char_ptrC_res_readCursor_byte == '\n';
    if(loc_job_call_x_bool_val_flag_isStructuredManifest_x){
        if(loc_job_call_x_size_val_cnt_lineCount_row !=
            2 + file_job_call_x_int_val_cnst_trayRowCount_row * file_job_call_x_int_val_cnst_phaseCount_elem)
            return L"请核对自定义清单行数";
        prm_job_call_bor_char_ptr_io_manifestText_byte=strchr(prm_job_call_bor_char_ptr_io_manifestText_byte,'\n')+1;
        loc_job_call_x_size_val_cnt_lineCount_row--;
    }
    if(prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x ==
        file_job_call_x_int_val_cnst_markerMode_x)
        loc_job_call_x_size_val_cnt_lineCount_row = 4;
    if(prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x ==
            file_job_call_x_int_val_cnst_plateMode_x &&
        !loc_job_call_x_bool_val_flag_isStructuredManifest_x &&
        loc_job_call_x_size_val_cnt_lineCount_row >
            (size_t)(ext_job_any_x_int_arr9C_cnt_templateSlotCount_elem[prm_job_call_x_configuration_val_cfg_configuration_x
                             .fld_job_call_x_int_val_idx_templateIndex_elem] +
                     prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_bool_val_flag_hasCollector_x))
        return L"数据行数超过所选槽位，请核对模板和主机";
    if(!loc_job_call_x_size_val_cnt_lineCount_row &&
        prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x !=
            file_job_call_x_int_val_cnst_plateMode_x)
        return L"请输入设备 ID";
    size_t loc_job_call_x_size_val_cap_codeCapacity_elem =
        prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x ==
                file_job_call_x_int_val_cnst_plateMode_x
            ? (size_t)(int_job_call_is_dualFace_x_x_bool_x(loc_job_call_x_int_val_idx_layoutIndex_elem) ? file_job_call_x_int_val_cnst_firstSensorIndex_elem + ext_job_any_x_int_arr9C_cnt_templateSlotCount_elem[loc_job_call_x_int_val_idx_layoutIndex_elem] : file_job_call_x_int_val_cnst_trayCodeCount_elem)
            : loc_job_call_x_size_val_cnt_lineCount_row;
    prm_job_call_bor_job_ptr_out_job_x->fld_job_call_own_matrixCode_ptr_job_codeArray_elem =
        calloc(loc_job_call_x_size_val_cap_codeCapacity_elem, sizeof(file_job_call_x_recMatrixCode_val_als_matrixCode_x));
    if (!prm_job_call_bor_job_ptr_out_job_x->fld_job_call_own_matrixCode_ptr_job_codeArray_elem) return L"内存不足";
    const wchar_t *loc_job_call_bor_wChr_ptrC_err_errorMessage_elem=NULL;
    if(prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x !=
        file_job_call_x_int_val_cnst_deviceMode_x) {
        loc_job_call_bor_wChr_ptrC_err_errorMessage_elem = int_job_call_create_cornerMarker_x_bor_wChrPtrC_elem(
            prm_job_call_bor_job_ptr_out_job_x, prm_job_call_x_configuration_val_cfg_configuration_x);
        if(loc_job_call_bor_wChr_ptrC_err_errorMessage_elem)return loc_job_call_bor_wChr_ptrC_err_errorMessage_elem;
        if(prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x ==
            file_job_call_x_int_val_cnst_markerMode_x)
            return NULL;
        prm_job_call_bor_job_ptr_out_job_x->fld_job_call_x_size_val_cnt_codeCount_elem=loc_job_call_x_size_val_cap_codeCapacity_elem;
    }
    for(size_t loc_job_call_x_size_val_idx_lineIndex_row = 0;
        loc_job_call_x_size_val_idx_lineIndex_row < loc_job_call_x_size_val_cnt_lineCount_row;
        loc_job_call_x_size_val_idx_lineIndex_row++) {
        char *loc_job_call_bor_char_ptr_res_manifestRow_byte=prm_job_call_bor_char_ptr_io_manifestText_byte;
        prm_job_call_bor_char_ptr_io_manifestText_byte=strchr(loc_job_call_bor_char_ptr_res_manifestRow_byte,'\n');
        if(prm_job_call_bor_char_ptr_io_manifestText_byte)*prm_job_call_bor_char_ptr_io_manifestText_byte++=0;
        if(loc_job_call_x_bool_val_flag_isStructuredManifest_x){
            loc_job_call_bor_wChr_ptrC_err_errorMessage_elem = int_job_call_parse_manifestRow_x_bor_wChrPtrC_elem(
                &loc_job_call_bor_char_ptr_res_manifestRow_byte,
                (int)loc_job_call_x_size_val_idx_lineIndex_row - 1,
                prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_bool_val_flag_hasCollector_x,
                loc_job_call_x_size_val_idx_lineIndex_row
                    ? &prm_job_call_bor_job_ptr_out_job_x
                          ->fld_job_call_own_wChr_arr12Ptr_buffer_installationPosition_elem[loc_job_call_x_size_val_idx_lineIndex_row -
                                                                                            1]
                    : NULL);
            if(loc_job_call_bor_wChr_ptrC_err_errorMessage_elem)return loc_job_call_bor_wChr_ptrC_err_errorMessage_elem;
            if(!loc_job_call_x_size_val_idx_lineIndex_row &&
                !prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_bool_val_flag_hasCollector_x)
                continue;
        }
        loc_job_call_bor_char_ptr_res_manifestRow_byte+=strspn(loc_job_call_bor_char_ptr_res_manifestRow_byte," \t\r");
        loc_job_call_x_size_val_len_lineLength_byte=strlen(loc_job_call_bor_char_ptr_res_manifestRow_byte);
        while(loc_job_call_x_size_val_len_lineLength_byte &&
              strchr(" \t\r", loc_job_call_bor_char_ptr_res_manifestRow_byte[loc_job_call_x_size_val_len_lineLength_byte - 1]))
            loc_job_call_bor_char_ptr_res_manifestRow_byte[--loc_job_call_x_size_val_len_lineLength_byte] = 0;
        const char *loc_job_call_bor_char_ptrC_res_deviceType_byte;
        size_t loc_job_call_x_size_val_idx_codeIndex_elem;
        if(prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x ==
            file_job_call_x_int_val_cnst_plateMode_x) {
            loc_job_call_x_size_val_idx_codeIndex_elem =
                loc_job_call_x_bool_val_flag_isStructuredManifest_x
                    ? file_job_call_x_int_val_cnst_collectorIndex_elem + loc_job_call_x_size_val_idx_lineIndex_row
                    : file_job_call_x_int_val_cnst_firstSensorIndex_elem + loc_job_call_x_size_val_idx_lineIndex_row -
                          prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_bool_val_flag_hasCollector_x;
            loc_job_call_bor_char_ptrC_res_deviceType_byte =
                loc_job_call_x_size_val_idx_codeIndex_elem == file_job_call_x_int_val_cnst_collectorIndex_elem
                    ? "GW"
                    : int_job_call_get_deviceType_x_bor_charPtrC_byte(
                          prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_templateIndex_elem,
                          (int)loc_job_call_x_size_val_idx_codeIndex_elem - file_job_call_x_int_val_cnst_firstSensorIndex_elem);
        } else {
            if(!*loc_job_call_bor_char_ptr_res_manifestRow_byte || !strcmp(loc_job_call_bor_char_ptr_res_manifestRow_byte, "-"))
                continue;
            loc_job_call_x_size_val_idx_codeIndex_elem=prm_job_call_bor_job_ptr_out_job_x->fld_job_call_x_size_val_cnt_codeCount_elem++;
            loc_job_call_bor_char_ptrC_res_deviceType_byte =
                ext_job_any_bor_char_arr6CPtrC_cnst_deviceType_elem[prm_job_call_x_configuration_val_cfg_configuration_x
                        .fld_job_call_x_int_val_idx_deviceTypeIndex_elem];
        }
        if (prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x == file_job_call_x_int_val_cnst_plateMode_x && int_job_call_is_dualFace_x_x_bool_x(loc_job_call_x_int_val_idx_layoutIndex_elem) &&
            !strncmp(loc_job_call_bor_char_ptr_res_manifestRow_byte,"YT|GW|",6)) return L"请单独制作采集器贴纸";
        /* The shape and optional specification describe the sticker, not its payload. */
        char *loc_job_call_bor_char_ptr_res_shapeSeparator_byte = strchr(loc_job_call_bor_char_ptr_res_manifestRow_byte, '\t');
        if (loc_job_call_bor_char_ptr_res_shapeSeparator_byte && !loc_job_call_x_bool_val_flag_isStructuredManifest_x) {
            static const char *const loc_job_call_bor_char_arr9PtrC_cnst_shapeName_elem[] = {
                "螺帽", "垫片", "L型垫片", "卡扣", "套环", "绝缘塞", "柔性标签", "螺母", "直垫片"};
            const char *loc_job_call_bor_char_ptrC_res_shapeName_byte = loc_job_call_bor_char_ptr_res_shapeSeparator_byte + 1;
            size_t loc_job_call_x_size_val_len_shapeName_byte = strcspn(loc_job_call_bor_char_ptrC_res_shapeName_byte, "\t");
            for (size_t loc_job_call_x_size_val_idx_shapeIndex_elem = 0;
                 loc_job_call_x_size_val_idx_shapeIndex_elem < sizeof loc_job_call_bor_char_arr9PtrC_cnst_shapeName_elem /
                     sizeof *loc_job_call_bor_char_arr9PtrC_cnst_shapeName_elem;
                 ++loc_job_call_x_size_val_idx_shapeIndex_elem) {
                const char *loc_job_call_bor_char_ptrC_res_shape_byte =
                    loc_job_call_bor_char_arr9PtrC_cnst_shapeName_elem[loc_job_call_x_size_val_idx_shapeIndex_elem];
                if (strlen(loc_job_call_bor_char_ptrC_res_shape_byte) != loc_job_call_x_size_val_len_shapeName_byte ||
                    memcmp(loc_job_call_bor_char_ptrC_res_shapeName_byte, loc_job_call_bor_char_ptrC_res_shape_byte,
                           loc_job_call_x_size_val_len_shapeName_byte)) continue;
                if (prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x ==
                        file_job_call_x_int_val_cnst_plateMode_x &&
                    int_job_call_is_dualFace_x_x_bool_x(loc_job_call_x_int_val_idx_layoutIndex_elem) &&
                    (loc_job_call_x_int_val_idx_layoutIndex_elem == file_job_call_x_int_val_cnst_backLayout_x) !=
                        (!strcmp(loc_job_call_bor_char_ptrC_res_shape_byte,"柔性标签"))) return L"请核对托盘面和传感器外形";
                *loc_job_call_bor_char_ptr_res_shapeSeparator_byte = 0;
                prm_job_call_bor_job_ptr_out_job_x->fld_job_call_own_matrixCode_ptr_job_codeArray_elem[
                    loc_job_call_x_size_val_idx_codeIndex_elem].clip = !strcmp(loc_job_call_bor_char_ptrC_res_shape_byte,"卡扣");
                break;
            }
        }
        prm_job_call_bor_job_ptr_out_job_x
            ->fld_job_call_own_matrixCode_ptr_job_codeArray_elem[loc_job_call_x_size_val_idx_codeIndex_elem]
            .fld_job_call_x_size_val_encoding_manifestLine_row = loc_job_call_x_size_val_idx_lineIndex_row + 1;
        loc_job_call_bor_wChr_ptrC_err_errorMessage_elem = int_job_call_encode_deviceCode_x_bor_wChrPtrC_elem(
            prm_job_call_bor_job_ptr_out_job_x->fld_job_call_own_matrixCode_ptr_job_codeArray_elem +
                loc_job_call_x_size_val_idx_codeIndex_elem,
            loc_job_call_bor_char_ptr_res_manifestRow_byte,
            loc_job_call_bor_char_ptrC_res_deviceType_byte,
            prm_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_bool_val_flag_hasEnhancedCorrection_x,
            false);
        if(loc_job_call_bor_wChr_ptrC_err_errorMessage_elem){
            prm_job_call_bor_job_ptr_out_job_x->fld_job_call_x_size_val_job_errorLine_row=loc_job_call_x_size_val_idx_lineIndex_row+1;
            return loc_job_call_bor_wChr_ptrC_err_errorMessage_elem;
        }
    }
    if(!prm_job_call_bor_job_ptr_out_job_x->fld_job_call_x_size_val_cnt_codeCount_elem)return L"请输入设备 ID";
    return NULL;
}
