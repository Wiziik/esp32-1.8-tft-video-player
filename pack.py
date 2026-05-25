#!/usr/bin/env python3
import os, struct, glob, sys

frames = sorted(glob.glob("frames/f*.jpg"))
if not frames:
    sys.exit("no frames found")

os.makedirs("data", exist_ok=True)
out = "data/video.mjr"

sizes = [os.path.getsize(f) for f in frames]
count = len(frames)
maxsz = max(sizes)

with open(out, "wb") as o:
    o.write(b"MJR1")
    o.write(struct.pack("<I", count))
    o.write(struct.pack("<I", maxsz))
    for s in sizes:
        o.write(struct.pack("<I", s))
    for f in frames:
        with open(f, "rb") as fh:
            o.write(fh.read())

total = os.path.getsize(out)
print(f"packed {count} frames -> {out}  ({total} bytes, max frame {maxsz})")
