from pathlib import Path
import subprocess
here=Path(__file__).resolve().parent
tray=Path('engine/tray.h').read_text()
gate=tray[tray.index('static int internal_tray_workerThread_x_int_function_state_calibrateTray_x'):]
model=r"""
#include <assert.h>
unsigned count;
int fatal;
char internal_tray_workerThread_owned_char_array_identity_door_x[2];
int local_proof_callerThread_owned_int_value_choice_restore_x;
int local_proof_callerThread_owned_int_value_choice_valid_x;
int internal_tray_workerThread_x_int_function_state_fitTray_x(void){return local_proof_callerThread_owned_int_value_choice_valid_x;}
int calibrate(void){return local_proof_callerThread_owned_int_value_choice_valid_x;}
void internal_tray_workerThread_x_void_function_refine_revisit_x(int parameter_proof_callerThread_owned_int_value_index_idx_x){
    assert(parameter_proof_callerThread_owned_int_value_index_idx_x>=0 && parameter_proof_callerThread_owned_int_value_index_idx_x<4);
    assert((count ^ (1u << parameter_proof_callerThread_owned_int_value_index_idx_x))==15u);
    if(local_proof_callerThread_owned_int_value_choice_restore_x) count=15;
}
""" +gate+r"""
void external_proof_callerThread_x_void_function_goal_gate_x(unsigned parameter_proof_callerThread_owned_unsignedInt_value_bits_mask_x, _Bool parameter_proof_callerThread_owned_bool_value_mode_modern_x, _Bool parameter_proof_callerThread_owned_bool_value_choice_found_x, _Bool parameter_proof_callerThread_owned_bool_value_choice_ok_x) {
    count=parameter_proof_callerThread_owned_unsignedInt_value_bits_mask_x & 15u;
    internal_tray_workerThread_owned_char_array_identity_door_x[0]=parameter_proof_callerThread_owned_bool_value_mode_modern_x;
    local_proof_callerThread_owned_int_value_choice_restore_x=parameter_proof_callerThread_owned_bool_value_choice_found_x;
    local_proof_callerThread_owned_int_value_choice_valid_x=parameter_proof_callerThread_owned_bool_value_choice_ok_x;
    unsigned local_proof_callerThread_owned_unsignedInt_value_total_bits_x=(count&1)+((count>>1)&1)+((count>>2)&1)+((count>>3)&1);
    int local_proof_callerThread_owned_int_value_result_status_x=internal_tray_workerThread_x_int_function_state_calibrateTray_x();
    assert(local_proof_callerThread_owned_int_value_result_status_x == (local_proof_callerThread_owned_unsignedInt_value_total_bits_x < (parameter_proof_callerThread_owned_bool_value_mode_modern_x ? 3 : 4) ? -1 : parameter_proof_callerThread_owned_bool_value_choice_ok_x));
}
"""
Path('out/gate.c').write_text(model)

for mode,flags in [('reach',['--cover','location']),('proof',['--bounds-check','--pointer-check','--signed-overflow-check','--unsigned-overflow-check','--undefined-shift-check','--unwinding-assertions','--trace'])]:
    with (here/(mode+'.txt')).open('wb') as dst:
        subprocess.run(['cbmc','out/gate.c','--function','external_proof_callerThread_x_void_function_goal_gate_x','--unwind','5',*flags],stdout=dst,stderr=subprocess.STDOUT,check=True)

