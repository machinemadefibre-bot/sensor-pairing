#ifndef mac_binding_any_x_x_x_flag_isHeaderIncluded_x
#define mac_binding_any_x_x_x_flag_isHeaderIncluded_x
enum tag_binding_any_x_enumStatus_val_type_status_x {
    file_binding_any_x_int_val_cnst_off_x = -1,
    file_binding_any_x_int_val_cnst_accept_x = 0,
    file_binding_any_x_int_val_cnst_optional_x = 1,
    file_binding_any_x_int_val_cnst_missing_x = 2,
    file_binding_any_x_int_val_cnst_format_x = 3,
    file_binding_any_x_int_val_cnst_duplicate_x = 4,
    file_binding_any_x_int_val_cnst_unverified_x = 5,
    file_binding_any_x_int_val_cnst_mismatch_x = 6,
    file_binding_any_x_int_val_cnst_multiple_x = 7
};
unsigned ext_binding_call_get_cornerBit_x_x_uint_bit(int prm_binding_call_x_int_val_idx_corner_elem);
int logical_slot(int prm_binding_call_x_int_val_idx_pass_elem, int prm_binding_call_x_int_val_idx_physicalSlot_elem);
int ext_binding_call_get_pairingDecision_x_x_int_x(int prm_binding_call_x_int_val_idx_slot_elem,
    int prm_binding_call_x_int_val_in_expectedDeviceType_x,
    int prm_binding_call_x_int_val_flag_isPresent_x,
    int prm_binding_call_x_int_val_flag_isValid_x,
    int prm_binding_call_x_int_val_in_actualDeviceType_x);
int ext_binding_call_get_targetType_x_x_int_x(
    int prm_binding_call_x_int_val_idx_slot_elem, int prm_binding_call_x_int_val_in_configuredDeviceType_x);
int ext_binding_call_is_distinctObservation_x_x_int_x(int prm_binding_call_x_int_val_flag_hasPriorObservation_x,
    int prm_binding_call_x_int_val_flag_isSamePass_x,
    int prm_binding_call_x_int_val_flag_isSameCode_x,
    int prm_binding_call_x_int_val_flag_isSamePosition_x);
enum { file_binding_any_x_int_val_cnst_lineBatch_row=128, file_binding_any_x_int_val_cnst_maximumSamplingSide_px=4096 };
int ext_binding_call_is_validPhoto_x_x_int_x(
    unsigned prm_binding_call_x_uint_val_dim_width_px, unsigned prm_binding_call_x_uint_val_dim_height_px);
int ext_binding_call_is_validStripe_x_x_int_x(unsigned prm_binding_call_x_uint_val_dim_height_px,
    unsigned prm_binding_call_x_uint_val_cnt_loadedRow_row,
    unsigned prm_binding_call_x_uint_val_cnt_stripeRow_row);
int ext_binding_call_is_validRegion_x_x_int_x(int prm_binding_call_x_int_val_dim_width_px,int prm_binding_call_x_int_val_dim_height_px);
#endif
