# SPDX-License-Identifier: MPL-2.0
"""Records the real desktop application, driven by the iDrive controller's
socket as NBT Manager would pass it, under Xvfb, with ffmpeg (x11grab).

    python3 tools/record_demo.py --lang en -o build/demo/healthstudio-demo-en.mp4

What is recorded is the Linux desktop build with **simulated data** (sources
`demo` and `demo-parked`, profile f11-n57-scr): every frame says DEMO. It is
not a car and not a head unit. tools/dev.sh demo runs this in the dev image.
"""

import argparse
import os
from pathlib import Path
import shutil
import socket
import subprocess
import sys
import tempfile
import threading
import time

ROOT = Path(__file__).resolve().parents[1]
TILT_RIGHT = 1 << 11  # the SDK's nbt/controller_wire.h
sys.path.insert(0, str(ROOT / "tests"))
from test_healthstudio import APP, BACK, PUSH, App, controller_state, xvfb  # noqa: E402


class Knob:
    def __init__(self, sock):
        self.sock, self.seq, self.rot = sock, 0, 0

    def send(self, keys=0):
        self.seq += 1
        self.sock.send(controller_state(self.seq, keys, self.rot))

    def turn(self, n=1, pause=2.2):
        for _ in range(abs(n)):
            self.rot += 1 if n > 0 else -1
            self.send()
            time.sleep(pause)

    def next(self, pause=2.2):
        """Tilt right: the next view (on lists too, where turning selects)."""
        self.press(TILT_RIGHT, pause=pause)

    def press(self, key=PUSH, hold=0.12, pause=1.6):
        self.send(key)
        time.sleep(hold)
        self.send()
        time.sleep(pause)


def run(lang, source, script, data, display, log, at=0):
    a, b = socket.socketpair(socket.AF_UNIX, socket.SOCK_DGRAM)
    env = {"NBT_LAUNCH": "user", "DISPLAY": display, "LIBGL_ALWAYS_SOFTWARE": "1", "NBT_NO_AUDIO": "1",
           "NBT_DATA_DIR": str(data), "NBT_BRIDGE_CAPS": "show,controller", "NBT_CONTROLLER_FD": str(a.fileno()),
           "NBT_LANGUAGE": lang, "NBT_SETTING_SOURCE": source, "NBT_SETTING_PROFILE": "f11-n57-scr",
           "NBT_HS_DEMO_AT": str(at)}
    app = App(env, pass_fds=(a.fileno(),))
    try:
        app.wait(r"ready, 1280x480")
        knob = Knob(b)
        knob.send()
        script(knob)
    finally:
        code = app.stop()
        log.extend(app.seen)
        a.close()
        b.close()
    return code


def driving(k):
    """Source demo, 398 s into the simulated drive: on the motorway, warm, a
    regeneration starting at 400 s (the temperature estimate needs 60 s of
    heat); only the views allowed while moving can be reached."""
    time.sleep(4.0)        # Overview
    k.next(8.0)            # Essential
    k.next(4.0)            # Trip & history (marks are locked while moving)
    k.next(6.0)            # Advanced: engine
    for _ in range(4):     # diesel, thermal, electrical, SCR
        k.press(pause=6.0)
    k.next(4.0)            # parked-only views are skipped: back to Overview
    k.next(22.0)           # Essential: the regeneration badge


def parked(k):
    """Source demo-parked: every view, a selection in each where there is one."""
    time.sleep(3.0)                 # Overview, parked: all unlocked
    k.press(pause=1.0)              # select a system
    k.turn(6, 0.5)
    k.press(BACK, pause=1.0)
    k.next(2.6)                     # Essential
    k.next(2.0)                     # Trip & history
    k.turn(2, 1.0)                  # its list: maintenance, trips
    k.turn(-2, 0.5)
    for _ in range(2):              # Advanced, Battery
        k.next(2.6)
    k.next(3.5)                     # Diesel aftertreatment
    k.next(2.0)                     # Systems
    k.press(pause=0.8)
    k.turn(3, 1.2)
    k.press(BACK, pause=0.8)
    k.next(3.0)                     # Trends
    k.next(2.0)                     # Expert
    k.press(pause=0.6)
    k.turn(5, 0.6)
    k.press(BACK, pause=0.8)
    k.next(2.0)                     # Fault memory
    k.press(pause=2.5)              # read (simulated)
    k.turn(1, 1.0)                  # the first entry
    k.press(pause=4.0)              # its explanation
    k.press(pause=1.2)              # close
    k.next(3.0)                     # Share report (QR)
    k.next(3.0)                     # Data sources


