/* Evaluate actual QR indexing, type selection and plate row bounds. */
#include "job.h"
#include <assert.h>
static void int_proof_call_validate_preview_x_x_void_x(unsigned prm_proof_call_x_uint_val_in_labelMode_x,
    unsigned prm_proof_call_x_uint_val_cnt_codeCount_elem,
    unsigned prm_proof_call_x_uint_val_idx_codeIndex_elem);
void ext_proof_call_validate_module_x_x_void_x(unsigned prm_proof_call_x_uint_val_cnt_moduleCount_elem,
    unsigned prm_proof_call_x_uint_val_idx_moduleColumnIndex_col,
    unsigned prm_proof_call_x_uint_val_idx_moduleRowIndex_row) {
    __CPROVER_assume(prm_proof_call_x_uint_val_cnt_moduleCount_elem >= 21 && prm_proof_call_x_uint_val_cnt_moduleCount_elem <= 177 &&
                     prm_proof_call_x_uint_val_idx_moduleColumnIndex_col < prm_proof_call_x_uint_val_cnt_moduleCount_elem &&
                     prm_proof_call_x_uint_val_idx_moduleRowIndex_row < prm_proof_call_x_uint_val_cnt_moduleCount_elem);
    unsigned char loc_proof_call_own_uChr_arr3918_buffer_moduleBuffer_byte[file_job_call_x_int_val_cnst_maximumCodeLength_byte];
    loc_proof_call_own_uChr_arr3918_buffer_moduleBuffer_byte[0]=(unsigned char)prm_proof_call_x_uint_val_cnt_moduleCount_elem;
    unsigned loc_proof_call_x_uint_val_off_moduleOffset_bit =
        prm_proof_call_x_uint_val_cnt_moduleCount_elem * prm_proof_call_x_uint_val_idx_moduleRowIndex_row +
        prm_proof_call_x_uint_val_idx_moduleColumnIndex_col;
    unsigned loc_proof_call_x_uint_val_res_moduleValue_bit =
        int_job_call_get_module_x_x_int_bit(loc_proof_call_own_uChr_arr3918_buffer_moduleBuffer_byte,
            (int)prm_proof_call_x_uint_val_idx_moduleColumnIndex_col,
            (int)prm_proof_call_x_uint_val_idx_moduleRowIndex_row);
    assert(1+loc_proof_call_x_uint_val_off_moduleOffset_bit/8<file_job_call_x_int_val_cnst_maximumCodeLength_byte);
    assert(loc_proof_call_x_uint_val_res_moduleValue_bit ==
           ((loc_proof_call_own_uChr_arr3918_buffer_moduleBuffer_byte[1 + loc_proof_call_x_uint_val_off_moduleOffset_bit / 8] &
                (1u << (loc_proof_call_x_uint_val_off_moduleOffset_bit % 8))) != 0));
}
void ext_proof_call_validate_layout_x_x_void_x(
    unsigned prm_proof_call_x_uint_val_idx_templateIndex_elem,
    unsigned prm_proof_call_x_uint_val_idx_rowIndex_row,
    unsigned prm_proof_call_x_uint_val_flag_hasCollector_x,
    unsigned prm_proof_call_x_uint_val_in_labelMode_x,
    unsigned prm_proof_call_x_uint_val_cnt_codeCount_elem,
    unsigned prm_proof_call_x_uint_val_idx_codeIndex_elem) {
    int_proof_call_validate_preview_x_x_void_x(prm_proof_call_x_uint_val_in_labelMode_x,
        prm_proof_call_x_uint_val_cnt_codeCount_elem,
        prm_proof_call_x_uint_val_idx_codeIndex_elem);
    __CPROVER_assume(prm_proof_call_x_uint_val_idx_templateIndex_elem < file_job_call_x_int_val_cnst_layoutCount_elem &&
                     prm_proof_call_x_uint_val_flag_hasCollector_x <= 1);
    if(int_job_call_is_dualFace_x_x_bool_x((int)prm_proof_call_x_uint_val_idx_templateIndex_elem)){
        unsigned loc_proof_call_x_uint_val_cnt_faceCapacity_elem = prm_proof_call_x_uint_val_idx_templateIndex_elem == file_job_call_x_int_val_cnst_frontLayout_x ? 16 : 24;
        __CPROVER_assume(prm_proof_call_x_uint_val_idx_rowIndex_row < loc_proof_call_x_uint_val_cnt_faceCapacity_elem);
        unsigned loc_proof_call_x_uint_val_idx_faceCodeIndex_elem = file_job_call_x_int_val_cnst_firstSensorIndex_elem + prm_proof_call_x_uint_val_idx_rowIndex_row;
        assert(loc_proof_call_x_uint_val_idx_faceCodeIndex_elem < file_job_call_x_int_val_cnst_firstSensorIndex_elem + loc_proof_call_x_uint_val_cnt_faceCapacity_elem);
        assert(!int_job_call_get_deviceType_x_bor_charPtrC_byte((int)prm_proof_call_x_uint_val_idx_templateIndex_elem,
            (int)prm_proof_call_x_uint_val_idx_rowIndex_row));
        assert(int_job_call_get_trayWidth_x_x_int_mm((int)prm_proof_call_x_uint_val_idx_templateIndex_elem) == 460);
        file_job_call_x_recLabelCenter_val_als_labelCenter_x loc_proof_call_x_labelCenter_val_res_faceCenter_x =
            int_job_call_calculate_plateCenter_x_x_labelCenter_x((int)loc_proof_call_x_uint_val_idx_faceCodeIndex_elem,false);
        assert(loc_proof_call_x_labelCenter_val_res_faceCenter_x.fld_job_call_x_int_val_coordinate_horizontalCenter_mm >= 28 &&
               loc_proof_call_x_labelCenter_val_res_faceCenter_x.fld_job_call_x_int_val_coordinate_horizontalCenter_mm <= 154);
        assert(loc_proof_call_x_labelCenter_val_res_faceCenter_x.fld_job_call_x_int_val_coordinate_verticalCenter_mm >= 21 &&
               loc_proof_call_x_labelCenter_val_res_faceCenter_x.fld_job_call_x_int_val_coordinate_verticalCenter_mm <= 203);
        return;
    }
    __CPROVER_assume(!int_job_call_is_secondPass_x_x_bool_x((int)prm_proof_call_x_uint_val_idx_templateIndex_elem) ||
                     !prm_proof_call_x_uint_val_flag_hasCollector_x);
    unsigned loc_proof_call_x_uint_val_cnt_slotCount_elem =
        prm_proof_call_x_uint_val_idx_templateIndex_elem == file_job_call_x_int_val_cnst_threePointCable_x ||
                prm_proof_call_x_uint_val_idx_templateIndex_elem == file_job_call_x_int_val_cnst_threePointBusbar_x ||
                prm_proof_call_x_uint_val_idx_templateIndex_elem == file_job_call_x_int_val_cnst_fifteenPointSecondPass_x
            ? 3
        : prm_proof_call_x_uint_val_idx_templateIndex_elem == file_job_call_x_int_val_cnst_sixPoint_x ||
                prm_proof_call_x_uint_val_idx_templateIndex_elem == file_job_call_x_int_val_cnst_eighteenPointSecondPass_x
            ? 6
        : prm_proof_call_x_uint_val_idx_templateIndex_elem == file_job_call_x_int_val_cnst_ninePoint_x ? 9
                                                                                                       : 12;
    __CPROVER_assume(prm_proof_call_x_uint_val_idx_rowIndex_row <
                     loc_proof_call_x_uint_val_cnt_slotCount_elem + prm_proof_call_x_uint_val_flag_hasCollector_x);
    unsigned loc_proof_call_x_uint_val_idx_codeIndex_elem =
        5 + prm_proof_call_x_uint_val_idx_rowIndex_row - prm_proof_call_x_uint_val_flag_hasCollector_x;
    assert(4<=loc_proof_call_x_uint_val_idx_codeIndex_elem && loc_proof_call_x_uint_val_idx_codeIndex_elem<17);
    file_job_call_x_recLabelSize_val_als_labelSize_x loc_proof_call_x_labelSize_val_size_deviceLabelSize_x =
                                                         int_job_call_get_labelSize_x_x_labelSize_x(false),
                                                     loc_proof_call_x_labelSize_val_size_markerLabelSize_x =
                                                         int_job_call_get_labelSize_x_x_labelSize_x(true);
    assert(loc_proof_call_x_labelSize_val_size_deviceLabelSize_x.fld_job_call_x_int_val_size_symbolSide_mm == 10 &&
           loc_proof_call_x_labelSize_val_size_deviceLabelSize_x.fld_job_call_x_int_val_size_margin_mm == 2 &&
           int_job_call_calculate_cutSize_x_x_int_mm(loc_proof_call_x_labelSize_val_size_deviceLabelSize_x) == 14);
    assert(loc_proof_call_x_labelSize_val_size_markerLabelSize_x.fld_job_call_x_int_val_size_symbolSide_mm == 18 &&
           loc_proof_call_x_labelSize_val_size_markerLabelSize_x.fld_job_call_x_int_val_size_margin_mm == 4 &&
           int_job_call_calculate_cutSize_x_x_int_mm(loc_proof_call_x_labelSize_val_size_markerLabelSize_x) == 26);
    file_job_call_x_recLabelCenter_val_als_labelCenter_x loc_proof_call_x_labelCenter_val_res_labelCenter_x =
        int_job_call_calculate_plateCenter_x_x_labelCenter_x(
            (int)loc_proof_call_x_uint_val_idx_codeIndex_elem, prm_proof_call_x_uint_val_flag_hasCollector_x != 0);
    assert(loc_proof_call_x_labelCenter_val_res_labelCenter_x.fld_job_call_x_int_val_coordinate_horizontalCenter_mm >= 28 &&
           loc_proof_call_x_labelCenter_val_res_labelCenter_x.fld_job_call_x_int_val_coordinate_horizontalCenter_mm <= 154 &&
           loc_proof_call_x_labelCenter_val_res_labelCenter_x.fld_job_call_x_int_val_coordinate_verticalCenter_mm >= 21 &&
           loc_proof_call_x_labelCenter_val_res_labelCenter_x.fld_job_call_x_int_val_coordinate_verticalCenter_mm <= 125);
    assert(loc_proof_call_x_labelCenter_val_res_labelCenter_x.fld_job_call_x_int_val_coordinate_horizontalCenter_mm + 34 < 210 &&
           loc_proof_call_x_labelCenter_val_res_labelCenter_x.fld_job_call_x_int_val_coordinate_verticalCenter_mm + 16 < 169 - 16);
    assert(int_job_call_calculate_cutSize_x_x_int_mm(loc_proof_call_x_labelSize_val_size_deviceLabelSize_x) / 2 + 3 < 11 &&
           13 + 2 < 26 - int_job_call_calculate_cutSize_x_x_int_mm(loc_proof_call_x_labelSize_val_size_deviceLabelSize_x) / 2 - 3);
    file_job_call_x_recLabelCenter_val_als_labelCenter_x loc_proof_call_x_labelCenter_val_res_cornerCenter_x =
        int_job_call_calculate_cornerCenter_x_x_labelCenter_x(
            (int)(prm_proof_call_x_uint_val_idx_rowIndex_row % 4), prm_proof_call_x_uint_val_flag_hasCollector_x != 0);
    assert(loc_proof_call_x_labelCenter_val_res_cornerCenter_x.fld_job_call_x_int_val_coordinate_horizontalCenter_mm > 16 &&
           loc_proof_call_x_labelCenter_val_res_cornerCenter_x.fld_job_call_x_int_val_coordinate_horizontalCenter_mm < 210 - 16 &&
           loc_proof_call_x_labelCenter_val_res_cornerCenter_x.fld_job_call_x_int_val_coordinate_verticalCenter_mm >= 16 &&
           loc_proof_call_x_labelCenter_val_res_cornerCenter_x.fld_job_call_x_int_val_coordinate_verticalCenter_mm + 16 < 279);
    if(prm_proof_call_x_uint_val_idx_rowIndex_row < prm_proof_call_x_uint_val_flag_hasCollector_x)
        assert(loc_proof_call_x_labelCenter_val_res_labelCenter_x.fld_job_call_x_int_val_coordinate_horizontalCenter_mm == 91 &&
               loc_proof_call_x_labelCenter_val_res_labelCenter_x.fld_job_call_x_int_val_coordinate_verticalCenter_mm == 21);
    else {
        assert(loc_proof_call_x_labelCenter_val_res_labelCenter_x.fld_job_call_x_int_val_coordinate_horizontalCenter_mm ==
               28 + 63 * (int)((prm_proof_call_x_uint_val_idx_rowIndex_row - prm_proof_call_x_uint_val_flag_hasCollector_x) % 3));
        assert(loc_proof_call_x_labelCenter_val_res_labelCenter_x.fld_job_call_x_int_val_coordinate_verticalCenter_mm ==
               21 + 26 * (int)(prm_proof_call_x_uint_val_flag_hasCollector_x +
                               (prm_proof_call_x_uint_val_idx_rowIndex_row - prm_proof_call_x_uint_val_flag_hasCollector_x) / 3));
    }
    if(loc_proof_call_x_uint_val_idx_codeIndex_elem == 4) {
        assert(prm_proof_call_x_uint_val_idx_rowIndex_row == 0 && prm_proof_call_x_uint_val_flag_hasCollector_x == 1);
        return;
    }
    int loc_proof_call_x_int_val_idx_codeIndex_elem=(int)loc_proof_call_x_uint_val_idx_codeIndex_elem-5;
    const char *loc_proof_call_bor_char_ptrC_res_deviceType_byte = int_job_call_get_deviceType_x_bor_charPtrC_byte(
        (int)prm_proof_call_x_uint_val_idx_templateIndex_elem, loc_proof_call_x_int_val_idx_codeIndex_elem);
    if(prm_proof_call_x_uint_val_idx_templateIndex_elem == file_job_call_x_int_val_cnst_customLayout_x) {
        assert(!loc_proof_call_bor_char_ptrC_res_deviceType_byte);
        return;
    }
    assert(loc_proof_call_bor_char_ptrC_res_deviceType_byte && loc_proof_call_bor_char_ptrC_res_deviceType_byte[0] == 'S' &&
           loc_proof_call_bor_char_ptrC_res_deviceType_byte[2] == 0);
    char loc_proof_call_x_char_val_res_typeCharacter_byte=loc_proof_call_bor_char_ptrC_res_deviceType_byte[1];
    assert(loc_proof_call_x_char_val_res_typeCharacter_byte ==
           (prm_proof_call_x_uint_val_idx_templateIndex_elem == file_job_call_x_int_val_cnst_threePointCable_x ||
                       int_job_call_is_secondPass_x_x_bool_x((int)prm_proof_call_x_uint_val_idx_templateIndex_elem)
                   ? '2'
               : prm_proof_call_x_uint_val_idx_templateIndex_elem == file_job_call_x_int_val_cnst_threePointBusbar_x   ? '3'
               : prm_proof_call_x_uint_val_idx_templateIndex_elem == file_job_call_x_int_val_cnst_twelvePointContact_x ? '1'
               : loc_proof_call_x_int_val_idx_codeIndex_elem / 3 == 3                                                  ? '3'
               : loc_proof_call_x_int_val_idx_codeIndex_elem / 3 == 2                                                  ? '2'
                                                                                                                       : '1'));
}

