#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "qrcodegen.h"

enum { file_job_call_x_int_val_cnst_plateMode_x, file_job_call_x_int_val_cnst_deviceMode_x, file_job_call_x_int_val_cnst_markerMode_x };
enum {
    file_job_call_x_int_val_cnst_threePointCable_x,
    file_job_call_x_int_val_cnst_threePointBusbar_x,
    file_job_call_x_int_val_cnst_sixPoint_x,
    file_job_call_x_int_val_cnst_ninePoint_x,
    file_job_call_x_int_val_cnst_twelvePointContact_x,
    file_job_call_x_int_val_cnst_twelvePointCombined_x,
    file_job_call_x_int_val_cnst_fifteenPointSecondPass_x,
    file_job_call_x_int_val_cnst_eighteenPointSecondPass_x,
    file_job_call_x_int_val_cnst_customLayout_x,
    file_job_call_x_int_val_cnst_frontLayout_x, file_job_call_x_int_val_cnst_backLayout_x,
    file_job_call_x_int_val_cnst_layoutCount_elem
};
static inline bool int_job_call_is_dualFace_x_x_bool_x(int prm_job_call_x_int_val_idx_templateIndex_elem) {
    return prm_job_call_x_int_val_idx_templateIndex_elem == file_job_call_x_int_val_cnst_frontLayout_x || prm_job_call_x_int_val_idx_templateIndex_elem == file_job_call_x_int_val_cnst_backLayout_x;
}
static inline int int_job_call_get_trayWidth_x_x_int_mm(int prm_job_call_x_int_val_idx_templateIndex_elem) {
    return int_job_call_is_dualFace_x_x_bool_x(prm_job_call_x_int_val_idx_templateIndex_elem) ? 460 : 430;
}
enum { file_job_call_x_int_val_cnst_maximumCodeLength_byte = qrcodegen_BUFFER_LEN_MAX };
enum {
    file_job_call_x_int_val_cnst_sheetColumnCount_col = 5,
    file_job_call_x_int_val_cnst_sheetRowCount_row = 7,
    file_job_call_x_int_val_cnst_labelCountPerPage_elem =
        file_job_call_x_int_val_cnst_sheetColumnCount_col * file_job_call_x_int_val_cnst_sheetRowCount_row
};
enum {
    file_job_call_x_int_val_cnst_cornerCount_elem = 4,
    file_job_call_x_int_val_cnst_collectorIndex_elem = file_job_call_x_int_val_cnst_cornerCount_elem,
    file_job_call_x_int_val_cnst_firstSensorIndex_elem = file_job_call_x_int_val_cnst_collectorIndex_elem + 1,
    file_job_call_x_int_val_cnst_phaseCount_elem = 3,
    file_job_call_x_int_val_cnst_trayRowCount_row = 4,
    file_job_call_x_int_val_cnst_trayCodeCount_elem =
        file_job_call_x_int_val_cnst_firstSensorIndex_elem +
        file_job_call_x_int_val_cnst_phaseCount_elem * file_job_call_x_int_val_cnst_trayRowCount_row
};
typedef struct {
    int fld_job_call_x_int_val_coordinate_horizontalCenter_mm, fld_job_call_x_int_val_coordinate_verticalCenter_mm;
} file_job_call_x_recLabelCenter_val_als_labelCenter_x;
typedef struct {
    int fld_job_call_x_int_val_size_symbolSide_mm;
    double fld_job_call_x_int_val_size_margin_mm;
} file_job_call_x_recLabelSize_val_als_labelSize_x;
static inline file_job_call_x_recLabelSize_val_als_labelSize_x int_job_call_get_labelSize_x_x_labelSize_x(
    bool prm_job_call_x_bool_val_flag_isAnchor_x) {
    return prm_job_call_x_bool_val_flag_isAnchor_x ? (file_job_call_x_recLabelSize_val_als_labelSize_x){18, 4}
                                                   : (file_job_call_x_recLabelSize_val_als_labelSize_x){10, 2};
}
static inline double int_job_call_calculate_captionHeight_x_x_dbl_mm(const char *prm_job_call_bor_char_ptrC_in_cabinetCaption_byte){
    double loc_job_call_x_dbl_val_size_textWidth_em=0;
    for(;*prm_job_call_bor_char_ptrC_in_cabinetCaption_byte;prm_job_call_bor_char_ptrC_in_cabinetCaption_byte++){
        unsigned char loc_job_call_x_uChr_val_res_character_byte=(unsigned char)*prm_job_call_bor_char_ptrC_in_cabinetCaption_byte;
        if(loc_job_call_x_uChr_val_res_character_byte<128)loc_job_call_x_dbl_val_size_textWidth_em+=.72;
        else if(loc_job_call_x_uChr_val_res_character_byte>=192)loc_job_call_x_dbl_val_size_textWidth_em+=1;
    }
    return loc_job_call_x_dbl_val_size_textWidth_em <= 10  ? 2.05
           : loc_job_call_x_dbl_val_size_textWidth_em > 17 ? 1.25
                                                           : 21 / loc_job_call_x_dbl_val_size_textWidth_em;
}
static inline int int_job_call_calculate_cutSize_x_x_int_mm(
    file_job_call_x_recLabelSize_val_als_labelSize_x prm_job_call_x_labelSize_val_size_labelSize_x) {
    return prm_job_call_x_labelSize_val_size_labelSize_x.fld_job_call_x_int_val_size_symbolSide_mm +
           2 * prm_job_call_x_labelSize_val_size_labelSize_x.fld_job_call_x_int_val_size_margin_mm;
}
static inline file_job_call_x_recLabelCenter_val_als_labelCenter_x int_job_call_calculate_plateCenter_x_x_labelCenter_x(
    int prm_job_call_x_int_val_idx_codeIndex_elem, bool prm_job_call_x_bool_val_flag_hasCollector_x) {
    if(prm_job_call_x_int_val_idx_codeIndex_elem == file_job_call_x_int_val_cnst_collectorIndex_elem)
        return (file_job_call_x_recLabelCenter_val_als_labelCenter_x){91, 21};
    int loc_job_call_x_int_val_idx_sensorIndex_elem =
        prm_job_call_x_int_val_idx_codeIndex_elem - file_job_call_x_int_val_cnst_firstSensorIndex_elem;
    return (file_job_call_x_recLabelCenter_val_als_labelCenter_x){
        28 + 63 * (loc_job_call_x_int_val_idx_sensorIndex_elem % file_job_call_x_int_val_cnst_phaseCount_elem),
        21 + 26 * (prm_job_call_x_bool_val_flag_hasCollector_x +
                      loc_job_call_x_int_val_idx_sensorIndex_elem / file_job_call_x_int_val_cnst_phaseCount_elem)};
}
static inline file_job_call_x_recLabelCenter_val_als_labelCenter_x int_job_call_calculate_cornerCenter_x_x_labelCenter_x(
    int prm_job_call_x_int_val_idx_codeIndex_elem, bool prm_job_call_x_bool_val_flag_isPlate_x) {
    int loc_job_call_x_int_val_coordinate_horizontalCoordinate_mm =
        prm_job_call_x_int_val_idx_codeIndex_elem == 1 || prm_job_call_x_int_val_idx_codeIndex_elem == 2 ? 180 : 30;
    return (file_job_call_x_recLabelCenter_val_als_labelCenter_x){loc_job_call_x_int_val_coordinate_horizontalCoordinate_mm,
        prm_job_call_x_bool_val_flag_isPlate_x ? (prm_job_call_x_int_val_idx_codeIndex_elem < 2 ? 169 : 251)
                                               : (prm_job_call_x_int_val_idx_codeIndex_elem < 2 ? 29 : 239)};
}
typedef struct {
    int fld_job_call_x_int_val_size_width_mm, fld_job_call_x_int_val_size_height_mm, fld_job_call_x_int_val_ratio_scale_pxPerMm;
} file_job_call_x_recPreviewArea_val_als_previewArea_x;
static inline file_job_call_x_recPreviewArea_val_als_previewArea_x int_job_call_calculate_previewArea_x_x_previewArea_x(
    int prm_job_call_x_int_val_in_labelMode_x, int prm_job_call_x_int_val_cnt_codeCount_elem) {
    int loc_job_call_x_int_val_size_width_mm=430,loc_job_call_x_int_val_size_height_mm=512;
    if(prm_job_call_x_int_val_in_labelMode_x == file_job_call_x_int_val_cnst_markerMode_x) {
        loc_job_call_x_int_val_size_width_mm = 210;
        loc_job_call_x_int_val_size_height_mm = 297;
    }
    if(prm_job_call_x_int_val_in_labelMode_x==file_job_call_x_int_val_cnst_deviceMode_x){
        loc_job_call_x_int_val_size_width_mm =
            40 + 38 * ((prm_job_call_x_int_val_cnt_codeCount_elem > file_job_call_x_int_val_cnst_sheetColumnCount_col
                               ? file_job_call_x_int_val_cnst_sheetColumnCount_col
                               : prm_job_call_x_int_val_cnt_codeCount_elem) -
                          1);
        loc_job_call_x_int_val_size_height_mm =
            40 + 39 * ((prm_job_call_x_int_val_cnt_codeCount_elem - 1) / file_job_call_x_int_val_cnst_sheetColumnCount_col);
    }
    int loc_job_call_x_int_val_ratio_horizontalScale_pxPerMm = 260 * 6 / loc_job_call_x_int_val_size_width_mm,
        loc_job_call_x_int_val_ratio_verticalScale_pxPerMm = 450 * 6 / loc_job_call_x_int_val_size_height_mm;
    return (file_job_call_x_recPreviewArea_val_als_previewArea_x){loc_job_call_x_int_val_size_width_mm,
        loc_job_call_x_int_val_size_height_mm,
        loc_job_call_x_int_val_ratio_horizontalScale_pxPerMm < loc_job_call_x_int_val_ratio_verticalScale_pxPerMm
            ? loc_job_call_x_int_val_ratio_horizontalScale_pxPerMm
            : loc_job_call_x_int_val_ratio_verticalScale_pxPerMm};
}
typedef struct {
    bool clip;
    char *fld_job_call_own_char_ptr_encoding_codeText_byte;
    unsigned char fld_job_call_own_uChr_arr3918_buffer_moduleBuffer_byte[file_job_call_x_int_val_cnst_maximumCodeLength_byte];
    size_t fld_job_call_x_size_val_encoding_manifestLine_row;
} file_job_call_x_recMatrixCode_val_als_matrixCode_x;
static inline file_job_call_x_recLabelSize_val_als_labelSize_x stickerSize(
    const file_job_call_x_recMatrixCode_val_als_matrixCode_x *code, bool anchor) {
    return code->clip ? (file_job_call_x_recLabelSize_val_als_labelSize_x){7, 1.5}
                      : int_job_call_get_labelSize_x_x_labelSize_x(anchor);
}


