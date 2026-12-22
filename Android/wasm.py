from pathlib import Path
import os, subprocess, tempfile, shutil

CORES = {"pair.wasm": "-mno-simd128", "pair-simd.wasm": "-msimd128"}

def compile_core():
    home = Path(__file__).resolve().parent
    os.chdir(home)
    zig = os.getenv("ZIG") or shutil.which("zig") or str(home/".tools/ziglang/zig.exe")
    os.environ.setdefault("ZIG_GLOBAL_CACHE_DIR",str(Path(tempfile.gettempdir())/"thermopair-zig-cache"))
    exports = """frame photo push_rows release_photo focus locate locate_step corner_mask corner_issue cabinet_id cabinet_version read_slot detected potential retry_region
        single single_step single_result multiple
        external_motion_workerThread_borrowed_double_functionPtr_result_acquireProjection_x
        slot_volume slot_source slot_matrix slot_width slot_band slot_begin slot_hint slot_match slot_resume observed_cabinet observed_version
        input input_size begin_pair set_target expected set_marker assign swap_slots identity original actual
        mark_multiple status complete warn_value alarm_value logical_slot""".split()
    for manifest in sorted(Path("engine").glob("*.exports")):
        exports.extend(manifest.read_text(encoding="utf8").split())
    flags = [zig, "cc", "-target","wasm32-wasi","-mexec-model=reactor","-O3","-std=c11",
        "-fno-fast-math","-ffp-contract=off",
        "-DNDEBUG","-DQUIRC_MAX_REGIONS=2048","-Ivendor","-Ivendor/quirc","-mno-bulk-memory",
        *sorted(Path("engine").glob("*.c")), *sorted(Path("vendor/quirc").glob("*.c")),
        *("-Wl,--export="+name for name in exports),"-Wl,-z,stack-size=1048576","-Wl,--strip-all"]
    for name, feature in CORES.items():
        subprocess.run([*flags,feature,"-o",Path("assets")/name], check=True)
if __name__=="__main__": compile_core()

