# /// script
# requires-python = ">=3.10"
# dependencies = ["pillow==13.0.0", "qrcode==8.2"]
# ///
import argparse
import random
from concurrent.futures import ThreadPoolExecutor
from threading import Lock
from time import monotonic, time_ns
import json
import os
import shutil
import subprocess
from pathlib import Path

import qrcode
from PIL import Image, ImageDraw

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
TRAY = ROOT / '交付/托盘'

state = dict(gpu='', renderFrame=0, scanFrame=0, rendered=0, scanned=0)
lock = Lock()


def emit(out, seed, frames, stage, frame=0, detail='', **values):
    with lock:
        state.update(values)
        row = json.dumps(dict(seed=seed, frames=frames, stage=stage, frame=frame,
                              detail=detail, time=monotonic(), **state))
        temp = out / 'status.tmp'
        temp.write_text(row, 'utf8')
        temp.replace(out / 'status.json')
        with (out / 'events.jsonl').open('a', encoding='utf8') as log:
            print(row, file=log)
        print('EVENT', row, flush=True)


def render(args, cfg):
    cmd = [args.blender, '-b', '--factory-startup', '--python-exit-code', '1',
           '-t', str(args.threads), '-P', HERE / 'scene.py', '--', cfg]
    out = args.directory
    env = os.environ.copy()
    if args.threads:
        for key in ('OMP_NUM_THREADS','OPENBLAS_NUM_THREADS','MKL_NUM_THREADS'):
            env[key] = str(args.threads)
    with subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=env) as proc:
        with (out / 'render.log').open('wb', buffering=0) as log:
            for line in proc.stdout:
                log.write(line)
                if not line.startswith(b'STAGE '):
                    continue
                _, stage, payload = line.decode().strip().split(maxsplit=2)
                if stage == 'gpu':
                    emit(out, args.seed, args.frames, stage, detail=payload, gpu=payload)
                    continue
                number, _, detail = payload.partition(' ')
                frame = int(number)
                updates = {}
                if stage == 'render':
                    updates = dict(renderFrame=frame, renderPreview='', renderPreviewFrame=0)
                if stage == 'preview':
                    updates = dict(renderPreview=str(out / detail), renderPreviewFrame=frame)
                if stage == 'ready':
                    updates = dict(renderFrame=0, rendered=frame)
                emit(out, args.seed, args.frames, stage, frame,
                     detail or f'{frame}/{args.frames}', **updates)
                if stage == 'ready':
                    yield frame
        if proc.wait() or state['rendered'] != args.frames:
            msg = f"Blender exit {proc.returncode} - {out / 'render.log'}"
            emit(out, args.seed, args.frames, 'failed', detail=msg)
            raise SystemExit(msg)