typedef struct {
    int fld_job_call_x_int_val_setting_labelMode_x, fld_job_call_x_int_val_idx_templateIndex_elem,
        fld_job_call_x_int_val_idx_deviceTypeIndex_elem;
    bool fld_job_call_x_bool_val_flag_hasCollector_x, fld_job_call_x_bool_val_flag_hasEnhancedCorrection_x;
    const char *fld_job_call_bor_char_ptrC_setting_cabinetModel_byte;
    const char *fld_job_call_bor_char_ptrC_setting_extraPayload_byte;
} file_job_call_x_recConfiguration_val_als_configuration_x;

typedef struct {
    file_job_call_x_recConfiguration_val_als_configuration_x fld_job_call_x_configuration_val_cfg_configuration_x;
    file_job_call_x_recMatrixCode_val_als_matrixCode_x *fld_job_call_own_matrixCode_ptr_job_codeArray_elem;
    char *fld_job_call_own_char_ptr_job_cabinetModel_byte;
    size_t fld_job_call_x_size_val_cnt_codeCount_elem;
    size_t fld_job_call_x_size_val_job_errorLine_row;
    wchar_t *fld_job_call_own_wChr_arr12Ptr_buffer_installationPosition_elem[file_job_call_x_int_val_cnst_trayRowCount_row *
                                                                             file_job_call_x_int_val_cnst_phaseCount_elem];
} file_job_call_x_recJob_val_als_job_x;
/* A model tray keeps its four markers in the preview. Only marks prints them. */
static inline size_t firstPrintedCode(const file_job_call_x_recJob_val_als_job_x *job) {
    return job->fld_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_setting_labelMode_x ==
               file_job_call_x_int_val_cnst_plateMode_x && (job->fld_job_call_own_char_ptr_job_cabinetModel_byte || int_job_call_is_dualFace_x_x_bool_x(job->fld_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_templateIndex_elem))
           ? file_job_call_x_int_val_cnst_cornerCount_elem : 0;
}
static inline size_t int_job_call_calculate_matrixCodeCount_x_x_size_elem(
    const file_job_call_x_recJob_val_als_job_x *prm_job_call_bor_job_ptrC_in_job_x) {
    if(prm_job_call_bor_job_ptrC_in_job_x->fld_job_call_x_configuration_val_cfg_configuration_x
            .fld_job_call_x_int_val_setting_labelMode_x != file_job_call_x_int_val_cnst_plateMode_x)
        return prm_job_call_bor_job_ptrC_in_job_x->fld_job_call_x_size_val_cnt_codeCount_elem;
    size_t loc_job_call_x_size_val_cnt_codeCount_elem=0;
    for(size_t loc_job_call_x_size_val_idx_codeIndex_elem = firstPrintedCode(prm_job_call_bor_job_ptrC_in_job_x);
        loc_job_call_x_size_val_idx_codeIndex_elem < prm_job_call_bor_job_ptrC_in_job_x->fld_job_call_x_size_val_cnt_codeCount_elem;
        loc_job_call_x_size_val_idx_codeIndex_elem++)
        loc_job_call_x_size_val_cnt_codeCount_elem +=
            prm_job_call_bor_job_ptrC_in_job_x
                ->fld_job_call_own_matrixCode_ptr_job_codeArray_elem[loc_job_call_x_size_val_idx_codeIndex_elem]
                .fld_job_call_own_char_ptr_encoding_codeText_byte != NULL;
    return loc_job_call_x_size_val_cnt_codeCount_elem;
}
static inline size_t int_job_call_calculate_stickerCount_x_x_size_elem(
    const file_job_call_x_recJob_val_als_job_x *prm_job_call_bor_job_ptrC_in_job_x) {
    size_t loc_job_call_x_size_val_cnt_matrixCodeCount_elem =
        int_job_call_calculate_matrixCodeCount_x_x_size_elem(prm_job_call_bor_job_ptrC_in_job_x);
    if(int_job_call_is_dualFace_x_x_bool_x(prm_job_call_bor_job_ptrC_in_job_x->fld_job_call_x_configuration_val_cfg_configuration_x.fld_job_call_x_int_val_idx_templateIndex_elem) || !loc_job_call_x_size_val_cnt_matrixCodeCount_elem || firstPrintedCode(prm_job_call_bor_job_ptrC_in_job_x) ||
        prm_job_call_bor_job_ptrC_in_job_x->fld_job_call_x_configuration_val_cfg_configuration_x
                .fld_job_call_x_int_val_setting_labelMode_x == file_job_call_x_int_val_cnst_deviceMode_x)
        return loc_job_call_x_size_val_cnt_matrixCodeCount_elem;
    size_t loc_job_call_x_size_val_cnt_tagCount_elem =
        prm_job_call_bor_job_ptrC_in_job_x->fld_job_call_x_configuration_val_cfg_configuration_x
                    .fld_job_call_x_int_val_setting_labelMode_x == file_job_call_x_int_val_cnst_markerMode_x
            ? file_job_call_x_int_val_cnst_trayCodeCount_elem - file_job_call_x_int_val_cnst_firstSensorIndex_elem
            : loc_job_call_x_size_val_cnt_matrixCodeCount_elem - file_job_call_x_int_val_cnst_cornerCount_elem;
    return loc_job_call_x_size_val_cnt_matrixCodeCount_elem + loc_job_call_x_size_val_cnt_tagCount_elem +
           file_job_call_x_int_val_cnst_phaseCount_elem + file_job_call_x_int_val_cnst_trayRowCount_row;
}
extern const char *const ext_job_any_bor_char_arr4CPtrC_cnst_cornerPayload_elem[4];
extern const char *const ext_job_any_bor_char_arr6CPtrC_cnst_deviceType_elem[];
extern const int ext_job_any_x_int_arr9C_cnt_templateSlotCount_elem[file_job_call_x_int_val_cnst_layoutCount_elem];
static inline bool int_job_call_is_secondPass_x_x_bool_x(int prm_job_call_x_int_val_idx_templateIndex_elem){
    return prm_job_call_x_int_val_idx_templateIndex_elem == file_job_call_x_int_val_cnst_fifteenPointSecondPass_x ||
           prm_job_call_x_int_val_idx_templateIndex_elem == file_job_call_x_int_val_cnst_eighteenPointSecondPass_x;
}
int ext_encoding_call_initialize_encoder_x_x_int_x(void);
void ext_encoding_call_deinitialize_encoder_x_x_void_x(void);
bool ext_encoding_call_encode_matrixCode_x_x_bool_x(unsigned char *prm_encoding_call_bor_uChr_ptr_out_destinationBuffer_byte,
    const char *prm_encoding_call_bor_char_ptrC_in_codeText_byte,
    bool prm_encoding_call_x_bool_val_flag_hasEnhancedCorrection_x,
    unsigned prm_encoding_call_x_uint_val_cfg_markerMode_x);
