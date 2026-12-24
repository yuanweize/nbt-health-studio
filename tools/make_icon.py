#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Draws release/icon.png (256x256 RGBA): a gauge arc with a pulse line, the
project's own artwork (no BMW marks). Reproducible: `python3 tools/make_icon.py`."""
import math
from pathlib import Path

from PIL import Image, ImageDraw

S = 4  # supersampling
W = 256 * S
img = Image.new("RGBA", (W, W), (0, 0, 0, 0))
d = ImageDraw.Draw(img)
# Rounded tile, deep graphite to blue.
tile = Image.new("RGBA", (W, W), (0, 0, 0, 0))
g = ImageDraw.Draw(tile)
for y in range(W):
    t = y / W
    r = int(18 + 10 * t); gg = int(24 + 22 * t); b = int(34 + 50 * t)
    g.line([(0, y), (W, y)], fill=(r, gg, b, 255))
mask = Image.new("L", (W, W), 0)
ImageDraw.Draw(mask).rounded_rectangle([0, 0, W - 1, W - 1], radius=56 * S, fill=255)
img.paste(tile, (0, 0), mask)
cx, cy, rad = W / 2, W * 0.56, W * 0.34
# Track and arc (270 degrees), healthy green to accent blue.
box = [cx - rad, cy - rad, cx + rad, cy + rad]
d.arc(box, 135, 405, fill=(70, 82, 100, 255), width=18 * S)
steps = 120
for i in range(steps):
    a0 = 135 + 200 * i / steps
    a1 = 135 + 200 * (i + 1) / steps + 0.6
    t = i / steps
    col = (int(79 + (30 - 79) * t), int(214 + (144 - 214) * t), int(160 + (255 - 160) * t), 255)
    d.arc(box, a0, a1, fill=col, width=18 * S)
# Pulse line across the middle.
pts = [(-0.30, 0), (-0.12, 0), (-0.06, -0.20), (0.02, 0.22), (0.08, -0.08), (0.12, 0), (0.30, 0)]
line = [(cx + x * W, cy - W * 0.06 + y * W) for x, y in pts]
d.line(line, fill=(240, 246, 252, 255), width=12 * S, joint="curve")
for x, y in line[:1] + line[-1:]:
    d.ellipse([x - 6 * S, y - 6 * S, x + 6 * S, y + 6 * S], fill=(240, 246, 252, 255))
out = img.resize((256, 256), Image.LANCZOS)
Path(__file__).resolve().parents[1].joinpath("release/icon.png").write_bytes(b"")
out.save(Path(__file__).resolve().parents[1] / "release/icon.png")
print("release/icon.png written")
