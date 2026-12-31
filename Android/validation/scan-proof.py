"""Check the actual marker, slot and close-up schedules with abstract pixel work."""
from pathlib import Path
import subprocess as sp
import sys, tempfile

home = Path(__file__).resolve().parents[1]
out = Path(sys.argv[1]).resolve() if len(sys.argv)>1 else home/'out'/'scan-proof'
out.mkdir(exist_ok=True, parents=True)
src = (home/'engine/vision.c').read_text(encoding='utf8')

def part(a, b='\n}', text=src):
    start = text.index(a)
    return text[start:text.index(b, start)]

# Keep the production branching, modelling successful pixel operations and arbitrary
# failures/ambiguities. Simulate the main slot pass without a detected payload.
facade = r'''
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#include "binding.h"
#include "quirc_internal.h"
@FILTERS@;
@POINT@
@REJECTED@
static unsigned proofScan_generate_choice(void){unsigned choice; __CPROVER_havoc_object(&choice); return choice;}
static int vision_wrk_fatalError,vision_wrk_isCalibrated,vision_wrk_cornerIssue,vision_wrk_ambiguityStatus;
static int proofScan_stepCount_elem,proofScan_side_px,proofScan_tileIndex_elem,proofScan_passCount_elem,proofScan_sharpenPassCount_elem,proofScan_frameCount_frm;
static int proofScan_isCalibrated,proofScan_isCloseUp,proofScan_lastScaleIndex_elem,proofScan_hasFailed;
static unsigned vision_wrk_width_px,vision_wrk_height_px=400,vision_wrk_loadedRowCount_row=400,vision_wrk_cornerPresenceMask_bit;
static unsigned proofScan_fullScaleIndex_elem;
static char vision_wrk_own_payload_byte[QUIRC_MAX_PAYLOAD+1];
static uint8_t proofScan_sourcePixel_px,*vision_wrk_own_grayscaleImage_px=&proofScan_sourcePixel_px,*vision_wrk_own_workBuffer_px=&proofScan_sourcePixel_px;
static struct quirc proofScan_decoder,*vision_wrk_own_decoder=&proofScan_decoder;
static int tray_wrk_protocolVersion,tray_wrk_isCloseUp;
static char tray_wrk_own_doorIdentifier_byte[QUIRC_MAX_PAYLOAD+1];
static double motion_wrk_own_projection[90];
static int tray_wrk_faceSlotCount_elem;
uint8_t *quirc_begin(struct quirc *bor_decoder,int *bor_width_px,int *bor_height_px){return &proofScan_sourcePixel_px;}
static void vision_wrk_extract_region(uint8_t *bor_buffer_px,unsigned horizontalCoordinate_px,unsigned verticalCoordinate_px,double scale){proofScan_frameCount_frm++;}
static void vision_wrk_denoise_image(uint8_t *bor_buffer_px){}
static void candidate_wrk_clear_state(void){}
static void assist_wrk_clear_state(void){}
static void candidate_wrk_scan_polarity(void){}
static void motion_wrk_search_region(void){}
static void tray_wrk_search_neighbor(void){}
static void candidate_wrk_detect_code(int mode){}
static void candidate_wrk_restore_region(double halfWidth_mm,double halfHeight_mm){}
static void hybrid_wrk_invert_image(void){}
static void assist_wrk_start_pass(int slotIndex_elem,double horizontalCenter_mm,double verticalCenter_mm,double halfWidth_mm,double halfHeight_mm){}
static int tray_wrk_calibrate_tray(void){return vision_wrk_cornerPresenceMask_bit==15 ? proofScan_isCalibrated : -1;}
static uint8_t *vision_wrk_prepare_imageBuffer_bor_px(int width_px,int height_px,int mode) {
    proofScan_hasFailed=proofScan_generate_choice()==0;
    return proofScan_hasFailed?NULL:&proofScan_sourcePixel_px;
}
static void vision_wrk_scan_marker(uint8_t *bor_buffer_px,enum pixel_filter filter,unsigned horizontalCoordinate_px,unsigned verticalCoordinate_px,double scale) {
    static const int own_side_px[]={4096,4096,4096,4096,1750,2160,2160,1920,960,1280,1536,1536,2560,2560,1800,1800,1800,1800};
    static const int own_filter[]={pixel_original,pixel_original,pixel_original,pixel_original,pixel_original,pixel_localThreshold,pixel_unbiased,
        pixel_original,pixel_original,pixel_original,pixel_localThreshold,pixel_unbiased,pixel_filtered,pixel_lowContrast,pixel_filtered,pixel_filtered,pixel_filtered,pixel_filtered};
    /* Repeated native-resolution searches can be skipped.
       Too few markers can trigger double-resolution retries. */
    static const int own_reducedPass_elem[]={4,5,6,12,13,14,15,16,17};
    assert(!vision_wrk_fatalError);
    if (vision_wrk_width_px==300 && proofScan_stepCount_elem==9) {
        assert(filter==pixel_localThreshold && scale==0.5 && __builtin_popcount(vision_wrk_cornerPresenceMask_bit)<3);
    } else {
        assert(proofScan_stepCount_elem>=0 && proofScan_stepCount_elem<(vision_wrk_width_px==300?9:18));
        int passIndex_elem=vision_wrk_width_px==300?own_reducedPass_elem[proofScan_stepCount_elem]:proofScan_stepCount_elem;
        assert(proofScan_side_px==own_side_px[passIndex_elem] && filter==own_filter[passIndex_elem]);
        assert(proofScan_tileIndex_elem==(passIndex_elem<4?passIndex_elem:passIndex_elem<14?-1:passIndex_elem-14));
    }
    vision_wrk_cornerPresenceMask_bit|=proofScan_generate_choice()&15;
    if(proofScan_generate_choice()==1) vision_wrk_fatalError=-2;
    proofScan_stepCount_elem++;
}
static void vision_wrk_find_marker(enum pixel_filter attempt,int maximumSide_px,int split) {
    proofScan_side_px=maximumSide_px; proofScan_tileIndex_elem=split;
    unsigned horizontalOrigin_px=0,verticalOrigin_px=0; double scale=1;
    uint8_t *bor_buffer_px=proofScan_generate_choice()?&proofScan_sourcePixel_px:NULL;
@FIND@
}
@LOCATE@
static void vision_wrk_read_area(recovery_rejectedGridList *bor_failureList, uint8_t *bor_buffer_px,enum pixel_filter filter,double scale,double halfWidth_mm,double halfHeight_mm,double phaseOffset_px,const void *bor_origin_px){
    static const int own_slotFilter[]={pixel_original,pixel_unbiased,pixel_localThreshold,pixel_hybridThreshold,pixel_original,pixel_hybridThreshold,
        pixel_original,pixel_unbiased,pixel_localThreshold,pixel_original,pixel_unbiased,pixel_localThreshold,
        pixel_original,pixel_localThreshold,pixel_original,pixel_localThreshold,pixel_original,pixel_localThreshold,
        pixel_original,pixel_localThreshold,pixel_original,pixel_original,pixel_original,pixel_localThreshold,pixel_original,pixel_original,pixel_original,pixel_localThreshold,pixel_original,pixel_original};
    assert(!vision_wrk_ambiguityStatus);
    if (proofScan_isCloseUp) {
        int localPassIndex_elem=2*proofScan_lastScaleIndex_elem+1;
        assert(proofScan_passCount_elem<localPassIndex_elem+5);
        assert(filter==(proofScan_passCount_elem==localPassIndex_elem?pixel_localThreshold:proofScan_passCount_elem==localPassIndex_elem+2||proofScan_passCount_elem==localPassIndex_elem+4?pixel_hybridThreshold:
               proofScan_passCount_elem==localPassIndex_elem+3||(proofScan_passCount_elem<localPassIndex_elem && !(proofScan_passCount_elem%2))?pixel_original:pixel_unbiased));
    } else assert(proofScan_passCount_elem<30 && filter==own_slotFilter[proofScan_passCount_elem]);
    if(proofScan_generate_choice()==2) vision_wrk_ambiguityStatus=1;
    proofScan_passCount_elem++;
}
static void vision_wrk_filter_localNeighborhood(uint8_t *bor_buffer_px,int radius_px,enum pixel_filter filter){
    assert(!vision_wrk_ambiguityStatus && proofScan_passCount_elem==20+4*(proofScan_sharpenPassCount_elem/2)+proofScan_sharpenPassCount_elem%2 && radius_px==(proofScan_sharpenPassCount_elem%2?7:5) && filter==pixel_sharpen);
    proofScan_sharpenPassCount_elem++;
}
static void proofScan_validate_slotSchedule(void){
@SLOT1@
            assert(pitchIndex_elem<3 && proofScan_passCount_elem==(pitchIndex_elem?pitchIndex_elem==1?12:18:0));
            assert(vision_wrk_own_samplingPitch_pxPerMm[pitchIndex_elem]==(pitchIndex_elem==0?8.:pitchIndex_elem==1?16.:12.));
            double samplingDensity_pxPerMm=vision_wrk_own_samplingPitch_pxPerMm[pitchIndex_elem];
            double halfWidth_mm=1,halfHeight_mm=1;
            uint8_t *bor_destination_px=&proofScan_sourcePixel_px;
            for (int detail=0; detail<3 && !vision_wrk_ambiguityStatus; detail++) {
                double phaseOffset_px=detail==2 ? .5 : 0;
@SLOT2@
}
static void vision_wrk_start_area(void){vision_wrk_ambiguityStatus=0;}
@SINGLE@
static void proofScan_validate_singleSchedule(unsigned fullScaleIndex_elem) {
    proofScan_fullScaleIndex_elem=fullScaleIndex_elem;
    proofScan_isCloseUp=1; proofScan_passCount_elem=vision_wrk_ambiguityStatus=0;
    proofScan_lastScaleIndex_elem=fullScaleIndex_elem<3?fullScaleIndex_elem:2;
    const char *bor_payload_byte=vision_wrk_read_singleCode_bor_byte();
    assert(bor_payload_byte==(proofScan_hasFailed?NULL:vision_wrk_own_payload_byte));
    if(bor_payload_byte&&!vision_wrk_ambiguityStatus)assert(proofScan_passCount_elem==2*proofScan_lastScaleIndex_elem+6);
}
void proofScan_validate_schedule(_Bool isLarge,_Bool isValid,_Bool isReady,unsigned fullScaleIndex_elem) {
    __CPROVER_assume(fullScaleIndex_elem<=3);
    vision_wrk_width_px=isLarge?3000:300;
    proofScan_isCalibrated=isValid;
    if(!isReady)vision_wrk_loadedRowCount_row=0;
    int location=vision_wrk_locate_marker();
    if(!isReady){assert(location==-3);assert(!proofScan_stepCount_elem);assert(vision_wrk_read_singleCode_bor_byte()==NULL);return;}
    assert(vision_wrk_own_decoder->finderSpan_module==0);
    if(!vision_wrk_fatalError && !proofScan_hasFailed) {
        assert(isLarge?proofScan_stepCount_elem==18:proofScan_stepCount_elem==9||proofScan_stepCount_elem==10);
        assert(proofScan_frameCount_frm==proofScan_stepCount_elem-(isLarge?3:2));
    }
    if(vision_wrk_fatalError)assert(location==vision_wrk_fatalError);
    if(!vision_wrk_fatalError && !proofScan_hasFailed && vision_wrk_cornerPresenceMask_bit<15)assert(location==-1);
    if(proofScan_hasFailed)assert(location==-3);
    assert((location==1)==(!vision_wrk_fatalError && !proofScan_hasFailed && vision_wrk_cornerPresenceMask_bit==15 && proofScan_isCalibrated));
    proofScan_validate_slotSchedule();
    if(!vision_wrk_ambiguityStatus)assert(proofScan_passCount_elem==30 && proofScan_sharpenPassCount_elem==6);
    proofScan_validate_singleSchedule(fullScaleIndex_elem);
}
'''
pieces = dict(
    POINT=part('typedef struct { double horizontalCoordinate', '\n'),
    REJECTED=part('typedef struct {\n    unsigned rejectedGridCount_elem;', '\n\n', (home/'engine/recover.h').read_text(encoding='utf8')),
    FILTERS=part('enum pixel_filter {',';',(home/'engine/pixels.h').read_text(encoding='utf8')),
    FIND=part('    if (!bor_buffer_px) {vision_wrk_fatalError=-3;return;}'),
    LOCATE=part('int vision_wrk_process_markerPass(')+'\n}\n'+part('int vision_wrk_locate_marker(void)')+'\n}',
    SINGLE=part('int vision_wrk_process_singleCodePass(','int vision_wrk_get_ambiguityStatus(void)').replace('fmax(1,fmax(vision_wrk_width_px,vision_wrk_height_px)/own_sideList[passIndex_elem])','(passIndex_elem==proofScan_fullScaleIndex_elem?1:2)'),
    SLOT1=part('const double vision_wrk_own_samplingPitch_pxPerMm[] =',';')+';\n'+part('    for (size_t pitchIndex_elem=0;pitchIndex_elem<sizeof vision_wrk_own_samplingPitch_pxPerMm','        double samplingDensity_pxPerMm=fmin'),
    SLOT2=part('                if (!detail || !*vision_wrk_own_payload_byte)', '\n    }\n    candidate_wrk_restore_region(halfWidth_mm,halfHeight_mm);').replace('lround(samplingDensity_pxPerMm*secondIndex_elem/5)','(samplingDensity_pxPerMm*secondIndex_elem/5+0.5)'))
