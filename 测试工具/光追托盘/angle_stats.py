"""Aggregate tray recognition by measured angles. Uses only the Python standard library."""
import argparse
import csv
import json
import math
import os
import re
from collections import Counter, defaultdict
from pathlib import Path
from uuid import uuid4

def slot_names(config):
    if config.get("face")=="back":
        return [f"F{i:02}" for i in range(1,25)]
    return [f"{c}{r}" for r in range(1,5) for c in ("ABCN" if config.get("face") else "ABC")]

LIMIT = dict(pose=90, view=30, incidence=180)
STATUS = ['correct', 'miss', 'wrongCode', 'wrongSlot', 'multiple']
DETAIL = 'round seed sampling frame graySha256 wasmSha256 slot device pose view incidence phi distance distance_mm height energy lightX lightY lightZ lightAngle lightDistance irradiance scene_mode fill expected raw status unlocated'.split()
FIELDS = ['device', 'axis', 'lo', 'hi', 'viewLo', 'viewHi', 'total', 'rounds', 'rate', *STATUS, 'unlocated',
          'adjusted','referenceRate','delta','support','supportRounds','referenceSupport',
          'referenceRounds','strata','referenceLo','referenceHi','se','standardization']


def angle(a, b):
    dot = math.sumprod(a, b) if hasattr(math, 'sumprod') else sum(x*y for x,y in zip(a,b))
    return math.degrees(math.acos(min(1, max(-1, dot / (math.hypot(*a)*math.hypot(*b))))))


def geometry(points, camera, light):
    # Plane corners are TL, TR, BR, BL. Down cross right is the printed side.
    a, b, _, d = points
    u, v = [[x-y for x,y in zip(p,a)] for p in (d,b)]
    normal = [u[i-2]*v[i-1] - u[i-1]*v[i-2] for i in range(3)]
    center = [sum(coords)/4 for coords in zip(*points)]
    ray = [eye-c for eye,c in zip(camera,center)]
    if math.hypot(*normal) and math.hypot(*ray):
        values = dict(pose=angle(normal,(0,0,1)), incidence=angle(normal,ray),
                      energy=light.get('energy'), irradiance=None)
        position = light.get('position_mm')
        if position and math.dist(position,center):
            vector = [x-y for x,y in zip(position,center)]
            theta = angle(normal,vector)
            distance = math.hypot(*vector)
            values.update(zip(('lightX','lightY','lightZ'),position))
            values.update(lightAngle=theta, lightDistance=distance)
            if values['energy'] is not None:
                cosine = max(0, math.cos(math.radians(theta)))
                values['irradiance'] = values['energy']/4800 * (400/distance)**2 * cosine
        return values


def load(path):
    if path.is_file():
        data = path.read_text('utf8').strip()
        if data.endswith('}'):
            return json.loads(data)


