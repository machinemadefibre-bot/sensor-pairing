#include "draw.h"
#include "label.h"
#include "factory.h"
#include <shellapi.h>
#include <stdlib.h>
#include <limits.h>

char *label_read(const wchar_t *prm_commandLine_call_bor_wChr_ptrC_in_filePath_elem){
    FILE *loc_commandLine_call_own_file_ptr_hdl_file_x=_wfopen(prm_commandLine_call_bor_wChr_ptrC_in_filePath_elem,L"rb");
    if(!loc_commandLine_call_own_file_ptr_hdl_file_x)return NULL;
    char *loc_commandLine_call_own_char_ptr_res_fileContent_byte=NULL;
    int64_t loc_commandLine_call_x_i64_val_len_length_byte = _fseeki64(loc_commandLine_call_own_file_ptr_hdl_file_x, 0, SEEK_END)
                                                                 ? -1
                                                                 : _ftelli64(loc_commandLine_call_own_file_ptr_hdl_file_x);
    if(loc_commandLine_call_x_i64_val_len_length_byte >= 0 && loc_commandLine_call_x_i64_val_len_length_byte < INT_MAX &&
        !_fseeki64(loc_commandLine_call_own_file_ptr_hdl_file_x, 0, SEEK_SET)) {
        loc_commandLine_call_own_char_ptr_res_fileContent_byte=malloc((size_t)loc_commandLine_call_x_i64_val_len_length_byte+1);
        if(loc_commandLine_call_own_char_ptr_res_fileContent_byte){
            size_t loc_commandLine_call_x_size_val_len_readLength_byte = fread(loc_commandLine_call_own_char_ptr_res_fileContent_byte,
                1,
                (size_t)loc_commandLine_call_x_i64_val_len_length_byte,
                loc_commandLine_call_own_file_ptr_hdl_file_x);
            loc_commandLine_call_own_char_ptr_res_fileContent_byte[loc_commandLine_call_x_size_val_len_readLength_byte]=0;
            if(loc_commandLine_call_x_size_val_len_readLength_byte != (size_t)loc_commandLine_call_x_i64_val_len_length_byte ||
                memchr(
                    loc_commandLine_call_own_char_ptr_res_fileContent_byte, 0, loc_commandLine_call_x_size_val_len_readLength_byte) ||
                !MultiByteToWideChar(
                    CP_UTF8, MB_ERR_INVALID_CHARS, loc_commandLine_call_own_char_ptr_res_fileContent_byte, -1, NULL, 0)) {
                free(loc_commandLine_call_own_char_ptr_res_fileContent_byte);
                loc_commandLine_call_own_char_ptr_res_fileContent_byte = NULL;
            }
        }
    }
    fclose(loc_commandLine_call_own_file_ptr_hdl_file_x);
    return loc_commandLine_call_own_char_ptr_res_fileContent_byte;
}

