"""compare.py REF OTHER: compare two cmusic float outputs sample by sample.

The text header is cut out wherever it is found in the file. Exits 1 if the
lengths differ or any sample is off by more than TOL.
"""
import gzip
import struct
import sys

TOL = 1e-5


def audio(path):
    op = gzip.open if path.endswith('.gz') else open
    with op(path, 'rb') as f:
        b = f.read()
    i = b.find(b'HEAD\0')
    if i >= 0:
        j = b.find(b'TAIL\0', i)
        e = b.index(b'\0', j + 5) + 1
        e += -(e - i) % 4
        b = b[:i] + b[e:]
    n = len(b) // 4
    return struct.unpack('<%df' % n, b[:n * 4])


x, y = audio(sys.argv[1]), audio(sys.argv[2])
if not x or max(map(abs, x)) == 0:
    sys.exit('reference is empty or silent')
if len(x) != len(y):
    sys.exit('%d samples, expected %d' % (len(y), len(x)))
worst = max(abs(a - b) for a, b in zip(x, y))
if not worst <= TOL or any(v != v for v in y):
    sys.exit('largest difference %g, limit %g' % (worst, TOL))
print('largest difference %.2g' % worst)
