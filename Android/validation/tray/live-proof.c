#include <assert.h>
#include "../../engine/live.c"

/* One inductive transition. Any payload and world coordinates may be
   present. The input booleans select valid prior and incoming states. */
void external_liveProof_callerThread_x_void_function_result_verifyTransition_x(
    _Bool parameter_liveProof_callerThread_x_bool_value_flag_locked_x,
    _Bool parameter_liveProof_callerThread_x_bool_value_flag_gap_x,
    _Bool parameter_liveProof_callerThread_x_bool_value_flag_tracked_x,
    _Bool parameter_liveProof_callerThread_x_bool_value_flag_mismatch_x,
    int parameter_liveProof_callerThread_x_int_value_input_status_x,
    unsigned parameter_liveProof_callerThread_x_unsignedInt_value_input_scannedMask_x,
    unsigned parameter_liveProof_callerThread_x_unsignedInt_value_input_matchMask_x,
    _Bool parameter_liveProof_callerThread_x_bool_value_flag_priorAccepted_x,
    _Bool parameter_liveProof_callerThread_x_bool_value_flag_priorConflict_x,
    _Bool parameter_liveProof_callerThread_x_bool_value_flag_multiple_x,
    _Bool parameter_liveProof_callerThread_x_bool_value_flag_disagree_x,
    _Bool parameter_liveProof_callerThread_x_bool_value_flag_accepted_x) {
    double *local_liveProof_callerThread_borrowed_double_ptr_state_session_x=
        external_liveTray_workerThread_borrowed_double_functionPtr_result_acquireSession_x();
    local_liveProof_callerThread_borrowed_double_ptr_state_session_x[0]=parameter_liveProof_callerThread_x_bool_value_flag_locked_x;
    local_liveProof_callerThread_borrowed_double_ptr_state_session_x[1]=parameter_liveProof_callerThread_x_bool_value_flag_gap_x;
    int local_liveProof_callerThread_x_int_value_result_gate_x=external_liveTray_workerThread_x_int_function_result_beginFrame_x(
        parameter_liveProof_callerThread_x_int_value_input_status_x,
        parameter_liveProof_callerThread_x_bool_value_flag_tracked_x,
        parameter_liveProof_callerThread_x_unsignedInt_value_input_scannedMask_x,
        parameter_liveProof_callerThread_x_unsignedInt_value_input_matchMask_x,
        parameter_liveProof_callerThread_x_bool_value_flag_mismatch_x);
    if (local_liveProof_callerThread_x_int_value_result_gate_x==1 && parameter_liveProof_callerThread_x_bool_value_flag_tracked_x) {
        assert(parameter_liveProof_callerThread_x_bool_value_flag_locked_x);
        assert(!parameter_liveProof_callerThread_x_bool_value_flag_mismatch_x);
        assert(parameter_liveProof_callerThread_x_int_value_input_status_x==1);
        assert(!parameter_liveProof_callerThread_x_bool_value_flag_gap_x ||
               (parameter_liveProof_callerThread_x_unsignedInt_value_input_scannedMask_x &
                parameter_liveProof_callerThread_x_unsignedInt_value_input_matchMask_x));
    }
    if (parameter_liveProof_callerThread_x_int_value_input_status_x==-1) {
        assert(local_liveProof_callerThread_x_int_value_result_gate_x==0);
        assert(local_liveProof_callerThread_borrowed_double_ptr_state_session_x[1]==1);
        if (!(parameter_liveProof_callerThread_x_unsignedInt_value_input_scannedMask_x &
              parameter_liveProof_callerThread_x_unsignedInt_value_input_matchMask_x))
            assert(local_liveProof_callerThread_borrowed_double_ptr_state_session_x[0]==0);
    }
    double local_liveProof_callerThread_owned_double_array5_state_slot_x[5]={0};
    double local_liveProof_callerThread_owned_double_array12_input_row_x[12]={0};
    local_liveProof_callerThread_owned_double_array5_state_slot_x[0]=parameter_liveProof_callerThread_x_bool_value_flag_priorAccepted_x?1:2;
    local_liveProof_callerThread_owned_double_array5_state_slot_x[1]=parameter_liveProof_callerThread_x_bool_value_flag_priorConflict_x;
    local_liveProof_callerThread_owned_double_array12_input_row_x[0]=parameter_liveProof_callerThread_x_bool_value_flag_multiple_x?2:1;
    local_liveProof_callerThread_owned_double_array12_input_row_x[1]=parameter_liveProof_callerThread_x_bool_value_flag_multiple_x;
    local_liveProof_callerThread_owned_double_array12_input_row_x[7]=parameter_liveProof_callerThread_x_bool_value_flag_disagree_x;
    int local_liveProof_callerThread_x_int_value_result_decision_x=internal_liveTray_workerThread_x_int_function_result_mergeObservation_x(
        local_liveProof_callerThread_owned_double_array5_state_slot_x,
        local_liveProof_callerThread_owned_double_array12_input_row_x,
        parameter_liveProof_callerThread_x_bool_value_flag_accepted_x,
        parameter_liveProof_callerThread_x_bool_value_flag_tracked_x);
    if (parameter_liveProof_callerThread_x_bool_value_flag_priorConflict_x ||
        parameter_liveProof_callerThread_x_bool_value_flag_multiple_x ||
        (parameter_liveProof_callerThread_x_bool_value_flag_priorAccepted_x &&
         parameter_liveProof_callerThread_x_bool_value_flag_disagree_x)) {
        assert(local_liveProof_callerThread_owned_double_array5_state_slot_x[1]==1);
        assert(local_liveProof_callerThread_x_int_value_result_decision_x<=0);
    }
    if (parameter_liveProof_callerThread_x_bool_value_flag_priorAccepted_x &&
        parameter_liveProof_callerThread_x_bool_value_flag_tracked_x)
        assert(local_liveProof_callerThread_x_int_value_result_decision_x<=0);
}
