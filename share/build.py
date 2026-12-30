"""Package committed blobs only, independent of checkout filters and local files."""
from io import BytesIO
import json
from pathlib import Path
import subprocess
from zipfile import ZipFile, ZIP_DEFLATED, ZipInfo

here = Path(__file__).resolve().parent
assets = here / "assets"
assets.mkdir(exist_ok=True)


def git(*args):
    return subprocess.check_output(["git", *args], cwd=here.parent)


commit = git("rev-parse", "HEAD").decode().strip()
files = []
chunk_size = 20 * 1024 * 1024
archive = BytesIO()


def save_chunks(name, data):
    for number, offset in enumerate(range(0, len(data), chunk_size)):
        (assets / f"{name}-{number}.bin").write_bytes(data[offset:offset + chunk_size])


with ZipFile(archive, "w") as bundle, subprocess.Popen(
    ["git", "cat-file", "--batch"], cwd=here.parent,
    stdin=subprocess.PIPE, stdout=subprocess.PIPE
) as blobs:
    for entry in git("ls-tree", "-rz", commit).split(b"\0")[:-1]:
        meta, path = entry.split(b"\t", 1)
        mode, kind, oid = meta.split()
        path = path.decode()
        if kind != b"blob":
            raise ValueError(path)
        blobs.stdin.write(oid + b"\n")
        blobs.stdin.flush()
        size = int(blobs.stdout.readline().split()[2])
        data = blobs.stdout.read(size)
        if len(data) != size or blobs.stdout.read(1) != b"\n":
            raise IOError(path)
        info = ZipInfo("sensor-pairing/" + path)
        info.create_system = 3
        info.external_attr = int(mode, 8) << 16
        bundle.writestr(info, data, ZIP_DEFLATED)
        save_chunks(len(files), data)
        files.append([path, size, b"\0" not in data])
    blobs.stdin.close()

save_chunks("zip", archive.getbuffer())
snapshot = dict(commit=commit, files=files, chunkSize=chunk_size, zipSize=archive.tell())
(here / "snapshot.json").write_text(json.dumps(snapshot, ensure_ascii=False), encoding="utf8")
print(commit, len(files), "files,", archive.tell(), "ZIP bytes")
