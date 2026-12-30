"""Bind the signed bundle to its local offline resources and its build inputs."""
import hashlib, json, re, sys, zipfile
from pathlib import Path

home=Path(__file__).resolve().parents[1]
archive=Path(sys.argv[1])
dist=home/"uni-x/dist/build/h5"
def sha(b):
    return hashlib.sha256(b).hexdigest()
def inventory(files):
    return {p.relative_to(home).as_posix():sha(p.read_bytes()) for p in sorted(files) if p.is_file() and "__pycache__" not in p.parts}

with zipfile.ZipFile(archive) as apk:
    payload={p.relative_to(dist).as_posix():p.read_bytes() for p in dist.rglob("*") if p.is_file()}
    for name in ("pair.wasm","pair-simd.wasm","licenses.txt"):
        payload[name]=(home/"assets"/name).read_bytes()
    names=apk.namelist()
    assert len(names)==len(set(names)) and apk.testzip() is None
    assert {name[7:] for name in names if name.startswith("assets/")}==payload.keys()
    for name,body in payload.items():
        if name.endswith(".css"):
            body=re.sub(rb"url\(\s*['\"]?https?://[^)]+\)",b"none",body)
        assert apk.read("assets/"+name)==body,name
    assert not any(b"codex" in apk.read(name).lower() for name in names)
    assets={name:sha(apk.read("assets/"+name)) for name in sorted(payload)}
    files=[home/p for p in ["wasm.py","build.py","build.ps1","AndroidManifest.xml"]]
    for folder in ("app","engine","vendor","uni-x/src","res"):
        files.extend((home/folder).rglob("*"))
    print(json.dumps(dict(apk=sha(archive.read_bytes()),bytes=archive.stat().st_size,
      assets=assets,assetCount=len(assets),otherFiles=sorted(set(names)-{"assets/"+n for n in payload}),
      source=inventory(files)),indent=2))
