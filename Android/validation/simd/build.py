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
exports='photo push_rows release_photo stage_gray rewind_rows stage_prepare stage_work stage_smooth stage_filter stage_extract stage_matrix stage_rectify'.split()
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
            f.write_text(f.read_text(encoding='utf8').replace('rectify(uint8_t *dest','rectify(uint8_t *restrict dest'),encoding='utf8')
        if name=='first':
            shutil.copyfile(home/'out/prebits/pixels.h',p/'engine/pixels.h')
            shutil.copyfile(home/'out/prebits/vision-simd-v1.c',p/'engine/vision.c')
        if name=='packed':
            f=p/'engine/pixels.h'
            s=f.read_text(encoding='utf8')
            s=s[:s.index('/* Separate the even')]+'''
static inline v128_t packed4(const uint8_t *p) {
    v128_t rgba=wasm_v128_load(p);
    v128_t rb=wasm_i32x4_mul(wasm_v128_and(rgba,wasm_i32x4_splat(0x00ff00ff)),wasm_i32x4_splat((77<<16)|29));
    v128_t g=wasm_i32x4_mul(wasm_v128_and(rgba,wasm_i32x4_splat(0xff00)),wasm_i32x4_splat(150<<8));
    return wasm_i32x4_add(wasm_i32x4_add(rb,g),wasm_i32x4_splat(128<<16));
}
static inline v128_t luma8(const uint8_t *src) {
    v128_t a=packed4(src), b=packed4(src+16);
    return wasm_i8x16_shuffle(a,b,2,3,6,7,10,11,14,15,18,19,22,23,26,27,30,31);
}

'''+s[s.index('static inline v128_t binomial8'):]
            f.write_text(s,encoding='utf8')
        if name=='coverage':
            from coverage_simd import instrument
            instrument(p,out)
        binary=out/(name+'.wasm')
        args=[*flags,'-msimd128' if simd else '-mno-simd128','stages.c','engine/binding.c','vendor/quirc/quirc.c','vendor/quirc/identify.c',
              *('-Wl,--export='+key for key in exports),'-Wl,--strip-all']
        if name=='coverage':
            args.append('-Wl,--export=branches')
        subprocess.run([zig,'cc',*args,'-o',binary],check=True,cwd=p)
        manifest={'sha256':sha(binary),'bytes':binary.stat().st_size,'args':args,'zig':subprocess.check_output([zig,'version'],text=True).strip(),
                  'sources':{str(f.relative_to(p)):sha(f) for f in sorted(p.rglob('*')) if f.suffix in ('.c','.h')}}
        (out/(name+'.json')).write_text(json.dumps(manifest,indent=2),encoding='utf8')
        print(name,sha(binary),flush=True)

if __name__=='__main__':
    for variant in sys.argv[1:] or ('original','scalar','simd'):
        build(variant)
