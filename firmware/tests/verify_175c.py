#!/usr/bin/env python3
"""Validate 32MB partition geometry and, if supplied, the packaged 1.75C binaries."""
import argparse
import csv
import hashlib
import json
from pathlib import Path
import struct

ROOT = Path(__file__).resolve().parents[1]


def partitions():
    with (ROOT / 'boards/175c/partitions.csv').open() as stream:
        rows = [[v.strip() for v in row] for row in csv.reader(
            line for line in stream if line.strip() and not line.lstrip().startswith('#'))]
    end = 0x9000
    for name, kind, subtype, offset, size, *_ in rows:
        start, length = int(offset, 0), int(size, 0)
        assert length > 0 and start >= end, f'Invalid/overlapping partition {name}'
        assert start % 0x1000 == 0 and length % 0x1000 == 0
        if kind == 'app':
            assert start % 0x10000 == 0 and length == 0x300000
        end = start + length
        assert end <= 0x2000000
    assert end == 0x2000000
    assert rows[2][0] == 'app0' and int(rows[2][3], 0) == 0x10000
    return {row[0]: (int(row[3], 0), int(row[4], 0)) for row in rows}


def images(folder, expected):
    manifests = list(folder.glob('*1.75C*_manifest.json'))
    assert len(manifests) == 1, 'Expected one 1.75C manifest'
    manifest = json.loads(manifests[0].read_text(encoding='utf-8-sig'))
    assert manifest['board'] == 'Waveshare ESP32-S3-Touch-AMOLED-1.75C'
    assert manifest['flashSize'] == '32MB' and manifest['deviceTested'] is False
    assert manifest['lcdResetGpio'] == 1 and manifest['touchResetGpio'] == 2
    app = next(folder.glob('*_app_0x10000.bin')).read_bytes()
    full = next(folder.glob('*_full_0x0.bin')).read_bytes()
    assert len(app) <= 0x300000 and full[0x10000:] == app
    for image in [app, full]:
        assert image[0] == 0xE9 and image[3] >> 4 == 5, 'Expected ESP image, 32MB header'
        assert struct.unpack_from('<H', image, 12)[0] == 9, 'Expected ESP32-S3'
    table = {}
    for offset in range(0x8000, 0x9000, 32):
        magic, kind, subtype, start, size, label, flags = struct.unpack_from('<HBBII16sI', full, offset)
        if magic != 0x50AA:
            break
        table[label.split(b'\0')[0].decode()] = (start, size)
    assert table == expected, 'Embedded partition table differs from source'
    for item in manifest['files']:
        data = (folder / item['file']).read_bytes()
        assert len(data) == item['bytes']
        assert hashlib.sha256(data).hexdigest() == item['sha256']


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--artifacts', type=Path)
    args = parser.parse_args()
    expected = partitions()
    if args.artifacts:
        images(args.artifacts, expected)
    print('PASS: 1.75C partition geometry' + (' and packaged images' if args.artifacts else ''))