static int int_commandLine_call_process_command_x_x_int_x(int prm_commandLine_call_x_int_val_cnt_argumentCount_elem,
    wchar_t **prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem,
    bool prm_commandLine_call_x_bool_val_flag_shouldPrint_x,
    file_job_call_x_recJob_val_als_job_x *prm_commandLine_call_bor_job_ptr_io_job_x) {
    file_job_call_x_recConfiguration_val_als_configuration_x loc_commandLine_call_x_configuration_val_cfg_configuration_x={0};
    char loc_commandLine_call_own_char_arr3919_buffer_cabinetModel_byte[file_job_call_x_int_val_cnst_maximumCodeLength_byte+1];
    char loc_commandLine_call_own_char_arr3919_buffer_extraPayload_byte[file_job_call_x_int_val_cnst_maximumCodeLength_byte+1];
    if(prm_commandLine_call_x_int_val_cnt_argumentCount_elem >= 4 &&
        !_wcsicmp(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[2], L"--model")) {
        if(_wcsicmp(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[1], L"marks") &&
            _wcsicmp(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[1], L"plate"))
            return 2;
        if(!WideCharToMultiByte(CP_UTF8,
               WC_ERR_INVALID_CHARS,
               prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[3],
               -1,
               loc_commandLine_call_own_char_arr3919_buffer_cabinetModel_byte,
               sizeof loc_commandLine_call_own_char_arr3919_buffer_cabinetModel_byte,
               NULL,
               NULL))
            return 4;
        loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_bor_char_ptrC_setting_cabinetModel_byte =
            loc_commandLine_call_own_char_arr3919_buffer_cabinetModel_byte;
        prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[3]=prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[1];
        prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem+=2;
        prm_commandLine_call_x_int_val_cnt_argumentCount_elem-=2;
        if(prm_commandLine_call_x_int_val_cnt_argumentCount_elem >= 4 &&
            !_wcsicmp(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[2], L"--payload")) {
            if(!WideCharToMultiByte(CP_UTF8,
                   WC_ERR_INVALID_CHARS,
                   prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[3],
                   -1,
                   loc_commandLine_call_own_char_arr3919_buffer_extraPayload_byte,
                   sizeof loc_commandLine_call_own_char_arr3919_buffer_extraPayload_byte,
                   NULL,
                   NULL))
                return 4;
            loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_bor_char_ptrC_setting_extraPayload_byte =
                loc_commandLine_call_own_char_arr3919_buffer_extraPayload_byte;
            prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[3] =
                prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[1];
            prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem+=2;
            prm_commandLine_call_x_int_val_cnt_argumentCount_elem-=2;
        }
    }
    if(prm_commandLine_call_x_int_val_cnt_argumentCount_elem >= 3 && !_wcsicmp(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[1], L"marks") &&
       (!_wcsicmp(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[2],L"FRONT16") || !_wcsicmp(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[2],L"BACK24"))) {
        loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_templateIndex_elem = !_wcsicmp(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[2],L"FRONT16") ? file_job_call_x_int_val_cnst_frontLayout_x : file_job_call_x_int_val_cnst_backLayout_x;
        prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[2] = prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[1];
        prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem++;
        prm_commandLine_call_x_int_val_cnt_argumentCount_elem--;
    }
    int loc_commandLine_call_x_int_val_cnt_expectedArgumentCount_elem =
        prm_commandLine_call_x_int_val_cnt_argumentCount_elem >= 2 &&
                !_wcsicmp(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[1], L"marks")
            ? 2
            : 4;
    if(prm_commandLine_call_x_int_val_cnt_argumentCount_elem >
            loc_commandLine_call_x_int_val_cnt_expectedArgumentCount_elem + !prm_commandLine_call_x_bool_val_flag_shouldPrint_x &&
        (!_wcsicmp(
             prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[prm_commandLine_call_x_int_val_cnt_argumentCount_elem - 1],
             L"Q") ||
            !_wcsicmp(
                prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[prm_commandLine_call_x_int_val_cnt_argumentCount_elem - 1],
                L"M"))) {
        loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_bool_val_flag_hasEnhancedCorrection_x = !_wcsicmp(
            prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[prm_commandLine_call_x_int_val_cnt_argumentCount_elem - 1],
            L"Q");
        prm_commandLine_call_x_int_val_cnt_argumentCount_elem--;
    }
    if(prm_commandLine_call_x_int_val_cnt_argumentCount_elem<2+!prm_commandLine_call_x_bool_val_flag_shouldPrint_x)return 2;
    size_t loc_commandLine_call_x_size_val_idx_codeIndex_elem=0;
    const wchar_t *loc_commandLine_call_bor_wChr_ptrC_res_outputPath_elem =
        prm_commandLine_call_x_bool_val_flag_shouldPrint_x
            ? NULL
            : prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[--prm_commandLine_call_x_int_val_cnt_argumentCount_elem];
    if(prm_commandLine_call_x_int_val_cnt_argumentCount_elem == 2 &&
        !_wcsicmp(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[1], L"marks")) {
        loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x =
            file_job_call_x_int_val_cnst_markerMode_x;
    } else if(!prm_commandLine_call_x_bool_val_flag_shouldPrint_x && prm_commandLine_call_x_int_val_cnt_argumentCount_elem == 3 &&
              !_wcsicmp(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[1], L"marks")) {
        loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x =
            file_job_call_x_int_val_cnst_markerMode_x;
        while(loc_commandLine_call_x_size_val_idx_codeIndex_elem < 4 &&
              _wcsicmp(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[2],
                  (const wchar_t *[]){L"TL", L"TR", L"BR", L"BL"}[loc_commandLine_call_x_size_val_idx_codeIndex_elem]))
            loc_commandLine_call_x_size_val_idx_codeIndex_elem++;
        if(loc_commandLine_call_x_size_val_idx_codeIndex_elem==4)return 2;
    } else if(prm_commandLine_call_x_int_val_cnt_argumentCount_elem == 4) {
        if(!_wcsicmp(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[1],L"plate")){
            loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x =
                file_job_call_x_int_val_cnst_plateMode_x;
            const wchar_t
                *loc_commandLine_call_bor_wChr_arr9PtrC_buffer_templateName_elem[file_job_call_x_int_val_cnst_layoutCount_elem] = {
                    L"3", L"3B", L"6", L"9", L"12A", L"12B", L"15-2", L"18-2", L"CUSTOM", L"FRONT16", L"BACK24"};
            const wchar_t *loc_commandLine_call_bor_wChr_ptrC_res_collectorSuffix_elem =
                wcschr(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[2], L'+');
            loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_bool_val_flag_hasCollector_x =
                loc_commandLine_call_bor_wChr_ptrC_res_collectorSuffix_elem &&
                !_wcsicmp(loc_commandLine_call_bor_wChr_ptrC_res_collectorSuffix_elem, L"+GW");
            if(loc_commandLine_call_bor_wChr_ptrC_res_collectorSuffix_elem &&
                !loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_bool_val_flag_hasCollector_x)
                return 2;
            size_t loc_commandLine_call_x_size_val_len_templateNameLength_elem =
                loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_bool_val_flag_hasCollector_x
                    ? (size_t)(loc_commandLine_call_bor_wChr_ptrC_res_collectorSuffix_elem -
                               prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[2])
                    : wcslen(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[2]);
            while(loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_templateIndex_elem <
                      file_job_call_x_int_val_cnst_layoutCount_elem &&
                  (loc_commandLine_call_x_size_val_len_templateNameLength_elem !=
                          wcslen(loc_commandLine_call_bor_wChr_arr9PtrC_buffer_templateName_elem
                                  [loc_commandLine_call_x_configuration_val_cfg_configuration_x
                                          .fld_job_call_x_int_val_idx_templateIndex_elem]) ||
                      _wcsnicmp(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[2],
                          loc_commandLine_call_bor_wChr_arr9PtrC_buffer_templateName_elem
                              [loc_commandLine_call_x_configuration_val_cfg_configuration_x
                                      .fld_job_call_x_int_val_idx_templateIndex_elem],
                          loc_commandLine_call_x_size_val_len_templateNameLength_elem)))
                loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_templateIndex_elem++;
            if(loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_templateIndex_elem ==
                    file_job_call_x_int_val_cnst_layoutCount_elem ||
                (loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_bool_val_flag_hasCollector_x &&
                    int_job_call_is_secondPass_x_x_bool_x(
                        loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_templateIndex_elem)))
                return 2;
        }else if(!_wcsicmp(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[1],L"device")){
            loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x =
                file_job_call_x_int_val_cnst_deviceMode_x;
            const wchar_t *loc_commandLine_call_bor_wChr_arr6PtrC_buffer_deviceTypeName_elem[]={L"S1",L"S2",L"S3",L"S4",L"GW",L"RAW"};
            while(
                loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_deviceTypeIndex_elem < 6 &&
                _wcsicmp(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[2],
                    loc_commandLine_call_bor_wChr_arr6PtrC_buffer_deviceTypeName_elem
                        [loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_deviceTypeIndex_elem]))
                loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_deviceTypeIndex_elem++;
            if(loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_deviceTypeIndex_elem==6)return 2;
        }else return 2;
    } else
        return 2;
    int loc_commandLine_call_x_int_val_res_imageFormat_x =
        prm_commandLine_call_x_bool_val_flag_shouldPrint_x
            ? file_graphics_call_x_int_val_cnst_portableDocumentFormat_x
            : ext_output_call_get_fileFormat_x_x_int_x(wcsrchr(loc_commandLine_call_bor_wChr_ptrC_res_outputPath_elem, L'.'));
    if(loc_commandLine_call_x_int_val_res_imageFormat_x < 0 ||
        (loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x ==
                file_job_call_x_int_val_cnst_plateMode_x &&
            loc_commandLine_call_x_int_val_res_imageFormat_x == file_graphics_call_x_int_val_cnst_scalableVectorGraphic_x))
        return 2;
    char *loc_commandLine_call_own_char_ptr_res_manifestText_byte =
        loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x ==
                file_job_call_x_int_val_cnst_markerMode_x
            ? _strdup("")
            : label_read(prm_commandLine_call_bor_wChr_ptrPtr_io_argumentVector_elem[3]);
    if(!loc_commandLine_call_own_char_ptr_res_manifestText_byte)return 3;
    const wchar_t *loc_commandLine_call_bor_wChr_ptrC_err_errorMessage_elem =
        ext_job_call_create_job_x_bor_wChrPtrC_elem(prm_commandLine_call_bor_job_ptr_io_job_x,
            loc_commandLine_call_x_configuration_val_cfg_configuration_x,
            loc_commandLine_call_own_char_ptr_res_manifestText_byte);
    free(loc_commandLine_call_own_char_ptr_res_manifestText_byte);
    bool loc_commandLine_call_x_bool_val_flag_isValidRange_x =
        loc_commandLine_call_x_int_val_res_imageFormat_x == file_graphics_call_x_int_val_cnst_scalableVectorGraphic_x
            ? (loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x ==
                          file_job_call_x_int_val_cnst_markerMode_x
                      ? prm_commandLine_call_x_int_val_cnt_argumentCount_elem == 3
                      : prm_commandLine_call_bor_job_ptr_io_job_x->fld_job_call_x_size_val_cnt_codeCount_elem == 1)
            : (loc_commandLine_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x !=
                      file_job_call_x_int_val_cnst_markerMode_x ||
                  prm_commandLine_call_x_int_val_cnt_argumentCount_elem == 2) &&
                  (loc_commandLine_call_x_int_val_res_imageFormat_x != file_graphics_call_x_int_val_cnst_portableNetworkGraphic_x ||
                      ext_graphics_call_calculate_pageCount_x_x_size_page(prm_commandLine_call_bor_job_ptr_io_job_x) == 1);
    if(loc_commandLine_call_bor_wChr_ptrC_err_errorMessage_elem || !loc_commandLine_call_x_bool_val_flag_isValidRange_x ||
        (loc_commandLine_call_x_int_val_res_imageFormat_x == file_graphics_call_x_int_val_cnst_portableDocumentFormat_x &&
            !int_job_call_calculate_stickerCount_x_x_size_elem(prm_commandLine_call_bor_job_ptr_io_job_x)))
        return 4;
    return prm_commandLine_call_x_bool_val_flag_shouldPrint_x ||
                   ext_output_call_write_image_x_x_bool_x(prm_commandLine_call_bor_job_ptr_io_job_x,
                       loc_commandLine_call_bor_wChr_ptrC_res_outputPath_elem,
                       loc_commandLine_call_x_int_val_res_imageFormat_x,
                       loc_commandLine_call_x_size_val_idx_codeIndex_elem)
               ? 0
               : 5;
}

