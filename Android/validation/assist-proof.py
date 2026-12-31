"""Generate a symbolic scalar proof over the frozen sampling-axis and assist contract."""
from pathlib import Path
from hashlib import sha256
import re,sys,subprocess,json
src=Path(sys.argv[1])/'engine'
out=Path(sys.argv[2]).resolve()
out.mkdir(exist_ok=True)
names = {
    "interpolation":"interpolation_px", "luminance":"luminance", "extent":"extent_px",
    "column":"column_px", "block":"blockIndex_blk", "tap":"tap_px", "start":"startOffset_px",
    "base":"baseOffset_px", "span":"span_px", "scale":"scale", "sample":"sample_px",
    "request":"requestedSlotIndex_elem", "openSlot":"openSlotIndex_elem", "samePass":"isSamePass",
    "sameCode":"isSameCode", "samePosition":"isSamePosition", "prior":"hasPrior",
    "disagree":"hasConflict", "actual":"admission", "position":"positionIndex_blk",
    "pitch":"blockColumnCount_blk", "outSize":"output_px"
}
def rename(data):
 return re.sub(r'\$(\w+)',lambda m:names[m[1]], data)
def anyint(name):
 return 'int $'+name+'; __CPROVER_havoc_object(&$'+name+');'
def assertion(condition,label):
 return '__CPROVER_assert('+condition+', "'+label+'");'
def assume(condition):
 return '__CPROVER_assume('+condition+');'
hybrid=(src/'hybrid.h').read_text('utf8')
for fragment in ['(vision_wrk_decoderWidth_px+7)/8','*8+8>vision_wrk_decoderWidth_px?vision_wrk_decoderWidth_px-8:', '>=columnCount_elem?columnCount_elem-5:', '<=24']:
 assert fragment in hybrid
assist=(src/'assist.h').read_text('utf8')
assert 'if (assist_wrk_slotIndex_elem==-2 || slotIndex_elem!=assist_wrk_slotIndex_elem) return NULL;' in assist
binding=(src/'binding.c').read_text('utf8')
distinct=binding[binding.index('int binding_is_distinctObservation('):binding.index('unsigned binding_get_cornerBit_bit(')]
gate=assist[assist.index('static int '):assist.index('static vision_point ')]
gate+=assist[assist.index('static void '):assist.index('static void assist_wrk_start_pass')]
gate+='static int proofAssist_validate_admission(int slotIndex_elem) {\n'
start=assist.index('    if (assist_wrk_slotIndex_elem==-2',assist.index('const char *assist_wrk_retry_region_bor_byte('))
end=assist.index('    const char *bor_payload_byte=',start)
entry=assist[start:end]
if 'return NULL;' not in entry or 'assist_wrk_clear_state();' not in entry:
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
main+='assist_wrk_slotIndex_elem=$openSlot;\n'
main+='int $actual=proofAssist_validate_admission($request);\n'
main+=assertion('$actual==($openSlot!=-2 && $request==$openSlot)','only matching pending slot enters')+'\n'
main+=assertion('assist_wrk_slotIndex_elem==($actual?-2:$openSlot)','consume only on authorized entry')+'\n'
main+=assertion('!proofAssist_validate_admission($request)','same request cannot enter twice')+'\n'
main+='int $disagree=binding_is_distinctObservation($prior,$samePass,$sameCode,$samePosition);\n'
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
