"""Render Boost.Math ULP heatmaps for two builds against an independent reference."""

from argparse import ArgumentParser
import ctypes as ct
from pathlib import Path
from threading import Lock

import mpmath as mp

PARAMETERS = (ct.c_double,) * 4
EVALUATION = ct.CFUNCTYPE(ct.c_int, *PARAMETERS, ct.POINTER(ct.c_double))
REFERENCE = ct.CFUNCTYPE(None, *PARAMETERS, ct.c_void_p, ct.c_size_t)
lock = Lock()
mp.mp.dps = 70


@REFERENCE
def hyp2f1_reference(a, b, c, z, buffer, size):
    with lock:
        value = str(mp.hyp2f1(a, b, c, z)).encode("ascii") + b"\0"
    assert len(value) <= size
    ct.memmove(buffer, value, len(value))


parser = ArgumentParser(description=__doc__)
parser.add_argument("build", type=Path)
parser.add_argument("output", type=Path)
args = parser.parse_args()
build = args.build.resolve()
before = EVALUATION(("evaluate", ct.CDLL(str(build / "before.so"))))
after = EVALUATION(("evaluate", ct.CDLL(str(build / "after.so"))))
write = ct.CDLL(str(build / "heatmap.so")).write_heatmap
write.argtypes = [EVALUATION, EVALUATION, REFERENCE, ct.c_char_p, ct.c_bool]
write.restype = ct.c_int
for name, near_one in (("negative", False), ("near-one", True)):
    print(name, flush=True)
    path = args.output / f"2f1-{name}.svg"
    if write(before, after, hyp2f1_reference, bytes(path), near_one):
        raise SystemExit(f"Failed to write {path}")
