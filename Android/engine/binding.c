#include "binding.h"

int logical_slot(int prm_binding_call_x_int_val_idx_pass_elem, int prm_binding_call_x_int_val_idx_physicalSlot_elem) {
    if ((unsigned)prm_binding_call_x_int_val_idx_physicalSlot_elem>12 || (unsigned)prm_binding_call_x_int_val_idx_pass_elem>1) return -1;
    if (!prm_binding_call_x_int_val_idx_pass_elem) return prm_binding_call_x_int_val_idx_physicalSlot_elem;
    return prm_binding_call_x_int_val_idx_physicalSlot_elem>=1 && prm_binding_call_x_int_val_idx_physicalSlot_elem<=6 ? prm_binding_call_x_int_val_idx_physicalSlot_elem+12 : -1;
}

int ext_binding_call_get_pairingDecision_x_x_int_x(int prm_binding_call_x_int_val_idx_slot_elem, int prm_binding_call_x_int_val_in_expectedDeviceType_x, int prm_binding_call_x_int_val_flag_isPresent_x, int prm_binding_call_x_int_val_flag_isValid_x, int prm_binding_call_x_int_val_in_actualDeviceType_x) {
    if (prm_binding_call_x_int_val_in_expectedDeviceType_x<0) return file_binding_any_x_int_val_cnst_off_x;
    if (!prm_binding_call_x_int_val_flag_isPresent_x) return prm_binding_call_x_int_val_idx_slot_elem ? file_binding_any_x_int_val_cnst_missing_x : file_binding_any_x_int_val_cnst_optional_x;
    if (!prm_binding_call_x_int_val_flag_isValid_x) return file_binding_any_x_int_val_cnst_format_x;
    if (!prm_binding_call_x_int_val_in_actualDeviceType_x) return file_binding_any_x_int_val_cnst_unverified_x;
    return prm_binding_call_x_int_val_in_actualDeviceType_x==prm_binding_call_x_int_val_in_expectedDeviceType_x ? file_binding_any_x_int_val_cnst_accept_x : file_binding_any_x_int_val_cnst_mismatch_x;
}

int ext_binding_call_get_targetType_x_x_int_x(int prm_binding_call_x_int_val_idx_slot_elem, int prm_binding_call_x_int_val_in_configuredDeviceType_x) {
    if (!prm_binding_call_x_int_val_idx_slot_elem) return 5;
    if (prm_binding_call_x_int_val_idx_slot_elem<1 || prm_binding_call_x_int_val_idx_slot_elem>18 || prm_binding_call_x_int_val_in_configuredDeviceType_x<1 || prm_binding_call_x_int_val_in_configuredDeviceType_x>4) return file_binding_any_x_int_val_cnst_off_x;
    return prm_binding_call_x_int_val_in_configuredDeviceType_x;
}

#include <limits.h>

int ext_binding_call_is_validPhoto_x_x_int_x(unsigned prm_binding_call_x_uint_val_dim_width_px,unsigned prm_binding_call_x_uint_val_dim_height_px) {
    return prm_binding_call_x_uint_val_dim_width_px && prm_binding_call_x_uint_val_dim_height_px && prm_binding_call_x_uint_val_dim_width_px <= INT_MAX/prm_binding_call_x_uint_val_dim_height_px && prm_binding_call_x_uint_val_dim_width_px <= UINT_MAX/(4*file_binding_any_x_int_val_cnst_lineBatch_row);
}
int ext_binding_call_is_validStripe_x_x_int_x(unsigned prm_binding_call_x_uint_val_dim_height_px,unsigned prm_binding_call_x_uint_val_cnt_loadedRow_row,unsigned prm_binding_call_x_uint_val_cnt_stripeRow_row) {
    return prm_binding_call_x_uint_val_cnt_stripeRow_row<=file_binding_any_x_int_val_cnst_lineBatch_row && prm_binding_call_x_uint_val_cnt_loadedRow_row<=prm_binding_call_x_uint_val_dim_height_px && prm_binding_call_x_uint_val_cnt_stripeRow_row<=prm_binding_call_x_uint_val_dim_height_px-prm_binding_call_x_uint_val_cnt_loadedRow_row;
}
int ext_binding_call_is_validRegion_x_x_int_x(int prm_binding_call_x_int_val_dim_width_px,int prm_binding_call_x_int_val_dim_height_px) {
    return prm_binding_call_x_int_val_dim_width_px>=2 && prm_binding_call_x_int_val_dim_height_px>=2 && prm_binding_call_x_int_val_dim_width_px<=file_binding_any_x_int_val_cnst_maximumSamplingSide_px && prm_binding_call_x_int_val_dim_height_px<=file_binding_any_x_int_val_cnst_maximumSamplingSide_px;
}

/* Repeated decoding of one label may agree. A second physical label may not. */
int ext_binding_call_is_distinctObservation_x_x_int_x(int prm_binding_call_x_int_val_flag_hasPriorObservation_x, int prm_binding_call_x_int_val_flag_isSamePass_x, int prm_binding_call_x_int_val_flag_isSameCode_x, int prm_binding_call_x_int_val_flag_isSamePosition_x) {
    return prm_binding_call_x_int_val_flag_hasPriorObservation_x && (prm_binding_call_x_int_val_flag_isSamePass_x || !prm_binding_call_x_int_val_flag_isSameCode_x || !prm_binding_call_x_int_val_flag_isSamePosition_x);
}

unsigned ext_binding_call_get_cornerBit_x_x_uint_bit(int prm_binding_call_x_int_val_idx_corner_elem) {
    return (unsigned)prm_binding_call_x_int_val_idx_corner_elem<4 ? 1u<<(unsigned)prm_binding_call_x_int_val_idx_corner_elem : 0u;
}
