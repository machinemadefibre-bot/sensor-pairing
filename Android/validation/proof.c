#include <assert.h>
#include <limits.h>
#include "../engine/binding.h"
void ext_proofPairing_call_validate_binding_x_x_void_x(int prm_proofPairing_call_x_int_val_idx_trayPass_elem,
    int prm_proofPairing_call_x_int_val_idx_physicalSlot_elem,
    int prm_proofPairing_call_x_int_val_in_template_x,
    int prm_proofPairing_call_x_int_val_idx_targetSlot_elem,
    int prm_proofPairing_call_x_int_val_in_expectedType_x,
    int prm_proofPairing_call_x_int_val_flag_isPresent_x,
    int prm_proofPairing_call_x_int_val_flag_isValid_x,
    int prm_proofPairing_call_x_int_val_in_actualType_x,
    int prm_proofPairing_call_x_int_val_flag_isSamePosition_x) {
    unsigned loc_proofPairing_call_x_uint_val_res_cornerMask_bit =
        ext_binding_call_get_cornerBit_x_x_uint_bit(prm_proofPairing_call_x_int_val_idx_physicalSlot_elem);
    assert(
        loc_proofPairing_call_x_uint_val_res_cornerMask_bit == (prm_proofPairing_call_x_int_val_idx_physicalSlot_elem == 0      ? 1u
                                                                   : prm_proofPairing_call_x_int_val_idx_physicalSlot_elem == 1 ? 2u
                                                                   : prm_proofPairing_call_x_int_val_idx_physicalSlot_elem == 2 ? 4u
                                                                   : prm_proofPairing_call_x_int_val_idx_physicalSlot_elem == 3 ? 8u
                                                                                                                                : 0u));
    assert(
        (loc_proofPairing_call_x_uint_val_res_cornerMask_bit & ~15u) == 0 &&
        (!loc_proofPairing_call_x_uint_val_res_cornerMask_bit ||
            (loc_proofPairing_call_x_uint_val_res_cornerMask_bit & (loc_proofPairing_call_x_uint_val_res_cornerMask_bit - 1u)) == 0));
    assert((loc_proofPairing_call_x_uint_val_res_cornerMask_bit != 0) ==
           (prm_proofPairing_call_x_int_val_idx_physicalSlot_elem >= 0 && prm_proofPairing_call_x_int_val_idx_physicalSlot_elem < 4));
    int loc_proofPairing_call_x_int_val_idx_logicalSlot_elem =
        logical_slot(prm_proofPairing_call_x_int_val_idx_trayPass_elem, prm_proofPairing_call_x_int_val_idx_physicalSlot_elem);
    if (prm_proofPairing_call_x_int_val_idx_trayPass_elem == 0 && prm_proofPairing_call_x_int_val_idx_physicalSlot_elem >= 0 &&
        prm_proofPairing_call_x_int_val_idx_physicalSlot_elem <= 12)
        assert(loc_proofPairing_call_x_int_val_idx_logicalSlot_elem == prm_proofPairing_call_x_int_val_idx_physicalSlot_elem);
    else if (prm_proofPairing_call_x_int_val_idx_trayPass_elem == 1 && prm_proofPairing_call_x_int_val_idx_physicalSlot_elem >= 1 &&
             prm_proofPairing_call_x_int_val_idx_physicalSlot_elem <= 6) {
        assert(loc_proofPairing_call_x_int_val_idx_logicalSlot_elem>12 && loc_proofPairing_call_x_int_val_idx_logicalSlot_elem<=18);
        assert((loc_proofPairing_call_x_int_val_idx_logicalSlot_elem-1)%3==(prm_proofPairing_call_x_int_val_idx_physicalSlot_elem-1)%3);
        assert((loc_proofPairing_call_x_int_val_idx_logicalSlot_elem - 1) / 3 ==
               (prm_proofPairing_call_x_int_val_idx_physicalSlot_elem - 1) / 3 + 4);
    } else
        assert(loc_proofPairing_call_x_int_val_idx_logicalSlot_elem == -1);
    int loc_proofPairing_call_x_int_val_res_targetType_x = ext_binding_call_get_targetType_x_x_int_x(
        prm_proofPairing_call_x_int_val_idx_targetSlot_elem, prm_proofPairing_call_x_int_val_in_template_x);
    if(!prm_proofPairing_call_x_int_val_idx_targetSlot_elem) assert(loc_proofPairing_call_x_int_val_res_targetType_x==5);
    else if (prm_proofPairing_call_x_int_val_idx_targetSlot_elem < 1 || prm_proofPairing_call_x_int_val_idx_targetSlot_elem > 18 ||
             prm_proofPairing_call_x_int_val_in_template_x < 1 || prm_proofPairing_call_x_int_val_in_template_x > 4)
        assert(loc_proofPairing_call_x_int_val_res_targetType_x == file_binding_any_x_int_val_cnst_off_x);
    else assert(loc_proofPairing_call_x_int_val_res_targetType_x==prm_proofPairing_call_x_int_val_in_template_x);
    if (ext_binding_call_is_validRegion_x_x_int_x(
            prm_proofPairing_call_x_int_val_in_template_x, prm_proofPairing_call_x_int_val_idx_targetSlot_elem)) {
        assert(prm_proofPairing_call_x_int_val_in_template_x >= 2 && prm_proofPairing_call_x_int_val_idx_targetSlot_elem >= 2 &&
               prm_proofPairing_call_x_int_val_in_template_x <= 4096 && prm_proofPairing_call_x_int_val_idx_targetSlot_elem <= 4096);
        assert(prm_proofPairing_call_x_int_val_in_template_x - 1 < file_binding_any_x_int_val_cnst_maximumSamplingSide_px &&
               prm_proofPairing_call_x_int_val_idx_targetSlot_elem - 1 < file_binding_any_x_int_val_cnst_maximumSamplingSide_px);
    }
    if (ext_binding_call_is_validStripe_x_x_int_x((unsigned)prm_proofPairing_call_x_int_val_in_actualType_x,
            (unsigned)prm_proofPairing_call_x_int_val_flag_isPresent_x,
            (unsigned)prm_proofPairing_call_x_int_val_flag_isValid_x)) {
        assert((unsigned)prm_proofPairing_call_x_int_val_flag_isPresent_x + (unsigned)prm_proofPairing_call_x_int_val_flag_isValid_x <=
               (unsigned)prm_proofPairing_call_x_int_val_in_actualType_x);
        assert((unsigned)prm_proofPairing_call_x_int_val_flag_isValid_x<=file_binding_any_x_int_val_cnst_lineBatch_row);
    }
    if (ext_binding_call_is_validPhoto_x_x_int_x(
            (unsigned)prm_proofPairing_call_x_int_val_in_template_x, (unsigned)prm_proofPairing_call_x_int_val_idx_targetSlot_elem)) {
        assert((unsigned)prm_proofPairing_call_x_int_val_in_template_x > 0 &&
               (unsigned)prm_proofPairing_call_x_int_val_idx_targetSlot_elem > 0);
        assert((unsigned)prm_proofPairing_call_x_int_val_in_template_x*4*file_binding_any_x_int_val_cnst_lineBatch_row<=UINT_MAX);
        assert((unsigned)prm_proofPairing_call_x_int_val_in_template_x<=UINT_MAX/(4*file_binding_any_x_int_val_cnst_lineBatch_row));
    }
    int loc_proofPairing_call_x_int_val_flag_isAmbiguous_x =
        ext_binding_call_is_distinctObservation_x_x_int_x(prm_proofPairing_call_x_int_val_flag_isPresent_x,
            prm_proofPairing_call_x_int_val_flag_isValid_x,
            prm_proofPairing_call_x_int_val_in_actualType_x,
            prm_proofPairing_call_x_int_val_flag_isSamePosition_x);
    assert(!loc_proofPairing_call_x_int_val_flag_isAmbiguous_x ==
           (!prm_proofPairing_call_x_int_val_flag_isPresent_x ||
               (!prm_proofPairing_call_x_int_val_flag_isValid_x && prm_proofPairing_call_x_int_val_in_actualType_x &&
                   prm_proofPairing_call_x_int_val_flag_isSamePosition_x)));
    if (prm_proofPairing_call_x_int_val_flag_isPresent_x && prm_proofPairing_call_x_int_val_flag_isValid_x)
        assert(loc_proofPairing_call_x_int_val_flag_isAmbiguous_x);
    int loc_proofPairing_call_x_int_val_stat_pairingDecision_x =
        ext_binding_call_get_pairingDecision_x_x_int_x(prm_proofPairing_call_x_int_val_idx_targetSlot_elem,
            prm_proofPairing_call_x_int_val_in_expectedType_x,
            prm_proofPairing_call_x_int_val_flag_isPresent_x,
            prm_proofPairing_call_x_int_val_flag_isValid_x,
            prm_proofPairing_call_x_int_val_in_actualType_x);
    assert((loc_proofPairing_call_x_int_val_stat_pairingDecision_x == file_binding_any_x_int_val_cnst_accept_x) ==
           (prm_proofPairing_call_x_int_val_in_expectedType_x >= 0 && prm_proofPairing_call_x_int_val_flag_isPresent_x &&
               prm_proofPairing_call_x_int_val_flag_isValid_x && prm_proofPairing_call_x_int_val_in_actualType_x &&
               prm_proofPairing_call_x_int_val_in_actualType_x == prm_proofPairing_call_x_int_val_in_expectedType_x));
    assert((loc_proofPairing_call_x_int_val_stat_pairingDecision_x == file_binding_any_x_int_val_cnst_optional_x) ==
           (prm_proofPairing_call_x_int_val_idx_targetSlot_elem == 0 && prm_proofPairing_call_x_int_val_in_expectedType_x >= 0 &&
               !prm_proofPairing_call_x_int_val_flag_isPresent_x));
    assert((loc_proofPairing_call_x_int_val_stat_pairingDecision_x == file_binding_any_x_int_val_cnst_off_x) ==
           (prm_proofPairing_call_x_int_val_in_expectedType_x < 0));
    assert((loc_proofPairing_call_x_int_val_stat_pairingDecision_x == file_binding_any_x_int_val_cnst_mismatch_x) ==
           (prm_proofPairing_call_x_int_val_in_expectedType_x >= 0 && prm_proofPairing_call_x_int_val_flag_isPresent_x &&
               prm_proofPairing_call_x_int_val_flag_isValid_x && prm_proofPairing_call_x_int_val_in_actualType_x &&
               prm_proofPairing_call_x_int_val_in_actualType_x != prm_proofPairing_call_x_int_val_in_expectedType_x));
    assert((loc_proofPairing_call_x_int_val_stat_pairingDecision_x == file_binding_any_x_int_val_cnst_unverified_x) ==
           (prm_proofPairing_call_x_int_val_in_expectedType_x >= 0 && prm_proofPairing_call_x_int_val_flag_isPresent_x &&
               prm_proofPairing_call_x_int_val_flag_isValid_x && !prm_proofPairing_call_x_int_val_in_actualType_x));
}