void ext_job_call_release_job_x_x_void_x(file_job_call_x_recJob_val_als_job_x *prm_job_call_bor_job_ptr_io_job_x);
const wchar_t *ext_job_call_create_job_x_bor_wChrPtrC_elem(file_job_call_x_recJob_val_als_job_x *prm_job_call_bor_job_ptr_out_job_x,
    file_job_call_x_recConfiguration_val_als_configuration_x prm_job_call_x_configuration_val_cfg_configuration_x,
    char *prm_job_call_bor_char_ptr_io_manifestText_byte);
static inline int int_job_call_get_module_x_x_int_bit(const unsigned char *prm_job_call_bor_uChr_ptrC_in_moduleBuffer_byte,
    int prm_job_call_x_int_val_idx_columnIndex_col,
    int prm_job_call_x_int_val_idx_rowIndex_row) {
    unsigned loc_job_call_x_uint_val_off_moduleOffset_bit =
        (unsigned)(prm_job_call_bor_uChr_ptrC_in_moduleBuffer_byte[0] * prm_job_call_x_int_val_idx_rowIndex_row +
                   prm_job_call_x_int_val_idx_columnIndex_col);
    return (prm_job_call_bor_uChr_ptrC_in_moduleBuffer_byte[1 + (loc_job_call_x_uint_val_off_moduleOffset_bit >> 3)] >>
               (loc_job_call_x_uint_val_off_moduleOffset_bit & 7)) &
           1;
}
static inline const char *int_job_call_get_deviceType_x_bor_charPtrC_byte(
    int prm_job_call_x_int_val_idx_templateIndex_elem, int prm_job_call_x_int_val_idx_sensorIndex_elem) {
    if(int_job_call_is_dualFace_x_x_bool_x(prm_job_call_x_int_val_idx_templateIndex_elem)) return NULL;
    static const char *const
        loc_job_call_bor_char_arr9Arr4CPtrC_buffer_deviceTypeTable_elem[file_job_call_x_int_val_cnst_customLayout_x + 1][4] = {{"S2"},
            {"S3"},
            {"S1", "S1"},
            {"S1", "S1", "S2"},
            {"S1", "S1", "S1", "S1"},
            {"S1", "S1", "S2", "S3"},
            {"S2"},
            {"S2", "S2"},
            {NULL}};
    return loc_job_call_bor_char_arr9Arr4CPtrC_buffer_deviceTypeTable_elem[prm_job_call_x_int_val_idx_templateIndex_elem]
                                                                          [prm_job_call_x_int_val_idx_sensorIndex_elem / 3];
}
