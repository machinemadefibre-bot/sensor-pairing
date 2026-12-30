"""Generate a symbolic scalar proof over the frozen sampling-axis and assist contract."""
from pathlib import Path
from hashlib import sha256
import re,sys,subprocess,json
src=Path(sys.argv[1])/'engine'
out=Path(sys.argv[2]).resolve()
out.mkdir(exist_ok=True)
names = {
    "interpolation":"idx_interpolation_px", "luminance":"in_luminance_x", "extent":"len_extent_px",
    "column":"idx_column_px", "block":"idx_block_blk", "tap":"idx_tap_px", "start":"off_start_px",
    "base":"off_base_px", "span":"len_span_px", "scale":"ratio_scale_x", "sample":"idx_sample_px",
    "request":"idx_requestedSlot_elem", "openSlot":"idx_openSlot_elem", "samePass":"flag_isSamePass_x",
    "sameCode":"flag_isSameCode_x", "samePosition":"flag_isSamePosition_x", "prior":"flag_hasPrior_x",
    "disagree":"flag_hasConflict_x", "actual":"res_admission_x", "position":"idx_position_blk",
    "pitch":"cnt_blockColumn_blk", "outSize":"len_output_px"
}
def rename(data):
 return re.sub(r'\$(\w+)',lambda m:'loc_proofAssist_call_x_int_val_'+names[m[1]], data)
def anyint(name):
 return 'int $'+name+'; __CPROVER_havoc_object(&$'+name+');'
def assertion(condition,label):
 return '__CPROVER_assert('+condition+', "'+label+'");'
def assume(condition):
 return '__CPROVER_assume('+condition+');'
hybrid=(src/'hybrid.h').read_text('utf8')
for fragment in ['(int_vision_wrk_x_int_val_dim_decoderWidth_px+7)/8','*8+8>int_vision_wrk_x_int_val_dim_decoderWidth_px?int_vision_wrk_x_int_val_dim_decoderWidth_px-8:', '>=loc_hybrid_wrk_x_int_val_cnt_column_elem?loc_hybrid_wrk_x_int_val_cnt_column_elem-5:', '<=24']:
 assert fragment in hybrid
assist=(src/'assist.h').read_text('utf8')
assert 'if (int_assist_wrk_x_int_val_idx_slot_elem==-2 || prm_assist_wrk_x_int_val_idx_slot_elem!=int_assist_wrk_x_int_val_idx_slot_elem) return NULL;' in assist
binding=(src/'binding.c').read_text('utf8')
distinct=binding[binding.index('int ext_binding_call_is_distinctObservation_x_x_int_x('):binding.index('unsigned ext_binding_call_get_cornerBit_x_x_uint_bit(')]
gate=assist[assist.index('static int '):assist.index('static file_vision_any_x_recPoint_val_als_point_x ')]
gate+=assist[assist.index('static void '):assist.index('static void int_assist_wrk_begin_pass_x_x_void_x')]
gate+='static int int_proofAssist_call_validate_admission_x_x_int_x(int prm_assist_wrk_x_int_val_idx_slot_elem) {\n'
start=assist.index('    if (int_assist_wrk_x_int_val_idx_slot_elem==-2',assist.index('const char *retry_region('))
end=assist.index('    const char *loc_assist_wrk_bor_char_ptrC_res_payload_byte=',start)
entry=assist[start:end]
if 'return NULL;' not in entry or 'int_assist_wrk_clear_state_x_x_void_x();' not in entry:
 raise ValueError('retry entry extraction is incomplete')
