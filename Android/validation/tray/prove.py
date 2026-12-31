from pathlib import Path
import subprocess
here=Path(__file__).resolve().parent
tray=Path('engine/tray.h').read_text()
gate=tray[tray.index('static int tray_wrk_calibrate_tray'):]
model=r"""
#include <assert.h>
#include <string.h>
#include "quirc.h"
static char vision_wrk_own_markerList_byte[4][QUIRC_MAX_PAYLOAD+1];
static unsigned vision_wrk_cornerPresenceMask_bit;
static int tray_wrk_faceSlotCount_elem;
static int vision_wrk_fatalError;
static char tray_wrk_own_doorIdentifier_byte[QUIRC_MAX_PAYLOAD+1];
int proofTray_shouldRestore;
int proofTray_isValid;
static int tray_wrk_fit_tray(void){return proofTray_isValid;}
static int vision_wrk_calibrate_projection(void){return proofTray_isValid;}
static void tray_wrk_revisit_landmark(int cornerIndex_elem){
    assert(cornerIndex_elem>=0 && cornerIndex_elem<4);
    assert((vision_wrk_cornerPresenceMask_bit ^ (1u << cornerIndex_elem))==15u);
    if(proofTray_shouldRestore) vision_wrk_cornerPresenceMask_bit=15;
}
""" +gate+r"""
void proofTray_validate_gate(unsigned markerMask_bit, _Bool isModern, _Bool isReceiver, _Bool isFound, _Bool isValid) {
    vision_wrk_cornerPresenceMask_bit=markerMask_bit & 15u;
    tray_wrk_faceSlotCount_elem=isReceiver ? 24 : 0;
    tray_wrk_own_doorIdentifier_byte[0]=isModern;
    proofTray_shouldRestore=isFound;
    proofTray_isValid=isValid;
    unsigned markerCount_elem=(vision_wrk_cornerPresenceMask_bit&1)+((vision_wrk_cornerPresenceMask_bit>>1)&1)+((vision_wrk_cornerPresenceMask_bit>>2)&1)+((vision_wrk_cornerPresenceMask_bit>>3)&1);
    int calibration=tray_wrk_calibrate_tray();
    assert(calibration == (markerCount_elem < (isModern || isReceiver ? 3 : 4) ? -1 : isValid));
}
"""
Path('out').mkdir(exist_ok=True)
Path('out/gate.c').write_text(model)

for mode,flags in [('reach',['--cover','location']),('proof',['--bounds-check','--pointer-check','--signed-overflow-check','--unsigned-overflow-check','--undefined-shift-check','--unwinding-assertions','--trace'])]:
    with (here/(mode+'.txt')).open('wb') as dst:
        subprocess.run(['cbmc','-Ivendor/quirc','out/gate.c','--function','proofTray_validate_gate','--unwind','5',*flags],stdout=dst,stderr=subprocess.STDOUT,check=True)