class Frames:
    """Without ffmpeg in the environment: the screen as xwd pictures at about
    `fps`, and an ffmpeg concat list with each picture's real duration, to be
    encoded elsewhere (tools/dev.sh demo does it on the host)."""

    def __init__(self, display, folder, fps=12):
        self.display, self.folder, self.period = display, folder, 1.0 / fps
        self.items, self.stop_flag = [], False
        self.thread = threading.Thread(target=self.loop, daemon=True)

    def loop(self):
        n, last = len(self.items), None
        while not self.stop_flag:
            t = time.monotonic()
            name = self.folder / f"f{n:05d}.xwd"
            subprocess.run(["xwd", "-root", "-silent", "-display", self.display, "-out", str(name)], check=False)
            if last is not None:
                self.items[-1][1] = t - last
            self.items.append([name.name, self.period])
            last, n = t, n + 1
            time.sleep(max(0.0, self.period - (time.monotonic() - t)))

    def start(self):
        self.stop_flag = False
        self.thread = threading.Thread(target=self.loop, daemon=True)
        self.thread.start()

    def stop(self):
        self.stop_flag = True
        self.thread.join(timeout=10)

    def write_list(self):
        lines = [f"file '{n}'\nduration {d:.3f}\n" for n, d in self.items]
        if self.items:
            lines.append(f"file '{self.items[-1][0]}'\n")  # the concat demuxer's last-file rule
        (self.folder / "frames.txt").write_text("".join(lines))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--lang", default="en")
    out = ap.add_mutually_exclusive_group(required=True)
    out.add_argument("-o", "--out", type=Path, help="an MP4 (needs ffmpeg here)")
    out.add_argument("--frames", type=Path, help="a folder of xwd pictures and frames.txt (needs xwd only)")
    args = ap.parse_args()
    if not os.access(APP, os.X_OK):
        sys.exit(f"{APP} not built (make host)")
    x, display = xvfb()
    tmp = Path(tempfile.mkdtemp(prefix="hs-demo-"))
    log, parts = [], []
    frames = None
    if args.frames:
        args.frames.mkdir(parents=True, exist_ok=True)
        for old in args.frames.glob("f*.xwd"):
            old.unlink()
        frames = Frames(display, args.frames)
    else:
        args.out.parent.mkdir(parents=True, exist_ok=True)
    try:
        for i, (source, script, at) in enumerate((("demo", driving, 398), ("demo-parked", parked, 0))):
            data = tmp / f"data{i}"
            data.mkdir()
            if frames:
                frames.start()
                code = run(args.lang, source, script, data, display, log, at)
                frames.stop()
            else:
                part = tmp / f"part{i}.mp4"
                rec = subprocess.Popen(["ffmpeg", "-loglevel", "error", "-y", "-f", "x11grab", "-framerate", "25",
                                        "-video_size", "1280x480", "-i", display, "-c:v", "libx264", "-crf", "24",
                                        "-pix_fmt", "yuv420p", str(part)], stdin=subprocess.PIPE)
                time.sleep(0.5)
                code = run(args.lang, source, script, data, display, log, at)
                rec.communicate(b"q", timeout=30)
                parts.append(part)
            if code != 0:
                sys.exit(f"the application ended with {code}: {log[-20:]}")
        if frames:
            frames.write_list()
            (args.frames / "app.log").write_text("\n".join(log) + "\n")
            print(f"record_demo: {len(frames.items)} pictures in {args.frames}")
        else:
            listing = tmp / "parts.txt"
            listing.write_text("".join(f"file '{p}'\n" for p in parts))
            subprocess.run(["ffmpeg", "-loglevel", "error", "-y", "-f", "concat", "-safe", "0", "-i", str(listing),
                            "-c", "copy", "-movflags", "+faststart", str(args.out)], check=True)
            args.out.with_suffix(".log").write_text("\n".join(log) + "\n")
            print(f"record_demo: {args.out} ({args.out.stat().st_size // 1024} KiB)")
    finally:
        x.terminate()
        x.wait(timeout=5)
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == "__main__":
    main()
