#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Render every Health Studio simulated scene in all 13 SDK languages.

Run in the existing Linux developer image after make host:
    python3 tools/render_locales.py --shot build/linux/healthstudio-shot \
        --out build/locale-render
Use --out docs/screens/v0.5.0-candidate only to refresh reviewed evidence.
"""
from pathlib import Path
import argparse
import os
import subprocess
import tempfile
from PIL import Image

LOCALES = "en fr de it es zh ja cs pl pt ru ko zh-TW".split()
NEW = set("cs pl pt ru ko zh-TW".split())

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--shot", type=Path, required=True)
    parser.add_argument("--out", type=Path, required=True)
    opts = parser.parse_args()
    shot, out = opts.shot.resolve(), opts.out.resolve()
    out.mkdir(parents=True, exist_ok=True)
    for locale in LOCALES:
        target = out / locale
        target.mkdir(exist_ok=True)
        with tempfile.TemporaryDirectory(prefix="healthstudio-render-") as path:
            raw = Path(path)
            subprocess.run([str(shot), str(raw)], env=dict(os.environ, NBT_LANGUAGE=locale),
                           check=True, stdout=subprocess.DEVNULL)
            frames = sorted(raw.glob("*.ppm"))
            if len(frames) != 25:
                raise RuntimeError(f"{locale}: expected 25 scenes, rendered {len(frames)}")
            selected = {"overview", "essential-motorway"}
            if locale in NEW:
                selected |= {"developer-opt-in", "overview-warning", "locked-while-moving"}
            for frame in frames:
                with Image.open(frame) as source:
                    img = source.convert("RGB")
                if img.size != (1280, 480) or not any(lo != hi for lo, hi in img.getextrema()):
                    raise RuntimeError(f"{locale}/{frame.name}: incorrect size or blank frame")
                if frame.stem in selected:
                    img.save(target / (frame.stem + ".png"), optimize=True)
            print(f"{locale}: {len(frames)} rendered, {len(selected)} stored", flush=True)

if __name__ == "__main__":
    main()
