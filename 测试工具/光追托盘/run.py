# /// script
# requires-python = ">=3.10"
# dependencies = ["pillow==13.0.0", "qrcode==8.2"]
# ///
import argparse
import json
import os
import shutil
import subprocess
from pathlib import Path

import qrcode
from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
TRAY = ROOT / '交付/托盘'
SPEC = json.loads((ROOT / 'Android/uni-x/src/domain/defaults.json').read_text('utf8'))['t_mold_spec'][0]


def prepare(args):
    out = args.directory
    out.mkdir(parents=True)
    layout = TRAY / 'layout.json'
    dims = json.loads(layout.read_text('utf8'))

    def sticker(slot, text, size):
        qr = qrcode.QRCode(border=0, box_size=18)
        qr.add_data(text, optimize=0)
        ink = qr.make_image().get_image()
        pad = round(ink.width * size['quiet_mm'] / size['ink_mm'])
        label = Image.new('L', (ink.width + 2 * pad,) * 2, 255)
        label.paste(ink, (pad, pad))
        path = out / (slot + '.png')
        label.save(path)
        return dict(slot=slot, path=str(path), text=text)

    texts = (ROOT / '交付/制码工具/样张/12B.txt').read_text('utf-8-sig').splitlines()
    codes = [sticker(k, t, dims['device_qr']) for k, t in zip(SPEC['slot_roi_json'], texts, strict=True)]
    anchors = [sticker(k, f'V1:{k}:DEMO12', dims['anchor_qr']) for k in SPEC['corner_tags_json']]
    views = [dict(theta=0, phi=0, fill=.95)]
    for i in range(args.frames - 1):
        views.append(dict(theta=30 * ((i + 1) / (args.frames - 1)) ** .5,
                          phi=(i * 137.507764) % 360, fill=(.5, .725, .95)[(args.frames - 2 - i) % 3]))
    config = dict(seed=args.seed, width=round(args.height * .75), height=args.height,
                  samples=args.samples, output=str(out), views=views, codes=codes, anchors=anchors,
                  layout=str(layout), stl=str(TRAY / '01 打印件/12P_V1.stl'))
    file = out / 'config.json'
    file.write_text(json.dumps(config, ensure_ascii=False, indent=2), 'utf8')
    return file


def replay(out):
    config = json.loads((out / 'config.json').read_text('utf8'))
    with subprocess.Popen(['node', HERE / 'replay.mjs', out], stdin=subprocess.PIPE) as proc:
        with proc.stdin:
            for i in range(len(config['views'])):
                with Image.open(out / f'{i:04}.png') as im:
                    assert im.size == (config['width'], config['height'])
                    proc.stdin.write(im.convert('L').tobytes())
                    im.thumbnail((720, 960))
                    im.convert('RGB').save(out / f'{i:04}-preview.jpg', quality=94)
        if proc.wait():
            raise SystemExit(proc.returncode)


if __name__ == '__main__':
    p = argparse.ArgumentParser()
    p.add_argument('directory', type=lambda x: Path(x).resolve())
    p.add_argument('--seed', type=int, default=42)
    p.add_argument('--height', type=int, default=4000)
    p.add_argument('--frames', type=int, default=9)
    p.add_argument('--samples', type=int, default=8)
    p.add_argument('--blender', default=os.getenv('BLENDER') or shutil.which('blender')
                   or r'C:\Program Files\Blender Foundation\Blender 4.5\blender.exe')
    p.add_argument('--replay', action='store_true')
    p.add_argument('--prepare', action='store_true')
    args = p.parse_args()
    if not args.replay:
        cfg = prepare(args)
        if args.prepare:
            raise SystemExit()
        subprocess.run([args.blender, '-b', '--factory-startup', '--python-exit-code', '1',
                        '-P', HERE / 'scene.py', '--', cfg], check=True)
    replay(args.directory)
