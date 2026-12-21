"""Repack the pinned WeChat QRCode models. Python 3 and the standard library suffice."""
from pathlib import Path
import hashlib
import struct

ROOT = Path(__file__).resolve().parent
REVISION = '3487ef7cde71d93c6a01bb0b84aa0f22c6128f6b'
URL = 'https://github.com/WeChatCV/opencv_3rdparty/tree/' + REVISION
DIGESTS = {
    'model/LICENSE':'e75a0e19e2d921dbfe2a40fa4eab8eaeb3827894024342ad8424e8e9ebf8b5bd',
    'model/sr.caffemodel':'e5d36889d8e6ef2f1c1f515f807cec03979320ac81792cd8fb927c31fd658ae3',
    'model/sr.prototxt':'8ae41acba97e8b4a8e741ee350481e49b8e01d787193f470a4c95ee1c02d5b61',
    'detector/detect.caffemodel':'cc49b8c9babaf45f3037610fe499df38c8819ebda29e90ca9f2e33270f6ef809',
    'detector/detect.prototxt':'e8acfc395caf443a47f15686a9b9207b36cb8f7e6ceb8fbaf6466665e68a9466',
}

def read_pinned(name):
    data = (ROOT / name).read_bytes()
    if hashlib.sha256(data).hexdigest() != DIGESTS[name]:
        raise ValueError(f'Unexpected model revision: {name}')
    return data

# Only the wire types in the pinned Caffe models are required.
def unsigned_integer(data, pos):
    result = shift = 0
    while True:
        byte = data[pos]
        pos += 1
        result |= (byte & 127) << shift
        if byte < 128:
            return result, pos
        shift += 7

def fields(data):
    pos = 0
    while pos < len(data):
        tag, pos = unsigned_integer(data, pos)
        kind = tag & 7
        if kind == 0:
            value, pos = unsigned_integer(data, pos)
        else:
            if kind == 2:
                size, pos = unsigned_integer(data, pos)
            else:
                size = {1:8, 5:4}[kind]
            value = data[pos:pos + size]
            pos += size
        yield tag >> 3, value

def network(path):
    read_pinned(path + '.prototxt')
    result = {}
    for tag, block in fields(read_pinned(path + '.caffemodel')):
        if tag != 100:
            continue
        layer = list(fields(block))
        name = dict(layer)[1].decode('ascii')
        blobs = []
        for field, raw in layer:
            if field == 7:
                data = dict(fields(raw))[5]
                blobs.append(struct.unpack(f'<{len(data)//4}f', data))
        if blobs:
            result[name] = blobs
    return result

def transpose(data, rows):
    columns, remainder = divmod(len(data), rows)
    if remainder:
        raise ValueError(f'Tensor dimensions {len(data)} / {rows}')
    return [v for c in range(columns) for v in data[c::columns]]

def literal(x):
    # Nine significant decimal digits round-trip binary32.
    value = format(x, '.9g')
    return value + ('f' if '.' in value or 'e' in value else '.0f')

def constants(module, name, data):
    count = len(data)
    symbol = f'internal_{module}_anyThread_owned_float_array{count}Const_input_{name}_x'
    values = ''.join('    ' + ', '.join(map(literal, data[i:i+8])) + ',\n'
                     for i in range(0, count, 8))
    return f'static const float {symbol}[{count}] = {{\n{values}}};\n'

NOTICE = f"""WeChat QRCode
Copyright (C) 2021 THL A29 Limited, a Tencent company. All rights reserved.
Apache License, Version 2.0
{URL}
Modified for this application. Caffe float32 tensors are reordered for C inference.
The detector folds frozen batch normalization and scale into the first convolution.
The super-resolution nearest-neighbor path uses the four original unit weights implicitly.
"""

def super_resolution():
    model = network('model/sr')
    if model.pop('nearest') != [(1., 1., 1., 1.)]:
        raise ValueError('Expected the fixed nearest-neighbor kernel')
    layers = [
        ('conv0', 'initial'), ('db1/reduce', 'firstReduction'),
        ('db1/3x3', 'firstSpatial'), ('db1/1x1', 'firstExpansion'),
        ('db2/reduce', 'secondReduction'), ('db2/3x3', 'secondSpatial'),
        ('db2/1x1', 'secondExpansion'), ('upsample/reduce', 'projection'),
        ('upsample/deconv', 'upsampling'), ('upsample/rec', 'reconstruction'),
    ]
    text = '/* ' + NOTICE + '*/\n#pragma once\n'
    for layer, name in layers:
        weight, bias = model.pop(layer)
        text += constants('wechatSuperResolution', name + 'Weight', transpose(weight, len(bias)))
        text += constants('wechatSuperResolution', name + 'Bias', bias)
    if model:
        raise ValueError(model.keys())
    (ROOT / 'engine/wechat_sr_weights.h').write_bytes(text.encode('ascii'))


def detection():
    import math
    model = network('detector/detect')
    # Epsilon on these two frozen Caffe BN layers is 1e-5.
    mean, var, factor = model.pop('data/bn')
    if mean != (0.,) or factor != (1.,) or struct.pack('<f', var[0] + 1e-5) != struct.pack('<f', 1.):
        raise ValueError('The input normalization is not identity')
    if model.pop('data/bn/scale') != [(1.,), (0.,)]:
        raise ValueError('The input scale is not identity')
    raw, bias = model.pop('stage1')
    mean, variance, factor = model.pop('stage1/bn')
    gain, shift = model.pop('stage1/bn/scale')
    if factor != (1.,):
        raise ValueError('Unexpected running variance factor')
    scale = [g / math.sqrt(v + 1e-5) for g,v in zip(gain,variance)]
    packed = transpose([v * scale[i//9] for i,v in enumerate(raw)], 24)
    packed += [s * (b - m) + t for s,b,m,t in zip(scale,bias,mean,shift)]
    heads = []
    def append_layer(name, inputs, outputs, dest):
        matrix, offset = model.pop(name)
        if len(matrix) != inputs * outputs or len(offset) != outputs:
            raise ValueError(f'Unexpected dimensions in {name}')
        dest.extend(transpose(matrix, outputs))
        dest.extend(offset)

    channels = 24
    for stage, repeats in enumerate((4,8,4,2,2,2), 3):
        reduced = 16 if stage == 3 else 32
        for block in range(1, repeats+1):
            prefix = f'stage{stage}_{block}/conv'
            append_layer(prefix + '1', channels, reduced, packed)
            append_layer(prefix + '2', 9, reduced, packed)
            append_layer(prefix + '3', reduced, 4 * reduced, packed)
            if block == 1 and stage >= 6:
                append_layer(prefix + '4', channels, 4 * reduced, packed)
            channels = 4 * reduced
        if stage >= 4:
            append_layer(f'cls{stage-3}/conv',128,12,heads)
            append_layer(f'loc{stage-3}/conv',128,24,heads)
    if model:
        raise ValueError(model.keys())
    text = '/* ' + NOTICE + '*/\n#pragma once\n'
    text += constants('wechatDetection','network',packed)
    text += constants('wechatDetection','head',heads)
    (ROOT / 'engine/wechat_detector_weights.h').write_bytes(text.encode('ascii'))


if __name__ == '__main__':
    (ROOT / 'engine').mkdir(exist_ok=True)
    (ROOT / 'assets').mkdir(exist_ok=True)
    detection()
    super_resolution()
    (ROOT / 'assets/wechat_sr_license.txt').write_bytes(NOTICE.encode('ascii') + b'\n' + read_pinned('model/LICENSE'))