def observations(batch, issues):
    single = (batch/'stats.json').exists() or (batch/'config.json').exists() or (batch/'report.json').exists()
    folders = [batch] if single else sorted(p for p in batch.iterdir() if p.is_dir() and
                                            (p.name.isdecimal() or (p/'stats.json').exists() or (p/'config.json').exists() or (p/'report.json').exists()))
    seen = set()
    for folder in folders:
        saved = load(folder/'stats.json') or {}
        status_path = folder/'status.json'
        if not saved and status_path.exists() and (load(status_path) or {}).get('stage') != 'done':
            issues.append(f'{folder.name}: unfinished')
            continue
        cfg = saved.get('config') or load(folder/'config.json') or {}
        report = saved.get('report') or load(folder/'report.json') or {}
        frames = report.get('frames', [])
        count = len(cfg.get('views', []))
        if not frames:
            issues.append(f'{folder.name}: missing report or frames')
            continue
        recorded = {f['file'] for f in frames}
        for i in range(count):
            if f'{i:04}' not in recorded:
                issues.append(f'{folder.name}/{i:04}: missing frame')
        for f in frames:
            name = f['file']
            ident = f'{folder.name}/{name}'
            meta = saved.get('metadata',{}).get(name) or load(folder/f'{name}.json') or {}
            camera = meta.get('camera_mm')
            seed = meta.get('seed')
            if (not camera or 'theta' not in meta or seed is None or
                    seed != report.get('seed',seed) or seed != cfg.get('seed',seed) or
                    meta['theta'] != f.get('theta',meta['theta'])):
                issues.append(f'{ident}: missing or mismatched metadata')
                continue
            truth = {s['slot']: s for s in meta.get('slots',[])}
            values = {s['slot']: s for s in f.get('results',[])}
            for slot in slot_names(cfg):
                actual = values.get(slot,{})
                item = truth.get(slot,{})
                points = item.get('world_mm',[])
                angles = geometry(points, camera, meta.get('light') or {}) if len(points)==4 else None
                if (not angles or not item.get('text') or actual.get('expected') != item['text'] or
                        actual.get('status') not in STATUS or 'rc' not in f or 'raw' not in actual):
                    issues.append(f'{ident}/{slot}: incomplete result or geometry')
                    continue
                key = (f.get('graySha256') or (seed,name,tuple(camera)),slot)
                if key in seen:
                    issues.append(f'{ident}/{slot}: duplicate')
                    continue
                seen.add(key)
                unlocated = f['rc'] != 1
                raw = actual['raw']
                status = ('miss' if unlocated else 'multiple' if actual['status']=='multiple' else
                          'miss' if not raw else 'correct' if raw==item['text'] else
                          'wrongSlot' if any(t.get('text')==raw for t in truth.values()) else 'wrongCode')
                heights = item.get('height_mm') or []
                height = sum(heights)/4 if len(heights)==4 else None
                yield dict(round=folder.name, seed=seed, sampling=cfg.get('sampling','fixed'), frame=name, slot=slot,
                           device='sensor', **angles,
                           view=meta['theta'], height=height, distance=meta.get('distance_mm'), scene_mode=meta.get('scene_mode'), phi=meta.get('phi'),
                           distance_mm=meta.get('distance_mm'), fill=meta.get('actual_fill'),
                           graySha256=f.get('graySha256'), wasmSha256=report.get('wasmSha256'),
                           expected=item['text'],raw=raw,status=status,unlocated=int(unlocated))


def archive_data(folder):
    cfg = load(folder/'config.json') or {}
    status = load(folder/'status.json') or {}
    report = load(folder/'report.json') or {}
    frames = report.get('frames',[])
    n = len(cfg.get('views',[]))
    names = [f'{i:04}' for i in range(n)]
    if (not n or cfg.get('output') != str(folder) or status.get('stage')!='done' or
            status.get('scanned')!=n or status.get('rendered')!=n or
            [f.get('file') for f in frames]!=names or status.get('totals')!=report.get('totals')):
        return
    issues = []
    rows = list(observations(folder,issues))
    if issues or len(rows)!=n*len(slot_names(cfg)) or Counter(r['status'] for r in rows)!=Counter(report['totals']):
        return
    events = folder/'events.jsonl'
    if not events.is_file():
        return
    with events.open(encoding='utf8') as stream:
        first = json.loads(next(stream))
    if first['seed']!=cfg['seed'] or first['stage']!='prepare':
        return
    metadata = {}
    for name in names:
        meta = load(folder/f'{name}.json')
        metadata[name] = {key:value for key,value in meta.items()
                          if key not in ('anchors','board','part_vertices_mm','part_faces')}
    return dict(config={k:cfg[k] for k in ('seed','views','width','height','samples','face') if k in cfg},
                metadata=metadata, report=report, elapsedMs=(status['time']-first['time'])*1000)


def compact_round(directory):
    folder = Path(directory).absolute()
    root = Path(__file__).resolve().parent/'测试结果'
    if (folder.parent.parent != root or root.resolve()!=root or folder.resolve()!=folder or
            not folder.name.isdecimal() or not re.fullmatch(r'\d{8}-\d{6}-\d{6}',folder.parent.name)):
        return False
    dest = folder/'stats.json'
    if dest.exists():
        return False
    data = archive_data(folder)
    if not data:
        return False
    cfg = load(folder/'config.json')
    data['config']['sampling'] = cfg.get('sampling','fixed')
    data['config']['device_qr_mm'] = cfg.get('device_qr_mm')
    events = [json.loads(line) for line in (folder/'events.jsonl').read_text('utf8').splitlines()]
    if not events or events[-1]['stage']!='done' or any(e['seed']!=cfg['seed'] for e in events):
        return False
    files = {folder/f'{name}.png' for name in slot_names(cfg)+['TL','TR','BR','BL']}
    for name in data['metadata']:
        files.update(folder/p for p in (f'{name}.png',f'{name}.json',f'{name}-preview.jpg',
                                        f'preview-{name}-low.png',f'preview-{name}-final.png'))
    live = folder/'live'
    for event in events:
        if event.get('scanPreview'):
            p = Path(event['scanPreview'])
            if (p.parent.parent==live and p.parent.name.isdecimal()
                    and re.fullmatch(r'scan-\d+-\d+\.png',p.name)):
                files.add(p)
    files.update(folder/p for p in ('events.jsonl','render.log','status.json','config.json','report.json'))
    log = folder.parent/f'{folder.name}.log'
    if log.is_file() and log.read_bytes().startswith(b'EVENT '):
        files.add(log)
    temp = folder/uuid4().hex
    with temp.open('x',encoding='utf8') as stream:
        json.dump(data,stream,ensure_ascii=False,separators=(',',':'))
        stream.flush()
        os.fsync(stream.fileno())
    temp.replace(dest)
    if load(dest)!=data:
        return False
    for p in files:
        if p.is_file() and not p.is_symlink() and p.resolve()==p:
            p.unlink()
    for p in [*{f.parent for f in files if f.parent.parent==live},live]:
        if p.is_dir() and p.resolve()==p and not any(p.iterdir()):
            p.rmdir()
    return True

