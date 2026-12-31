"""Compile the pixel comparison in isolation. No product binaries are replaced."""
import hashlib, json, os, shutil, subprocess, sys, tempfile
from pathlib import Path

here=Path(__file__).resolve().parent
home=here.parents[1]
out=home/'out/simd'
out.mkdir(parents=True,exist_ok=True)
zig=os.environ.get('ZIG') or shutil.which('zig') or str(home/'.tools/ziglang/zig.exe')
os.environ.setdefault('ZIG_GLOBAL_CACHE_DIR',str(Path(tempfile.gettempdir())/'thermopair-zig-cache'))
flags='-target wasm32-wasi -mexec-model=reactor -O3 -std=c11 -fno-fast-math -ffp-contract=off -DNDEBUG -DQUIRC_MAX_REGIONS=2048 -Ivendor -Ivendor/quirc -Iengine -mno-bulk-memory'.split()
exports='vision_wrk_prepare_photoStripe_bor_px vision_wrk_append_photoRow vision_wrk_release_photo testVector_get_grayscaleImage_bor_px testVector_reset_rowCount testVector_prepare_imageBuffer_bor_px testVector_get_workBuffer_bor_px testVector_smooth_image testVector_filter_image testVector_extract_region testVector_get_projectionMatrix_bor testVector_rectify_image'.split()
baseline=home.parent/'test-inputs/基线-1.2.5/Android'
def sha(f):
    return hashlib.sha256(f.read_bytes()).hexdigest()

def build(name):
    simd=name not in ('original','scalar','restricted')
    base=baseline if name=='original' else home
    with tempfile.TemporaryDirectory(dir=out) as path:
        p=Path(path)
        for folder in ('engine','vendor'):
            shutil.copytree(base/folder,p/folder)
        shutil.copyfile(here/'stages.c',p/'stages.c')
        if name in ('restricted','restricted-vector'):
            f=p/'engine/vision.c'
            f.write_text(f.read_text(encoding='utf8').replace('vision_wrk_rectify_image(uint8_t *bor_destination_px','vision_wrk_rectify_image(uint8_t *restrict bor_destination_px'),encoding='utf8')
        if name=='first':
            shutil.copyfile(home/'out/prebits/pixels.h',p/'engine/pixels.h')
            shutil.copyfile(home/'out/prebits/vision-simd-v1.c',p/'engine/vision.c')
        if name=='packed':
            f=p/'engine/pixels.h'
            s=f.read_text(encoding='utf8')
            s=s[:s.index('/* Separate the even')]+'''
static inline v128_t testVector_pack_colorLane(const uint8_t *bor_pixel_byte) {
    v128_t colorChannel_byte=wasm_v128_load(bor_pixel_byte);
    v128_t redBlueSum=wasm_i32x4_mul(wasm_v128_and(colorChannel_byte,wasm_i32x4_splat(0x00ff00ff)),wasm_i32x4_splat((77<<16)|29));
    v128_t greenSum=wasm_i32x4_mul(wasm_v128_and(colorChannel_byte,wasm_i32x4_splat(0xff00)),wasm_i32x4_splat(150<<8));
    return wasm_i32x4_add(wasm_i32x4_add(redBlueSum,greenSum),wasm_i32x4_splat(128<<16));
}
static inline v128_t pixel_calculate_luminance8(const uint8_t *bor_source_byte) {
    v128_t firstLane=testVector_pack_colorLane(bor_source_byte), secondLane=testVector_pack_colorLane(bor_source_byte+16);
    return wasm_i8x16_shuffle(firstLane,secondLane,2,3,6,7,10,11,14,15,18,19,22,23,26,27,30,31);
}

'''+s[s.index('static inline v128_t pixel_calculate_binomialSum8'):]
            f.write_text(s,encoding='utf8')
        if name=='coverage':
            from coverage_simd import instrument
            instrument(p,out)
        binary=out/(name+'.wasm')
        args=[*flags,'-msimd128' if simd else '-mno-simd128','stages.c','engine/binding.c','vendor/quirc/quirc.c','vendor/quirc/identify.c',
              *('-Wl,--export='+key for key in exports),'-Wl,--strip-all']
        if name=='coverage':
            args.append('-Wl,--export=testVector_get_branchCount_bor_elem')
        if name=='original':
            # The archived 1.2.5 engine predates the shared stage names.
            fields = {
                'vision_wrk_own_grayscaleImage_px':'gray', 'vision_wrk_loadedRowCount_row':'loaded',
                'vision_wrk_prepare_imageBuffer_bor_px':'prepare', 'vision_wrk_own_workBuffer_px':'work',
                'vision_wrk_denoise_image':'denoise', 'vision_wrk_own_decoder':'qr',
                'vision_wrk_filter_localNeighborhood':'local_filter', 'vision_wrk_extract_region':'extract',
                'vision_wrk_projectionMatrix':'project', 'vision_wrk_rectify_image':'rectify',
            }
            stages = (p/'stages.c').read_text(encoding='utf8')
            for current, archived in fields.items():
                stages = stages.replace(current, archived)
            (p/'stages.c').write_text(stages,encoding='utf8')
            for archived, current in zip(('photo','push_rows','release_photo'),exports):
                args.append(f'-D{archived}={current}')
        subprocess.run([zig,'cc',*args,'-o',binary],check=True,cwd=p)
        manifest={'sha256':sha(binary),'bytes':binary.stat().st_size,'args':args,'zig':subprocess.check_output([zig,'version'],text=True).strip(),
                  'sources':{str(f.relative_to(p)):sha(f) for f in sorted(p.rglob('*')) if f.suffix in ('.c','.h')}}
        (out/(name+'.json')).write_text(json.dumps(manifest,indent=2),encoding='utf8')
        print(name,sha(binary),flush=True)

if __name__=='__main__':
    for variant in sys.argv[1:] or ('original','scalar','simd'):
        build(variant)