def camera_views(seed, frames, sampling, batch_seed, round_index):
    if sampling == 'fixed':
        views = [dict(theta=0, phi=0, fill=.95)]
        for i in range(frames - 1):
            views.append(dict(theta=30 * ((i + 1) / (frames - 1)) ** .5,
                              phi=(i * 137.507764) % 360, fill=(.5, .725, .95)[(frames - 2 - i) % 3]))
        return views

    # Each six-shot block pairs adjacent 5° bins. Both halves have one
    # draw per 10° band, with a fresh order and independent within-bin angles.
    start = round_index * frames
    sequence = seed if batch_seed is None else batch_seed
    bins = []
    for block in range(start // 6, (start + frames + 5) // 6):
        rng = random.Random(f'camera-order-{sequence}-{block}')
        first = [i + rng.randrange(2) for i in (0, 2, 4)]
        second = [i ^ 1 for i in first]
        rng.shuffle(first)
        rng.shuffle(second)
        bins.extend(first + second)
    theta, phi, fill = [random.Random(f'camera-{seed}-{round_index}-{axis}')
                        for axis in ('theta', 'phi', 'fill')]
    return [dict(theta=5 * (i + theta.random()), phi=360 * phi.random(),
                 fill=.5 + .45 * fill.random())
            for i in bins[start % 6:start % 6 + frames]]


def prepare(args):
    out = args.directory
    out.mkdir(parents=True)
    emit(out, args.seed, args.frames, 'prepare')
    layout = TRAY / 'layout.json'
    dims = json.loads(layout.read_text('utf8'))

    face = dims[args.face]

    def sticker(slot, text, size, version=None):
        qr = qrcode.QRCode(version=version, border=0, box_size=18,
                           error_correction=qrcode.constants.ERROR_CORRECT_H if version else qrcode.constants.ERROR_CORRECT_M)
        qr.add_data(text, optimize=0)
        qr.make(fit=version is None)
        ink = qr.make_image().get_image()
        pad = round(ink.width * size['quiet_mm'] / size['ink_mm'])
        label = Image.new('L', (ink.width + 2 * pad,) * 2, 255)
        label.paste(ink, (pad, pad))
        path = out / (slot + '.png')
        label.save(path)
        return dict(slot=slot, path=str(path), text=text, outer_mm=size["outer_mm"])

    rows = (ROOT / '交付/制码工具/样张' / (face['mold_code']+'.tsv')).read_text('utf-8-sig').splitlines()
    codes = []
    for slot, row in zip(face['slots'], rows, strict=True):
        text, _, fields = row.partition('\t')
        clip = fields.partition('\t')[0].strip() == '卡扣'
        size = dict(ink_mm=5.56, quiet_mm=0.5, outer_mm=6.56) if clip else dims['device_qr']
        code = sticker(slot['code'], text, size)
        if clip:
            code['side_clip'] = True
        codes.append(code)
    anchors = [sticker(key, face['corner_tags'][key]['payload'], dims['anchor_qr'], version=1)
               for key in ('TL','TR','BR','BL')]
    views = camera_views(args.seed, args.frames, args.sampling, args.batch_seed, args.round_index)
    config = dict(face=args.face, seed=args.seed, sampling=args.sampling, batch_seed=args.batch_seed,
                  round_index=args.round_index, device_qr_mm=dims["device_qr"]["outer_mm"], width=round(args.height * .75), height=args.height,
                  samples=args.samples, output=str(out), views=views, codes=codes, anchors=anchors,
                  layout=str(layout), stl=str(TRAY / '01 打印件/FRONT16_BACK24.stl'))
    file = out / 'config.json'
    file.write_text(json.dumps(config, ensure_ascii=False, indent=2), 'utf8')
    return file


def replay(out, ready=None):
    config = json.loads((out / 'config.json').read_text('utf8'))
    count = len(config['views'])
    cmd = ['node', '--v8-pool-size=1', HERE / 'replay.mjs', out]

    previews = out / 'live' / str(time_ns())
    previews.mkdir(parents=True)

    def scan(frame):
        detail = f'{frame}/{count}'
        points = []

        def publish():
            path = previews / f'scan-{frame:04}-{len(points):02}.png'
            temp = path.with_suffix('.tmp')
            preview.save(temp, format='PNG')
            temp.replace(path)
            emit(out, config['seed'], count, 'scan', frame, detail, scanFrame=frame,
                 scanPreview=str(path), scanPreviewFrame=frame, scanPoints=points.copy(),
                 scanHits=len(points))

        with Image.open(out / f'{frame-1:04}.png') as im:
            width, height = im.size
            assert im.size == (config['width'], config['height'])
            gray = im.convert('L')
            preview = gray.resize((240, 320)).convert('RGB')
            publish()
            for y in range(0, height, 256):
                proc.stdin.write(gray.crop((0, y, width, min(height, y+256))).tobytes())
            gray.close()
            proc.stdin.flush()
            im.thumbnail((720, 960))
            im.convert('RGB').save(out / f'{frame-1:04}-preview.jpg', quality=94)
        draw = ImageDraw.Draw(preview)
        while True:
            result = json.loads(proc.stdout.readline())
            if 'hit' not in result:
                break
            hit = result['hit']
            points.append(hit)
            x, y = round(hit['x']*240/width), round(hit['y']*320/height)
            draw.ellipse((x-5, y-5, x+5, y+5), fill='#32ff77', outline='#003f12')
            publish()
        emit(out, config['seed'], count, 'scan', frame, detail, scanFrame=0, scanned=frame, **result)
    with subprocess.Popen(cmd, stdin=subprocess.PIPE, stdout=subprocess.PIPE) as proc:
        with proc.stdin, ThreadPoolExecutor(max_workers=1) as cpu:
            jobs = [cpu.submit(scan, frame) for frame in (ready or range(1, count+1))]
            for job in jobs:
                job.result()
        if proc.wait():
            raise SystemExit(proc.returncode)
    report = json.loads((out / 'report.json').read_text('utf8'))
    emit(out, config['seed'], count, 'done', count, f'{count}/{count}',
         totals=report['totals'], meanMs=report['meanMs'], located=report['located'])


if __name__ == '__main__':
    p = argparse.ArgumentParser()
    p.add_argument('directory', type=lambda x: Path(x).resolve())
    p.add_argument('--face', choices=['front','back'], default='front')
    p.add_argument('--sampling', choices=['fixed','stratified'], default='stratified')
    p.add_argument('--batch-seed', type=int)
    p.add_argument('--round-index', type=int, default=0)
    p.add_argument('--threads', type=int, default=0)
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
        replay(args.directory, render(args, cfg))
    else:
        replay(args.directory)
