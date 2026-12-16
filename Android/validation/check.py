from pathlib import Path
import os,shutil, subprocess, math, io, json, struct, tempfile, hashlib, sys, re, difflib
from PIL import Image, ImageDraw, ImageFilter, ImageOps
import qrcode

base=Path(__file__).resolve().parent.parent
os.chdir(base)
out=base/"out"
out.mkdir(exist_ok=True)
sample=base/"../交付/制码工具/样张/12B.png"
frame=Image.open(sample).convert("L")
expected=sample.with_suffix(".txt").read_text(encoding="utf-8-sig").splitlines()
out.joinpath("expect.json").write_text(json.dumps(expected),encoding="utf8")
def warp(deg):
    # project the plate about its vertical axis. F=4000px, working distance 400mm.
    t=math.radians(deg)
    c=math.cos(t)
    s=math.sin(t)/4000
    d=c+1500*s
    a=((1-1500*s)/d,0,1500-1500/d,-2000*s/d,c/d,2000-2000*c/d,-s/d,0)
    return frame.transform(frame.size,Image.Transform.PERSPECTIVE,a,Image.Resampling.BICUBIC,fillcolor=255)
def jpeg(im):
    buf=io.BytesIO()
    im.save(buf,"JPEG",quality=80)
    buf.seek(0)
    return Image.open(buf).convert("L")
def fixtures():
    yield "base",frame
    for angle in (90,180,270):
        yield "r"+str(angle),frame.rotate(angle,expand=True)
    yield "oblique",jpeg(warp(30).resize((2400,3200),Image.Resampling.LANCZOS))
    yield "oblique2",jpeg(warp(-30).rotate(90,expand=True))
    empty=frame.copy()
    ImageDraw.Draw(empty).rectangle((1300,1580,1700,1980),fill=50)
    yield "gap",empty
    wrong=frame.copy()
    wrong.paste(frame.crop((280,380,540,640)),(2460,380))
    yield "bad",wrong
    clipped=frame.copy()
    ImageDraw.Draw(clipped).rectangle((260,365,560,650),fill=30)
    yield "clipped",clipped
    yield "mirror",ImageOps.mirror(frame.resize((1500,2000)))
    yield "tagonly",frame.crop((230,320,590,700))
    double=frame.copy()
    device=frame.crop((555,1045,725,1215))
    double.paste(device,(1600,505))
    double.paste(device,(725,1045))
    yield "double",double
    yield "blank",Image.new("L",(128,128),32)
    one=frame.crop((400,900,900,1400))
    yield "one",one
    # A single label across all three close-up passes, including the last resize.
    yield "wide-one",ImageOps.expand(one,border=(2000,0),fill=255)
    yield "two",frame.crop((400,900,1800,1400))
    # Tighter framing fits the first scan density without downsampling.
    yield "near-two",frame.crop((400,900,1600,1400))
    # A single ordinary device URL with byte, alphanumeric and numeric QR segments.
    label=qrcode.QRCode()
    label.add_data("https://a/?sn=ABCDEF2600123456789&type=S1",optimize=4)
    yield "url",label.make_image().convert("L")
    # Optional public 12B variants use the same ordered, complete payload list.
    for i,filename in enumerate(sys.argv[1:]):
        with Image.open(filename) as src:
            yield "full"+str(i),ImageOps.exif_transpose(src).convert("L")
paths=[]
for name,im in fixtures():
    path=out/(name+".gray")
    path.write_bytes(struct.pack("<II",*im.size)+im.tobytes())
    paths.append(path)
    if name=='clipped':im.save(out/'retry.jpg',quality=98)
    print(name,im.size,flush=True)
for stem in ("low","low-one","normal-one"):
    source=base.parent/"test-inputs"/"独立验收13"/(stem+".gray")
    if source.exists(): paths.append(source)
modules=["assets/pair.wasm","assets/pair-simd.wasm"]
for module in modules:
    subprocess.run(["node","validation/wasm.cjs",module,*paths],check=True)
independent=base.parent/"test-inputs"/"应用12"
manifest=independent/"cases.json"
if manifest.exists():
    for name,case in json.loads(manifest.read_text(encoding="utf8")).items():
        path=independent/(name+".gray")
        if path.exists():
            assert hashlib.sha256(path.read_bytes()).hexdigest()==case["hash"]
            paths.append(path)
with tempfile.TemporaryDirectory() as tmp:
    work=Path(tmp).resolve()
    for folder in ["engine","vendor"]: shutil.copytree(base/folder,work/folder)
    (work/"validation").mkdir()
    shutil.copy(base/"validation/check.c",work/"validation/check.c")
    def run(cmd,check=True):return subprocess.run(cmd,cwd=work,check=check)
    for p in paths: shutil.copy(p,work/p.name)
    units=[*sorted(Path("engine").glob("*.c")),*sorted(Path("vendor/quirc").glob("*.c"))]
    args=["gcc","-std=c11","-O0","-ffp-contract=off","-DQUIRC_MAX_REGIONS=2048","-Ivendor","-Ivendor/quirc"]
    run(args+["--coverage","-DNDEBUG","-c",*units])
    run(args+["--coverage",*[u.stem+".o" for u in units],"validation/check.c","-o","check.exe"])
    run([work/"check.exe",*[p.name for p in paths]])
    run(["gcov","-b","-c",*[u.stem+".gcno" for u in units]])
    baseline=base.parent/"test-inputs/基线-1.3.0/Android"
    cov=out/"coverage"
    cov.mkdir(exist_ok=True)
    counts={}
    for f in sorted(work.glob("*.gcov")):
        report=f.read_text(encoding="utf8",errors="replace")
        unit=Path(report.split("Source:",1)[1].splitlines()[0])
        if unit.parts[0] not in ("engine","vendor"): continue
        shutil.copy(f,cov/f.name)
        old=baseline/unit
        equal=set()
        if old.exists():
            compare=difflib.SequenceMatcher(None,old.read_bytes().splitlines(),(work/unit).read_bytes().splitlines(),autojunk=False)
            for _,n,size in compare.get_matching_blocks():equal.update(range(n+1,n+size+1))
        total=hits=changed=seen=0
        for line in report.splitlines():
            pos=re.match(r"^\s*[^:]+:\s*(\d+):",line)
            if pos: number=int(pos.group(1))
            if not line.startswith("branch"): continue
            hit=bool(re.search(r"taken [1-9]",line))
            total+=1
            hits+=hit
            if number not in equal: changed+=1;seen+=hit
        counts[unit.as_posix()]=dict(hit=hits,total=total,changedHit=seen,changedTotal=changed)
        print(unit,hits,total,"modified",seen,changed)
    assert all(u.as_posix() in counts for u in units if u.name!="version_db.c")
    (cov/"counts.json").write_text(json.dumps(counts,indent=2),encoding="utf8")
for f in [*sorted((base/"engine").glob("*.*")),*sorted((base/"vendor/quirc").glob("*.*")),*map(Path,modules),sample]:
    print(f.name,hashlib.sha256(f.read_bytes()).hexdigest())

