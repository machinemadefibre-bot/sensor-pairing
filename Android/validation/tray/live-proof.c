#include <assert.h>
#include "../../engine/live.c"

/* One inductive transition. Any payload and world coordinates may be
   present. The input booleans select valid prior and incoming states. */
void ext_proofLiveTray_call_validate_transition_x_x_void_x(
    _Bool prm_proofLiveTray_call_x_bool_val_flag_isLocked_x,
    _Bool prm_proofLiveTray_call_x_bool_val_flag_hasGap_x,
    _Bool prm_proofLiveTray_call_x_bool_val_flag_isTracked_x,
    _Bool prm_proofLiveTray_call_x_bool_val_flag_hasMismatch_x,
    int prm_proofLiveTray_call_x_int_val_stat_frame_x,
    unsigned prm_proofLiveTray_call_x_uint_val_in_scannedMask_bit,
    unsigned prm_proofLiveTray_call_x_uint_val_in_matchMask_bit,
    _Bool prm_proofLiveTray_call_x_bool_val_flag_isPriorAccepted_x,
    _Bool prm_proofLiveTray_call_x_bool_val_flag_hasPriorConflict_x,
    _Bool prm_proofLiveTray_call_x_bool_val_flag_hasMultipleCode_x,
    _Bool prm_proofLiveTray_call_x_bool_val_flag_hasDisagreement_x,
    _Bool prm_proofLiveTray_call_x_bool_val_flag_isAccepted_x) {
    double *loc_proofLiveTray_call_bor_dbl_ptr_stat_session_x=
        external_liveTray_workerThread_borrowed_double_functionPtr_result_acquireSession_x();
    loc_proofLiveTray_call_bor_dbl_ptr_stat_session_x[0]=prm_proofLiveTray_call_x_bool_val_flag_isLocked_x;
    loc_proofLiveTray_call_bor_dbl_ptr_stat_session_x[1]=prm_proofLiveTray_call_x_bool_val_flag_hasGap_x;
    loc_proofLiveTray_call_bor_dbl_ptr_stat_session_x[2]=prm_proofLiveTray_call_x_uint_val_in_scannedMask_bit;
    loc_proofLiveTray_call_bor_dbl_ptr_stat_session_x[4]=prm_proofLiveTray_call_x_bool_val_flag_isPriorAccepted_x;
    int loc_proofLiveTray_call_x_int_val_res_frameGate_x=external_liveTray_workerThread_x_int_function_result_beginFrame_x(
        prm_proofLiveTray_call_x_int_val_stat_frame_x,
        prm_proofLiveTray_call_x_bool_val_flag_isTracked_x,
        prm_proofLiveTray_call_x_uint_val_in_scannedMask_bit,
        prm_proofLiveTray_call_x_uint_val_in_matchMask_bit,
        prm_proofLiveTray_call_x_bool_val_flag_hasMismatch_x);
    if (loc_proofLiveTray_call_x_int_val_res_frameGate_x==1 && prm_proofLiveTray_call_x_bool_val_flag_isTracked_x) {
        assert(prm_proofLiveTray_call_x_bool_val_flag_isLocked_x);
        assert(!prm_proofLiveTray_call_x_bool_val_flag_hasMismatch_x);
        assert(prm_proofLiveTray_call_x_int_val_stat_frame_x==1);
        assert(prm_proofLiveTray_call_x_uint_val_in_scannedMask_bit &
               prm_proofLiveTray_call_x_uint_val_in_matchMask_bit);
    }
    if (prm_proofLiveTray_call_x_int_val_stat_frame_x==-1) {
        assert(loc_proofLiveTray_call_x_int_val_res_frameGate_x==0);
        assert(loc_proofLiveTray_call_bor_dbl_ptr_stat_session_x[0]==prm_proofLiveTray_call_x_bool_val_flag_isLocked_x);
        assert(loc_proofLiveTray_call_bor_dbl_ptr_stat_session_x[1]==
               !(prm_proofLiveTray_call_x_uint_val_in_scannedMask_bit &
                 prm_proofLiveTray_call_x_uint_val_in_matchMask_bit));
        assert(loc_proofLiveTray_call_bor_dbl_ptr_stat_session_x[2]==prm_proofLiveTray_call_x_uint_val_in_scannedMask_bit);
        assert(loc_proofLiveTray_call_bor_dbl_ptr_stat_session_x[4]==prm_proofLiveTray_call_x_bool_val_flag_isPriorAccepted_x);
    }
    if (prm_proofLiveTray_call_x_int_val_stat_frame_x==1 && prm_proofLiveTray_call_x_bool_val_flag_hasMismatch_x) {
        assert(loc_proofLiveTray_call_x_int_val_res_frameGate_x==-2);
        assert(loc_proofLiveTray_call_bor_dbl_ptr_stat_session_x[2]==0);
        assert(loc_proofLiveTray_call_bor_dbl_ptr_stat_session_x[4]==0);
    }
    double loc_proofLiveTray_call_own_dbl_arr5_stat_slot_x[5]={0};
    double loc_proofLiveTray_call_own_dbl_arr12_in_observationRow_x[12]={0};
    loc_proofLiveTray_call_own_dbl_arr5_stat_slot_x[0]=prm_proofLiveTray_call_x_bool_val_flag_isPriorAccepted_x?1:2;
    loc_proofLiveTray_call_own_dbl_arr5_stat_slot_x[1]=prm_proofLiveTray_call_x_bool_val_flag_hasPriorConflict_x;
    loc_proofLiveTray_call_own_dbl_arr12_in_observationRow_x[0]=prm_proofLiveTray_call_x_bool_val_flag_hasMultipleCode_x?2:1;
    loc_proofLiveTray_call_own_dbl_arr12_in_observationRow_x[1]=prm_proofLiveTray_call_x_bool_val_flag_hasMultipleCode_x;
    loc_proofLiveTray_call_own_dbl_arr12_in_observationRow_x[7]=prm_proofLiveTray_call_x_bool_val_flag_hasDisagreement_x;
    int loc_proofLiveTray_call_x_int_val_res_mergeDecision_x=int_liveTray_wrk_merge_observation_x_x_int_x(
        loc_proofLiveTray_call_own_dbl_arr5_stat_slot_x,
        loc_proofLiveTray_call_own_dbl_arr12_in_observationRow_x,
        prm_proofLiveTray_call_x_bool_val_flag_isAccepted_x,
        prm_proofLiveTray_call_x_bool_val_flag_isTracked_x);
    if (prm_proofLiveTray_call_x_bool_val_flag_hasPriorConflict_x ||
        prm_proofLiveTray_call_x_bool_val_flag_hasMultipleCode_x ||
        (prm_proofLiveTray_call_x_bool_val_flag_isPriorAccepted_x &&
         prm_proofLiveTray_call_x_bool_val_flag_hasDisagreement_x)) {
        assert(loc_proofLiveTray_call_own_dbl_arr5_stat_slot_x[1]==1);
        assert(loc_proofLiveTray_call_x_int_val_res_mergeDecision_x<=0);
    }
    if (prm_proofLiveTray_call_x_bool_val_flag_isPriorAccepted_x &&
        prm_proofLiveTray_call_x_bool_val_flag_isTracked_x)
        assert(loc_proofLiveTray_call_x_int_val_res_mergeDecision_x<=0);
}