int label_command(void){
    int loc_commandLine_call_x_int_val_cnt_argumentCount_elem=0;
    wchar_t **loc_commandLine_call_own_wChr_ptrPtr_res_argumentVector_elem =
        CommandLineToArgvW(GetCommandLineW(), &loc_commandLine_call_x_int_val_cnt_argumentCount_elem);
    if(!loc_commandLine_call_own_wChr_ptrPtr_res_argumentVector_elem)return 2;
    bool loc_commandLine_call_x_bool_val_flag_shouldPrint_x =
        loc_commandLine_call_x_int_val_cnt_argumentCount_elem > 1 &&
        !_wcsicmp(loc_commandLine_call_own_wChr_ptrPtr_res_argumentVector_elem[1], L"print");
    int loc_commandLine_call_x_int_val_cnt_printArgumentCount_elem=loc_commandLine_call_x_bool_val_flag_shouldPrint_x?4:0;
    file_job_call_x_recJob_val_als_job_x loc_commandLine_call_x_job_val_res_job_x={0};
    int loc_commandLine_call_x_int_val_stat_resultCode_x=label_start();
    if(!loc_commandLine_call_x_int_val_stat_resultCode_x)
        loc_commandLine_call_x_int_val_stat_resultCode_x =
            loc_commandLine_call_x_int_val_cnt_argumentCount_elem > loc_commandLine_call_x_int_val_cnt_printArgumentCount_elem
                ? int_commandLine_call_process_command_x_x_int_x(loc_commandLine_call_x_int_val_cnt_argumentCount_elem -
                                                                     loc_commandLine_call_x_int_val_cnt_printArgumentCount_elem,
                      loc_commandLine_call_own_wChr_ptrPtr_res_argumentVector_elem +
                          loc_commandLine_call_x_int_val_cnt_printArgumentCount_elem,
                      loc_commandLine_call_x_bool_val_flag_shouldPrint_x,
                      &loc_commandLine_call_x_job_val_res_job_x)
                : 2;
    if(loc_commandLine_call_x_bool_val_flag_shouldPrint_x &&
        loc_commandLine_call_x_int_val_cnt_argumentCount_elem > loc_commandLine_call_x_int_val_cnt_printArgumentCount_elem)
        loc_commandLine_call_x_int_val_stat_resultCode_x =
            ext_factory_call_process_printJob_x_x_int_x(loc_commandLine_call_own_wChr_ptrPtr_res_argumentVector_elem[2],
                loc_commandLine_call_own_wChr_ptrPtr_res_argumentVector_elem[3],
                loc_commandLine_call_own_wChr_ptrPtr_res_argumentVector_elem[4],
                loc_commandLine_call_x_int_val_stat_resultCode_x ? NULL : &loc_commandLine_call_x_job_val_res_job_x,
                loc_commandLine_call_x_int_val_stat_resultCode_x);
    ext_job_call_release_job_x_x_void_x(&loc_commandLine_call_x_job_val_res_job_x);
    LocalFree(loc_commandLine_call_own_wChr_ptrPtr_res_argumentVector_elem);
    label_end();
    return loc_commandLine_call_x_int_val_stat_resultCode_x;
}
