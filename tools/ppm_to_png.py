#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""PPM pictures from the shot tool (build/shots/<lang>/*.ppm) into PNG files
for the documentation (docs/screens/<lang>/*.png). Needs Pillow."""
import sys
from pathlib import Path

from PIL import Image


def main():
    src, dst = Path(sys.argv[1]), Path(sys.argv[2])
    count = 0
    for ppm in sorted(src.glob("*/*.ppm")):
        out = dst / ppm.parent.name / (ppm.stem + ".png")
        out.parent.mkdir(parents=True, exist_ok=True)
        Image.open(ppm).save(out, optimize=True)
        count += 1
    print(f"ppm_to_png: {count} pictures in {dst}")
    return 0 if count else 1


if __name__ == "__main__":
    sys.exit(main())