AXES = (*LIMIT, 'energy','distance','height','irradiance')


def interval(axis, value):
    if axis in ('energy','irradiance'):
        base = 200 if axis=='energy' else .125
        if value<base:
            return 0,base
        lower = base*2**math.floor(math.log2(value/base))
        return lower,2*lower
    if axis in ('distance','height'):
        width = 50 if axis=='distance' else 5
        lower = int(value//width)*width
        return lower,lower+width
    start = min(int(value//5)*5,LIMIT[axis]-5)
    return start, start+5


def matched_layers(rows, axis):
    # Only compare observed groups within coarsened strata. Never use outcomes
    # to select the reference interval or the variables defining a stratum.
    layers = defaultdict(lambda: defaultdict(list))
    targets = ('pose','view') if axis=='joint' else (axis,)
    for r in rows:
        if any(r.get(k) is None for k in (*LIMIT,'energy','height','distance',*targets)):
            continue
        controls = dict(pose=int(r['pose']//10), incidence=int(r['incidence']//10),
                        view=interval('view',r['view']), distance=interval('distance',r['distance']),
                        height=interval('height',r['height']),energy=interval('energy',r['energy']))
        for name in targets:
            controls.pop(name,None)
        if axis!='irradiance':
            # Surface-to-light angle changes with orientation. Match lamp elevation
            # instead for orientation contrasts. Irradiance uses the lamp geometry itself.
            key, step = ('lightZ',150) if 'pose' in targets or axis=='incidence' else ('lightAngle',45)
            if r.get(key) is None or r.get('lightDistance') is None:
                continue
            controls['lamp'] = (int(r[key]//step),int(r['lightDistance']//250))
        slot = r['slot']
        middle = (int(slot[1:])-1)%8 not in (0,7) if slot.startswith('F') else slot[0] in ('BC' if r.get('scene_mode')=='front' else 'B')
        zone = 'middle' if middle else 'outer'
        stratum = (zone,r['device'],r.get('sampling'),r.get('scene_mode'),r.get('wasmSha256'),
                   *controls.values())
        group = tuple(v for k in targets for v in interval(k,r[k]))
        layers[stratum][group].append(r)
    return [layer for layer in layers.values() if len(layer)>1]


def seed_rates(rows):
    by_seed = defaultdict(list)
    for r in rows:
        by_seed[r['seed']].append(r['status']=='correct')
    return {seed:sum(values)/len(values) for seed,values in by_seed.items()}


def paired(pairs, ref):
    # Each shared stratum has the same weight on both sides. The jackknife
    # removes the same seed across all its slots, frames and affected strata.
    info = dict(adjusted=None,referenceRate=None,delta=None,se=None,strata=len(pairs),
                referenceLo=ref[0] if ref else None,referenceHi=ref[1] if ref else None,
                support=0,supportRounds=0,referenceSupport=0,referenceRounds=0)
    if not pairs:
        return info
    left, right = set(), set()
    a = b = 0
    removed = Counter()
    changes = Counter()
    for group, baseline in pairs:
        x, y = seed_rates(group), seed_rates(baseline)
        left.update(x)
        right.update(y)
        info['support'] += len(group)
        info['referenceSupport'] += len(baseline)
        u, v = sum(x.values())/len(x), sum(y.values())/len(y)
        a += u
        b += v
        for seed in x.keys() | y.keys():
            if (seed in x and len(x)==1) or (seed in y and len(y)==1):
                removed[seed] += 1
                changes[seed] -= u-v
            else:
                if seed in x:
                    changes[seed] += (u-x[seed])/(len(x)-1)
                if seed in y:
                    changes[seed] -= (v-y[seed])/(len(y)-1)
    n = len(pairs)
    info.update(adjusted=100*a/n,referenceRate=100*b/n,delta=100*(a-b)/n,
                supportRounds=len(left),referenceRounds=len(right))
    seeds = left | right
    if min(len(left),len(right))>1 and all(removed[s]<n for s in seeds):
        estimates = [100*(a-b+changes[s])/(n-removed[s]) for s in seeds]
        mean = sum(estimates)/len(seeds)
        info['se'] = math.sqrt((len(seeds)-1)/len(seeds)*sum((z-mean)**2 for z in estimates))
    return info


def comparisons(rows,axis,observed):
    layers = matched_layers(rows,axis)
    common = [layer for layer in layers if len(layer)==observed]
    layers = common or layers
    coverage = Counter(k for layer in layers for k in layer)
    ref = None if axis=='joint' or not coverage else min(coverage,key=lambda k:(-coverage[k],k))
    pairs = defaultdict(list)
    for layer in layers:
        if ref and ref not in layer:
            continue
        baseline = layer[ref] if ref else [r for group in layer.values() for r in group]
        for group, values in layer.items():
            pairs[group].append((values,baseline))
    return ref,pairs,'common' if common else 'matched'

def curves(rows):
    rows = list(rows)

    groups = defaultdict(list)
    for row in rows:
        for axis in AXES:
            if row.get(axis) is None:
                continue
            groups[axis,interval(axis,row[axis])].append(row)
        groups['joint',interval('pose',row['pose'])+interval('view',row['view'])].append(row)
    result = {axis:[] for axis in (*AXES,'joint')}
    observed = Counter(axis for axis,bounds in groups)
    matches = {axis:comparisons(rows,axis,count) for axis,count in observed.items()}
    for (axis,bounds), group in sorted(groups.items()):
        ref,pairs,mode = matches[axis]
        counts = Counter(r['status'] for r in group)
        result[axis].append(dict(zip(('lo','hi','viewLo','viewHi'),bounds),
            total=len(group),rounds=len({r['seed'] for r in group}),
            rate=100*counts['correct']/len(group),unlocated=sum(r['unlocated'] for r in group),
            standardization=mode if pairs[bounds] else 'none',
            **paired(pairs[bounds],ref),**{k:counts[k] for k in STATUS}))
    return result


def export(path, fields, rows):
    temp = path.with_suffix('.'+uuid4().hex)
    with temp.open('w', newline='', encoding='utf-8-sig') as stream:
        writer = csv.DictWriter(stream, fieldnames=fields)
        writer.writeheader()
        writer.writerows(rows)
    temp.replace(path)


def summarize(batch, output=None):
    batch = Path(batch)
    out = Path(output) if output else batch
    out.mkdir(parents=True,exist_ok=True)
    issues = []
    rows = list(observations(batch, issues))
    result = {key:curves(r for r in rows if key=='all' or r['device']==key)
              for key in ('sensor','all')}
    export(out/'angles.csv',FIELDS,(dict(device=k,axis=a,**row) for k,data in result.items()
                                       for a,groups in data.items() for row in groups))
    export(out/'observations.csv',DETAIL,rows)
    duplicates = sum(msg.endswith(': duplicate') for msg in issues)
    result['missingByAxis'] = {key: {axis:sum(r.get(axis) is None for r in rows if key=='all' or r['device']==key) for axis in AXES} for key in ('sensor','all')}
    result['sampling'] = {mode: sorted({r['round'] for r in rows if r['sampling']==mode}) for mode in sorted({r['sampling'] for r in rows})}
    result.update(issues=issues,missing=len(issues)-duplicates,duplicates=duplicates,
                  observations=len(rows),rounds=len({r['seed'] for r in rows}))
    temp = out / uuid4().hex
    temp.write_text(json.dumps(result,ensure_ascii=False,indent=2),'utf8')
    temp.replace(out/'angles.json')
    return result


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('batch',type=Path)
    parser.add_argument('--output',type=Path)
    parser.add_argument('--compact', action='store_true')
    args = parser.parse_args()
    if args.compact:
        folders = sorted(p for p in args.batch.iterdir() if p.is_dir() and p.name.isdecimal())
        print('Compacted',sum(compact_round(p) for p in folders))
    stats = summarize(args.batch, args.output)
    print({k:stats[k] for k in ('rounds','observations','missing','duplicates')})
