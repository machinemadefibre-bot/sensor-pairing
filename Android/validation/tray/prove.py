from pathlib import Path
import subprocess
here=Path(__file__).resolve().parent
tray=Path('engine/tray.h').read_text()
gate=tray[tray.index('static int file_tray_worker_status_x_fnVal_int_calibrateTray_x'):]
model=r"""
#include <assert.h>
unsigned count;
int fatal;
char file_tray_worker_identity_own_arr_char_door_x[2];
int local_proof_caller_choice_own_val_int_restore_x;
int local_proof_caller_choice_own_val_int_valid_x;
int file_tray_worker_status_x_fnVal_int_fitTray_x(void){return local_proof_caller_choice_own_val_int_valid_x;}
int calibrate(void){return local_proof_caller_choice_own_val_int_valid_x;}
void file_tray_worker_refine_x_fn_void_revisit_x(int arg_proof_caller_index_own_val_int_idx_x){
    assert(arg_proof_caller_index_own_val_int_idx_x>=0 && arg_proof_caller_index_own_val_int_idx_x<4);
    assert((count ^ (1u << arg_proof_caller_index_own_val_int_idx_x))==15u);
    if(local_proof_caller_choice_own_val_int_restore_x) count=15;
}
""" +gate+r"""
void api_proof_caller_goal_x_fn_void_gate_x(unsigned arg_proof_caller_bits_own_val_uint_mask_x, _Bool arg_proof_caller_mode_own_val_bool_modern_x, _Bool arg_proof_caller_choice_own_val_bool_found_x, _Bool arg_proof_caller_choice_own_val_bool_ok_x) {
    count=arg_proof_caller_bits_own_val_uint_mask_x & 15u;
    file_tray_worker_identity_own_arr_char_door_x[0]=arg_proof_caller_mode_own_val_bool_modern_x;
    local_proof_caller_choice_own_val_int_restore_x=arg_proof_caller_choice_own_val_bool_found_x;
    local_proof_caller_choice_own_val_int_valid_x=arg_proof_caller_choice_own_val_bool_ok_x;
    unsigned local_proof_caller_total_own_val_uint_bits_x=(count&1)+((count>>1)&1)+((count>>2)&1)+((count>>3)&1);
    int local_proof_caller_result_own_val_int_status_x=file_tray_worker_status_x_fnVal_int_calibrateTray_x();
    assert(local_proof_caller_result_own_val_int_status_x == (local_proof_caller_total_own_val_uint_bits_x < (arg_proof_caller_mode_own_val_bool_modern_x ? 3 : 4) ? -1 : arg_proof_caller_choice_own_val_bool_ok_x));
}
"""
Path('out/gate.c').write_text(model)

for mode,flags in [('reach',['--cover','location']),('proof',['--bounds-check','--pointer-check','--signed-overflow-check','--unsigned-overflow-check','--undefined-shift-check','--unwinding-assertions','--trace'])]:
    with (here/(mode+'.txt')).open('wb') as dst:
        subprocess.run(['cbmc','out/gate.c','--function','api_proof_caller_goal_x_fn_void_gate_x','--unwind','5',*flags],stdout=dst,stderr=subprocess.STDOUT,check=True)