gate+=entry.replace('return NULL;', 'return 0;')
gate+='    return 1;\n}\n'
main='int main(void) {\n'
for x in ['interpolation','luminance','extent','block','tap','column','base','span','scale','sample','request','openSlot','samePass','sameCode','samePosition','prior']:main+=anyint(x)+'\n'
main+=assume('$extent>=40 && $extent<=4096')+'\n'
main+='int $pitch=($extent+7)/8;\n'
main+=assume('$block>=0 && $block<$pitch && $tap>=0 && $tap<8')+'\n'
main+='int $start=$block*8+8>$extent?$extent-8:$block*8;\n'
main+='int $position=$block<2?0:($block+2>=$pitch?$pitch-5:$block-2);\n'
main+=assertion('$start + $tap >= 0 && $start + $tap < $extent','hybrid 8 tap axis')+'\n'
main+=assertion('$position>=0 && $position+4<$pitch','hybrid 5 point smoothing interval')+'\n'
main+=assertion('$pitch>=5 && $pitch<=512','hybrid black point capacity')+'\n'
main+=assume('$luminance>=0 && $luminance<=255')+'\n'
main+=assertion('($luminance^255)==255-$luminance && (($luminance^255)^255)==$luminance','grayscale inversion exact and involutive')+'\n'
main+=assume('$span>=2 && $span<=8192 && $base>=0 && $base<=2147483647-$span')+'\n'
main+=assume('$sample>=0 && $sample<$span/2')+'\n'
main+=assertion('$base+2*$sample+1<$base+$span','downsample adjacent taps stay inside crop')+'\n'
main+=assume('$column>=0 && $column<2*$span-1')+'\n'
main+=assertion('$column/2<$span && $base+$column/2<$base+$span','SR nearest-neighbor axis and original source')+'\n'
main+=assume('$scale>=1 && $scale<=8')+'\n'
main+='int $outSize=($span-1)*$scale;\n'
main+=assume('$outSize>=2 && $outSize<=4096 && $interpolation>=0 && $interpolation<$outSize')+'\n'
for mag in range(1,9):
 main+=assertion(f'$scale!={mag} || ($interpolation/{mag}+1<$span && $base+$interpolation/{mag}+1<$base+$span)',f'assist interpolation pair at integer magnification {mag}')+'\n'

main+=assume('$openSlot>=-2 && $openSlot<=12')+'\n'
main+='int_assist_wrk_x_int_val_idx_slot_elem=$openSlot;\n'
main+='int $actual=int_proofAssist_call_validate_admission_x_x_int_x($request);\n'
main+=assertion('$actual==($openSlot!=-2 && $request==$openSlot)','only matching pending slot enters')+'\n'
main+=assertion('int_assist_wrk_x_int_val_idx_slot_elem==($actual?-2:$openSlot)','consume only on authorized entry')+'\n'
main+=assertion('!int_proofAssist_call_validate_admission_x_x_int_x($request)','same request cannot enter twice')+'\n'
main+='int $disagree=ext_binding_call_is_distinctObservation_x_x_int_x($prior,$samePass,$sameCode,$samePosition);\n'
main+=assertion('!$prior || ($sameCode && $samePosition && !$samePass) || $disagree','second physical code must conflict')+'\n'
main+=assertion('!$disagree || $prior','no conflict with empty history')+'\n'
main+='return 0;\n}\n'
(out/'contract.c').write_text(distinct+gate+rename(main),'utf8')
def run(args,file):
 r=subprocess.run(['cbmc','contract.c','--gcc','--32','--unwind','1',*args],cwd=out,stderr=subprocess.STDOUT,stdout=subprocess.PIPE)
 (out/file).write_bytes(r.stdout)
 print(file,r.returncode,r.stdout[-340:].decode('utf8','replace'),flush=True)
 return r.returncode
manifest={s.name:sha256(s.read_bytes()).hexdigest() for s in [src/'binding.c',src/'assist.h',src/'hybrid.h',src/'enhance.h',src/'vision.c',out/'contract.c']}
(out/'manifest.json').write_text(json.dumps(manifest,indent=2),'utf8')
assert run(['--cover','location'],'reach.txt')==0
assert run(['--unwinding-assertions','--bounds-check','--pointer-check','--pointer-overflow-check','--signed-overflow-check','--unsigned-overflow-check','--undefined-shift-check','--trace'],'proof.txt')==0