/* A nonempty page is selected only after checking its index against pages(). */
static void int_proof_call_validate_preview_x_x_void_x(unsigned prm_proof_call_x_uint_val_in_labelMode_x,
    unsigned prm_proof_call_x_uint_val_cnt_codeCount_elem,
    unsigned prm_proof_call_x_uint_val_idx_codeIndex_elem) {
    __CPROVER_assume(prm_proof_call_x_uint_val_in_labelMode_x <= file_job_call_x_int_val_cnst_markerMode_x &&
                     prm_proof_call_x_uint_val_cnt_codeCount_elem > 0 &&
                     prm_proof_call_x_uint_val_cnt_codeCount_elem <= file_job_call_x_int_val_cnst_labelCountPerPage_elem &&
                     prm_proof_call_x_uint_val_idx_codeIndex_elem < prm_proof_call_x_uint_val_cnt_codeCount_elem);
    file_job_call_x_recPreviewArea_val_als_previewArea_x loc_proof_call_x_previewArea_val_res_previewArea_x =
        int_job_call_calculate_previewArea_x_x_previewArea_x(
            (int)prm_proof_call_x_uint_val_in_labelMode_x, (int)prm_proof_call_x_uint_val_cnt_codeCount_elem);
    int loc_proof_call_x_int_val_size_width_px =
            loc_proof_call_x_previewArea_val_res_previewArea_x.fld_job_call_x_int_val_size_width_mm *
            loc_proof_call_x_previewArea_val_res_previewArea_x.fld_job_call_x_int_val_ratio_scale_pxPerMm,
        loc_proof_call_x_int_val_size_height_px =
            loc_proof_call_x_previewArea_val_res_previewArea_x.fld_job_call_x_int_val_size_height_mm *
            loc_proof_call_x_previewArea_val_res_previewArea_x.fld_job_call_x_int_val_ratio_scale_pxPerMm;
    assert(loc_proof_call_x_previewArea_val_res_previewArea_x.fld_job_call_x_int_val_ratio_scale_pxPerMm >= 3 &&
           loc_proof_call_x_int_val_size_width_px > 0 && loc_proof_call_x_int_val_size_height_px > 0 &&
           loc_proof_call_x_int_val_size_width_px <= 1560 && loc_proof_call_x_int_val_size_height_px <= 2700);
    assert(loc_proof_call_x_int_val_size_width_px*loc_proof_call_x_int_val_size_height_px*4<=16848000);
    if(prm_proof_call_x_uint_val_in_labelMode_x==file_job_call_x_int_val_cnst_plateMode_x){
        assert(loc_proof_call_x_int_val_size_width_px==1290 && loc_proof_call_x_int_val_size_height_px==1536);
    }else if(prm_proof_call_x_uint_val_in_labelMode_x==file_job_call_x_int_val_cnst_markerMode_x){
        assert(loc_proof_call_x_previewArea_val_res_previewArea_x.fld_job_call_x_int_val_size_width_mm == 210 &&
               loc_proof_call_x_previewArea_val_res_previewArea_x.fld_job_call_x_int_val_size_height_mm == 297);
    }else{
        unsigned loc_proof_call_x_uint_val_res_horizontalCenter_mm = 20 + 38 * (prm_proof_call_x_uint_val_idx_codeIndex_elem % 5),
                 loc_proof_call_x_uint_val_res_verticalCenter_mm = 20 + 39 * (prm_proof_call_x_uint_val_idx_codeIndex_elem / 5);
        assert(loc_proof_call_x_uint_val_res_horizontalCenter_mm + 20 <=
                   (unsigned)loc_proof_call_x_previewArea_val_res_previewArea_x.fld_job_call_x_int_val_size_width_mm &&
               loc_proof_call_x_uint_val_res_verticalCenter_mm + 20 <=
                   (unsigned)loc_proof_call_x_previewArea_val_res_previewArea_x.fld_job_call_x_int_val_size_height_mm);
        assert(loc_proof_call_x_previewArea_val_res_previewArea_x.fld_job_call_x_int_val_size_width_mm <= 192 &&
               loc_proof_call_x_previewArea_val_res_previewArea_x.fld_job_call_x_int_val_size_height_mm <= 274);
    }
}
