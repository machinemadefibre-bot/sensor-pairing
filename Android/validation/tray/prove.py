from pathlib import Path
import subprocess
here=Path(__file__).resolve().parent
tray=Path('engine/tray.h').read_text()
gate=tray[tray.index('static int int_tray_wrk_calibrate_tray_x_x_int_x'):]
model=r"""
#include <assert.h>
#include <string.h>
#include "quirc.h"
static char int_vision_wrk_own_char_arr4Arr8897_stat_markerList_byte[4][QUIRC_MAX_PAYLOAD+1];
static unsigned int_vision_wrk_x_uint_val_mask_cornerPresence_bit;
static int int_tray_wrk_x_int_val_cnt_faceSlot_elem;
static int int_vision_wrk_x_int_val_err_fatalError_x;
static char int_tray_wrk_own_char_arr8897_identity_door_byte[QUIRC_MAX_PAYLOAD+1];
int ext_proofTray_call_x_int_val_flag_shouldRestore_x;
int ext_proofTray_call_x_int_val_flag_isValid_x;
static int int_tray_wrk_fit_tray_x_x_int_x(void){return ext_proofTray_call_x_int_val_flag_isValid_x;}
static int int_vision_wrk_calibrate_projection_x_x_int_x(void){return ext_proofTray_call_x_int_val_flag_isValid_x;}
static void int_tray_wrk_revisit_landmark_x_x_void_x(int prm_proofTray_call_x_int_val_idx_corner_elem){
    assert(prm_proofTray_call_x_int_val_idx_corner_elem>=0 && prm_proofTray_call_x_int_val_idx_corner_elem<4);
    assert((int_vision_wrk_x_uint_val_mask_cornerPresence_bit ^ (1u << prm_proofTray_call_x_int_val_idx_corner_elem))==15u);
    if(ext_proofTray_call_x_int_val_flag_shouldRestore_x) int_vision_wrk_x_uint_val_mask_cornerPresence_bit=15;
}
""" +gate+r"""
void ext_proofTray_call_validate_gate_x_x_void_x(unsigned prm_proofTray_call_x_uint_val_in_markerMask_bit, _Bool prm_proofTray_call_x_bool_val_flag_isModern_x, _Bool prm_proofTray_call_x_bool_val_flag_isReceiver_x, _Bool prm_proofTray_call_x_bool_val_flag_isFound_x, _Bool prm_proofTray_call_x_bool_val_flag_isValid_x) {
    int_vision_wrk_x_uint_val_mask_cornerPresence_bit=prm_proofTray_call_x_uint_val_in_markerMask_bit & 15u;
    int_tray_wrk_x_int_val_cnt_faceSlot_elem=prm_proofTray_call_x_bool_val_flag_isReceiver_x ? 24 : 0;
    int_tray_wrk_own_char_arr8897_identity_door_byte[0]=prm_proofTray_call_x_bool_val_flag_isModern_x;
    ext_proofTray_call_x_int_val_flag_shouldRestore_x=prm_proofTray_call_x_bool_val_flag_isFound_x;
    ext_proofTray_call_x_int_val_flag_isValid_x=prm_proofTray_call_x_bool_val_flag_isValid_x;
    unsigned loc_proofTray_call_x_uint_val_cnt_marker_elem=(int_vision_wrk_x_uint_val_mask_cornerPresence_bit&1)+((int_vision_wrk_x_uint_val_mask_cornerPresence_bit>>1)&1)+((int_vision_wrk_x_uint_val_mask_cornerPresence_bit>>2)&1)+((int_vision_wrk_x_uint_val_mask_cornerPresence_bit>>3)&1);
    int loc_proofTray_call_x_int_val_stat_calibration_x=int_tray_wrk_calibrate_tray_x_x_int_x();
    assert(loc_proofTray_call_x_int_val_stat_calibration_x == (loc_proofTray_call_x_uint_val_cnt_marker_elem < (prm_proofTray_call_x_bool_val_flag_isModern_x || prm_proofTray_call_x_bool_val_flag_isReceiver_x ? 3 : 4) ? -1 : prm_proofTray_call_x_bool_val_flag_isValid_x));
}
"""
Path('out').mkdir(exist_ok=True)
Path('out/gate.c').write_text(model)

for mode,flags in [('reach',['--cover','location']),('proof',['--bounds-check','--pointer-check','--signed-overflow-check','--unsigned-overflow-check','--undefined-shift-check','--unwinding-assertions','--trace'])]:
    with (here/(mode+'.txt')).open('wb') as dst:
        subprocess.run(['cbmc','-Ivendor/quirc','out/gate.c','--function','ext_proofTray_call_validate_gate_x_x_void_x','--unwind','5',*flags],stdout=dst,stderr=subprocess.STDOUT,check=True)