for key,value in pieces.items():
    facade=facade.replace('@'+key+'@',value)
(out/'scan.c').write_text(facade,encoding='utf8')
with tempfile.TemporaryDirectory() as tmp:
    work=Path(tmp)
    (work/'scan.c').write_text(facade,encoding='utf8')
    for unit in ('engine/binding.h','vendor/quirc/quirc.h','vendor/quirc/quirc_internal.h'):
        (work/Path(unit).name).write_bytes((home/unit).read_bytes())
    vc=r'C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat'
    # Reachability runs only after the assertions and loop bounds have been
    # proved. Avoid duplicating those assertions as path constraints.
    for name,opts in [('proof','--unwinding-assertions --bounds-check --pointer-check --signed-overflow-check --unsigned-overflow-check --undefined-shift-check --trace'),('reach','--cover location --slice-formula --cover-failed-assertions')]:
        cmd='cbmc --32 scan.c --function '+'proofScan_validate_schedule'+' --unwind 19 --drop-unused-functions '+opts
        (work/'verify.cmd').write_text('@echo off\ncall "'+vc+'" >nul\n'+cmd+'\n',encoding='ascii')
        log=out/('scan-'+name+'.txt')
        with log.open('wb') as output:
            sp.run(['cmd.exe','/d','/c','verify.cmd'],cwd=work,stdout=output,stderr=sp.STDOUT,check=True)
        print(log.read_text(errors='replace').splitlines()[-1])
