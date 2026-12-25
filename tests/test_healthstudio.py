# SPDX-License-Identifier: MPL-2.0
"""Health Studio as NBT Manager starts it, and what its package promises.

- the health check without a window, as after an install;
- user launches under Xvfb with the iDrive controller's socket: the demo
  scenarios (full, no data, stale), the original NBT's CPU-drawn frames
  (NBT_VIDEO_CPU=1), a tour of every view with the knob, the long BACK hold;
- a launch without car data or diagnostics granted: it says so and runs;
- the signed package: its bridge, the read-only diagnostics policy (no clear,
  no control), the car-data names (no VIN), its settings;
- the source: no request that writes, clears or actuates is ever built.
"""

import os
from pathlib import Path
import re
import select
import shutil
import signal
import socket
import struct
import subprocess
import sys
import tempfile
import time
import unittest

ROOT = Path(__file__).resolve().parents[1]
APP = Path(os.environ.get("NBT_HEALTHSTUDIO_APP", ROOT / "build/nbt-healthstudio-host"))
MGR_DIR = Path(os.environ.get("NBT_MGR_DIR", ROOT / ".deps/manager"))
SDK_DIR = Path(os.environ.get("NBT_SDK_DIR", ROOT / ".deps/sdk"))

BACK = 1 << 2  # the SDK's nbt/controller_wire.h
PUSH = 1 << 0


def controller_state(sequence, keys=0, rotation=0):
    return struct.pack("<BBBBIIi", 0x43, 1, 1, 0, sequence, keys, rotation)


def xvfb():
    r, w = os.pipe()
    proc = subprocess.Popen(
        ["Xvfb", "-displayfd", str(w), "-screen", "0", "1280x480x24", "-nolisten", "tcp"],
        pass_fds=(w,), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    os.close(w)
    number = b""
    while not number.endswith(b"\n"):
        ready, _, _ = select.select([r], [], [], 10)
        chunk = os.read(r, 1) if ready else b""
        if not chunk:
            break
        number += chunk
    os.close(r)
    return proc, ":" + number.decode().strip()


class App:
    """The application, its log (standard error) read by line."""

    def __init__(self, env, args=(), pass_fds=()):
        full = {k: v for k, v in os.environ.items() if not k.startswith("NBT_")}
        full.update(env)
        self.proc = subprocess.Popen([str(APP), *args], stdout=subprocess.DEVNULL,
                                     stderr=subprocess.PIPE, env=full, pass_fds=pass_fds)
        self.lines, self.seen, self.buf = [], [], b""

    def wait(self, pattern, timeout=20.0):
        regex, deadline = re.compile(pattern), time.monotonic() + timeout
        while True:
            while b"\n" in self.buf:
                raw, self.buf = self.buf.split(b"\n", 1)
                line = raw.decode(errors="replace")
                self.lines.append(line)
                self.seen.append(line)
            for i, line in enumerate(self.lines):
                if regex.search(line):
                    del self.lines[: i + 1]
                    return line
            fd = self.proc.stderr.fileno()
            left = deadline - time.monotonic()
            ready, _, _ = select.select([fd], [], [], max(0.0, left)) if left > 0 else ([], [], [])
            chunk = os.read(fd, 4096) if ready else b""
            if not chunk:
                raise AssertionError(f"no line matching {pattern!r}; saw {self.seen[-30:]!r}")
            self.buf += chunk

    def stop(self, sig=signal.SIGTERM):
        if sig is not None and self.proc.poll() is None:
            self.proc.send_signal(sig)
        _, err = self.proc.communicate(timeout=20)
        self.seen.extend(err.decode(errors="replace").splitlines())
        return self.proc.returncode


@unittest.skipUnless(os.access(APP, os.X_OK), f"{APP} not built")
class CheckLaunchTest(unittest.TestCase):
    def test_reports_ready_without_a_window(self):
        """As NBT Manager runs it after an install or an update: no display,
        ready on --ready-fd, heartbeats, then SIGTERM ends it with status 0."""
        with tempfile.TemporaryDirectory() as data:
            lease_fd = os.open(Path(data) / "lease", os.O_CREAT | os.O_RDWR, 0o600)
            rfd, wfd = os.pipe()
            env = {"NBT_LAUNCH": "check", "NBT_DATA_DIR": data}
            app = App(env, ["--ready-fd", str(wfd), "--lease-fd", str(lease_fd)], (wfd, lease_fd))
            os.close(wfd)
            try:
                app.wait(r"ready, 1280x480")
                for _ in range(2):  # ready, then a heartbeat
                    readable, _, _ = select.select([rfd], [], [], 5.0)
                    self.assertEqual(os.read(rfd, 1) if readable else b"", b"R")
                self.assertEqual(app.stop(), 0, app.seen[-20:])
                # A health check keeps nothing in the data folder.
                self.assertEqual(sorted(p.name for p in Path(data).iterdir()), ["lease"])
            finally:
                if app.proc.poll() is None:
                    app.proc.kill()
                os.close(rfd)
                os.close(lease_fd)


@unittest.skipUnless(os.access(APP, os.X_OK), f"{APP} not built")
@unittest.skipUnless(shutil.which("Xvfb"), "Xvfb not installed")
class UserLaunchTest(unittest.TestCase):
    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp(prefix="nbt-healthstudio-"))
        self.x, self.display = xvfb()
        self.controller_app, self.controller = socket.socketpair(socket.AF_UNIX, socket.SOCK_DGRAM)
        self.seq = 0

    def tearDown(self):
        self.controller_app.close()
        self.controller.close()
        self.x.terminate()
        self.x.wait(timeout=5)
        shutil.rmtree(self.tmp, ignore_errors=True)

    def start(self, extra_env=None, caps="show,controller", extra_fds=(), **settings):
        env = {
            "NBT_LAUNCH": "user", "DISPLAY": self.display, "LIBGL_ALWAYS_SOFTWARE": "1",
            "NBT_NO_AUDIO": "1", "NBT_DATA_DIR": str(self.tmp),
            "NBT_BRIDGE_CAPS": caps,
            "NBT_CONTROLLER_FD": str(self.controller_app.fileno()),
        }
        env.update({"NBT_SETTING_" + k.upper(): v for k, v in settings.items()})
        env.update(extra_env or {})
        app = App(env, pass_fds=(self.controller_app.fileno(), *extra_fds))
        self.addCleanup(lambda: app.proc.poll() is None and app.proc.kill())
        app.wait(r"ready, 1280x480, caps " + caps)
        return app

    def send(self, keys=0, rotation=0):
        self.seq += 1
        self.controller.send(controller_state(self.seq, keys, rotation))

    def test_developer_consent_and_companion_catalog(self):
        """Actual companion protocol: later remains off, opt-in is persisted,
        system rows and values are visible only with consent, off persists."""
        page = self.tmp / "companion.page"
        events = self.tmp / "companion.events"
        fd = os.open(page, os.O_CREAT | os.O_RDWR, 0o600)
        previous = None
        if fd != 11:
            try:
                previous = os.dup(11)
            except OSError:
                pass
            os.dup2(fd, 11)
        def launch(moving=False):
            events.write_text("")
            return self.start({"NBT_COMPANION_FD": "11", "NBT_COMPANION_EVENTS": str(events),
                               "NBT_LANGUAGE": "en", "NBT_HS_DEMO_AT": "250" if moving else "0"},
                              caps="show,controller,companion", extra_fds=(11,),
                              source="demo" if moving else "demo-parked")
        def wait_for(needle):
            until = time.monotonic() + 8
            while time.monotonic() < until:
                body = page.read_text(errors="replace")
                if needle in body:
                    return body
                time.sleep(0.1)
            self.fail(f"missing {needle!r} in companion page: {body!r}")
        def event(seq, name, value=""):
            events.write_text(f"{seq}\t{name}\t{value}\n")
        pref = self.tmp / "developer-mode.txt"
        try:
            a = launch()
            wait_for("button\tdev-on")
            event(1, "dev-later")
            time.sleep(1)
            self.assertFalse(pref.exists())
            self.assertEqual(a.stop(), 0)
            a = launch()
            wait_for("button\tdev-on")
            event(1, "dev-on")
            a.wait("developer mode on: saved")
            self.assertEqual(pref.read_text(), "on\n")
            event(2, "tab", "Developer diagnostics")
            wait_for("list\tsystem")
            event(3, "system", "sys5")
            wait_for("list\tcatalog")
            self.assertEqual(a.stop(), 0)
            a = launch(moving=True)
            time.sleep(2)
            event(1, "tab", "Developer diagnostics")
            moving_page = wait_for("list\tsystem")
            self.assertNotIn("button\tdev-off", moving_page)
            event(2, "dev-off")
            time.sleep(1)
            self.assertEqual(pref.read_text(), "on\n")
            self.assertEqual(a.stop(), 0)
            a = launch()
            time.sleep(3)
            event(1, "tab", "Developer diagnostics")
            wait_for("button\tdev-off")
            event(2, "dev-off")
            a.wait("developer mode off: saved")
            self.assertEqual(pref.read_text(), "off\n")
            self.assertEqual(a.stop(), 0)
            a = launch()
            time.sleep(3)
            self.assertNotIn("button\tdev-on", page.read_text())
            self.assertEqual(a.stop(), 0)
            a = launch(moving=True)
            time.sleep(2)
            event(1, "dev-on")
            time.sleep(1)
            self.assertEqual(pref.read_text(), "off\n")
            self.assertEqual(a.stop(), 0)
        finally:
            if previous is not None:
                os.dup2(previous, 11)
                os.close(previous)
            elif fd != 11:
                os.close(11)
            os.close(fd)

    def test_locale_matrix_companion_text(self):
        """Actual user launches: all catalog languages plus unknown-code fallback."""
        locales = ("en", "fr", "de", "it", "es", "zh", "ja", "cs", "pl", "pt", "ru", "ko", "zh-TW", "unknown")
        page = self.tmp / "localized.page"
        events = self.tmp / "localized.events"
        fd = os.open(page, os.O_CREAT | os.O_RDWR, 0o600)
        previous = None
        if fd != 11:
            try:
                previous = os.dup(11)
            except OSError:
                pass
            os.dup2(fd, 11)
        try:
            for locale in locales:
                with self.subTest(locale=locale):
                    catalog = ROOT / "text" / (("en" if locale == "unknown" else locale) + ".txt")
                    values = dict(line.split(" = ", 1) for line in catalog.read_text().splitlines() if not line.startswith("#") and " = " in line)
                    page.write_text("")
                    events.write_text("")
                    app = self.start({"NBT_COMPANION_FD": "11", "NBT_COMPANION_EVENTS": str(events),
                                      "NBT_LANGUAGE": locale}, caps="show,controller,companion",
                                     extra_fds=(11,), source="demo-parked")
                    try:
                        deadline = time.monotonic() + 8
                        while time.monotonic() < deadline:
                            body = page.read_text(errors="strict")
                            if "button\tdev-on\t" + values["dev_enable"] in body and values["dev_prompt"] in body:
                                break
                            time.sleep(0.1)
                        self.assertIn("button\tdev-on\t" + values["dev_enable"], body)
                        self.assertIn(values["dev_prompt"], body)
                        self.assertEqual(app.stop(), 0, app.seen[-20:])
                    finally:
                        if app.proc.poll() is None:
                            app.proc.kill()
                            app.proc.wait()
        finally:
            if previous is not None:
                os.dup2(previous, 11)
                os.close(previous)
            elif fd != 11:
                os.close(11)
            os.close(fd)

    def test_demo_runs_and_stops_when_asked(self):
        app = self.start(source="demo", debug_log="on")
        time.sleep(1.5)
        self.assertIsNone(app.proc.poll())
        self.assertEqual(app.stop(), 0, app.seen[-20:])
        # Regression (2026-12-24): the screens were rebuilt, empty, before every
        # frame because Surface::bind() never clears its `rebound` flag.
        rebuilds = [l for l in app.seen if "frame rebound" in l]
        self.assertLessEqual(len(rebuilds), 1, rebuilds)

    def test_every_view_with_the_knob(self):
        """Parked (demo-parked): the knob turns through all twelve views and a
        push opens each view's selection (on Advanced: the next set); nothing
        crashes. With the F11 profile, so the capability paths run too."""
        app = self.start(source="demo-parked", profile="f11-n57-scr")
        time.sleep(3.0)  # parked for 2 s: every view unlocked
        self.send()
        rotation = 0
        for _ in range(14):
            rotation += 1
            self.send(rotation=rotation)
            time.sleep(0.15)
            self.send(keys=PUSH, rotation=rotation)
            time.sleep(0.1)
            self.send(rotation=rotation)
            time.sleep(0.1)
            self.send(keys=BACK, rotation=rotation)  # out of a selection
            time.sleep(0.05)
            self.send(rotation=rotation)
        time.sleep(0.5)
        self.assertIsNone(app.proc.poll(), app.seen[-20:])
        self.assertEqual(app.stop(), 0, app.seen[-20:])

    def test_original_nbt_cpu_frames(self):
        """The NBT (x86) has no shader compiler: the same screens through the
        CPU path, as on that head unit."""
        app = self.start(extra_env={"NBT_VIDEO_CPU": "1"}, source="demo")
        time.sleep(1.5)
        self.assertIsNone(app.proc.poll(), app.seen[-20:])
        self.assertEqual(app.stop(), 0, app.seen[-20:])

    def test_no_data_and_stale_scenarios(self):
        for source in ("demo-nodata", "demo-stale", "demo-warning", "demo-cardata", "demo-std"):
            with self.subTest(source=source):
                app = self.start(source=source)
                time.sleep(0.8)
                self.assertIsNone(app.proc.poll(), app.seen[-20:])
                self.assertEqual(app.stop(), 0, app.seen[-20:])

    def test_without_car_data_or_diagnostics(self):
        """A manager that grants neither: the application says so and runs."""
        app = self.start(source="auto")
        self.assertTrue(any("car data not granted" in l for l in app.seen), app.seen[-20:])
        self.assertTrue(any("diagnostics not granted" in l for l in app.seen), app.seen[-20:])
        time.sleep(0.5)
        self.assertEqual(app.stop(), 0, app.seen[-20:])

    def test_history_is_kept_locally(self):
        app = self.start(source="demo")
        time.sleep(6.5)
        self.assertEqual(app.stop(), 0, app.seen[-20:])
        sessions = sorted((self.tmp / "history").glob("session-*.csv"))
        self.assertTrue(sessions, list(self.tmp.rglob("*")))
        lines = sessions[0].read_text().splitlines()
        self.assertTrue(lines[1].startswith("utc,rpm,"), lines[:2])
        self.assertGreaterEqual(len(lines), 3)
        self.assertNotIn("vin", lines[1].lower())
        # 0.2.0: the session's summary is written when it ends.
        summary = (self.tmp / "history" / "sessions.csv").read_text().splitlines()
        self.assertTrue(summary[0].startswith("session,utc_start,"), summary[:1])
        self.assertEqual(len(summary), 2, summary)

    def test_retains_bounded_legacy_csvs_at_launch(self):
        """Migration is exercised by the actual launched desktop application."""
        history = self.tmp / "history"
        history.mkdir()
        fixtures = (
            (self.tmp / "trips.csv",
             "utc_start,duration_s,distance_km,estimated,fuel_l,max_coolant,max_oil,min_voltage,regen",
             lambda i: f"0,60,{i}.0,0,-1.00,-999,-999,0.00,0", 2),
            (self.tmp / "regen.csv",
             "utc_start,duration_s,distance_km,max_temp,since_before_km,evidence,outcome",
             lambda i: f"0,60,{i}.0,-999,-1,0,3", 2),
            (history / "sessions.csv",
             "session,utc_start,utc_end,rows,odo_start,odo_end,max_coolant,max_oil,max_egt,max_speed,max_dpf_in,min_voltage,min_soc,regen_hot",
             lambda i: f"{i},0,0,1,-1,-1,-999,-999,-999,-999,-999,999.00,999,0", 0),
        )
        for path, header, row, _ in fixtures:
            path.write_text(header + "\n" + "".join(row(i) + "\n" for i in range(1, 1201))
                            + "Z" * 8193 + row(9999) + "\n" + row(9999))
        # No live samples means no new session can be created by this fixture.
        app = self.start(source="demo-nodata")
        self.assertEqual(app.stop(), 0, app.seen[-20:])
        for path, header, _, index in fixtures:
            lines = path.read_text().splitlines()
            self.assertEqual(lines[0], header)
            self.assertEqual(len(lines), 257)
            self.assertEqual([int(float(line.split(",")[index])) for line in lines[1:]], list(range(945, 1201)))
            self.assertFalse(Path(str(path) + ".new").exists())

    def test_a_recorded_session_replays_on_the_desktop(self):
        """NBT_HS_REPLAY: a history file as the data source, matched by key
        (an unknown column is skipped), marked as a replay."""
        rec = self.tmp / "recorded.csv"
        rec.write_text("# Health Studio history\nutc,speed,rpm,coolant,module_voltage,no_such_value\n"
                       + "".join(f"{1798113600 + 5 * i},0,{800 + i},{80 + i % 5},14.1,1\n" for i in range(30)))
        app = self.start(extra_env={"NBT_HS_REPLAY": str(rec)}, source="demo")
        self.assertTrue(any(re.search(r"replay: .*recorded.csv, 30 rows, 4 values", l) for l in app.seen), app.seen[-20:])
        time.sleep(1.0)
        self.assertIsNone(app.proc.poll(), app.seen[-20:])
        self.assertEqual(app.stop(), 0, app.seen[-20:])

    def test_a_long_back_hold_quits(self):
        app = self.start(source="demo")
        self.send()
        self.send(keys=BACK)
        app.wait(r"BACK held: closing", timeout=4)
        self.assertEqual(app.stop(None), 0, app.seen[-20:])


def package_lines():
    return [raw for raw in (ROOT / "release/package.args").read_text().splitlines() if not raw.startswith("#")]


def arg(name):
    lines = package_lines()
    return lines[lines.index(name) + 1]


class PolicyTest(unittest.TestCase):
    """What the package asks of NBT Manager, from release/package.args."""

    def test_diagnostics_are_read_only(self):
        rule = arg("--bridge-diag")
        for part in rule.split(","):
            _, classes = part.split(":")
            self.assertTrue(set(classes.split("+")) <= {"read", "codes"}, part)
        for word in ("clear", "control", "drive", "mhd"):
            self.assertNotIn(word, rule)

    def test_fault_units_match_the_policy(self):
        src = (ROOT / "src/car/diag_worker.cpp").read_text()
        units = re.search(r"kFaultUnits\[\] = \{([^}]*)\}", src).group(1)
        code_units = [int(u, 16) for u in re.findall(r"0x([0-9A-Fa-f]{2})", units)]
        policy = {int(p.split(":")[0], 16): p.split(":")[1].split("+") for p in arg("--bridge-diag").split(",")}
        for u in code_units:
            self.assertIn("codes", policy.get(u, []), f"{u:02x} not granted codes")
        self.assertEqual(sorted(code_units), sorted(policy))

    def test_car_data_names(self):
        names = arg("--bridge-cds").split(",")
        self.assertLessEqual(len(names), 16)
        self.assertLessEqual(len(arg("--bridge-cds")), 255)
        self.assertNotIn("vehicle.VIN", names)
        self.assertFalse(any(n.startswith("navigation.") for n in names))  # no position
        src = (ROOT / "src/core/cds.cpp").read_text()
        table = src[src.index("kNames[kCdsCount]"):src.index("};", src.index("kNames[kCdsCount]"))]
        self.assertEqual(re.findall(r'"([a-zA-Z]+\.[A-Za-z]+)"', table), names,
                         "src/core/cds.cpp and release/package.args differ")

    def test_settings_fit_the_manager(self):
        lines = package_lines()
        settings = [lines[i + 1] for i, l in enumerate(lines) if l == "--setting"]
        self.assertLessEqual(len(settings), 12)
        for s in settings:
            key, _label, default, choices = s.split("|")
            self.assertRegex(key, r"^[a-z][a-z0-9_]{0,15}$")
            self.assertIn(default, choices.split(","))
            self.assertLessEqual(len(choices.split(",")), 6)
            self.assertLessEqual(len(_label), 24)
            for c in choices.split(","):
                self.assertRegex(c, r"^[a-z0-9_-]{1,12}$")


class SourceSafetyTest(unittest.TestCase):
    """No request that writes, clears or actuates is ever built."""

    def test_no_writing_services(self):
        for path in (ROOT / "src").rglob("*.cpp"):
            text = path.read_text()
            self.assertNotRegex(text, r"diag_\.clear\(", str(path))
            for line in text.splitlines():
                if re.search(r"uint8_t (req|uds)\w*\[", line):
                    # 14 clear, 2E write, 2F I/O control, 31 routine, 27 security,
                    # 11 reset, 10 session, 34/36 download, 85 DTC setting
                    self.assertNotRegex(line, r"\{\s*0x(14|2[EeFf]|31|27|11|10|3[46]|85)\b", f"{path}: {line.strip()}")

    def test_no_vin_or_position(self):
        for path in list((ROOT / "src").rglob("*.cpp")) + list((ROOT / "src").rglob("*.hpp")):
            if path.name in ("text.cpp", "text.hpp"):
                continue
            text = path.read_text()
            self.assertNotIn('"vehicle.VIN"', text, str(path))
            self.assertNotIn("0xF190", text, str(path))  # the VIN's identifier


class PackageTest(unittest.TestCase):
    def test_the_signed_package_declares_its_policy(self):
        verify = MGR_DIR / "build" / "nbt-verify"
        if not (MGR_DIR / "tools/package.py").exists() or not verify.exists():
            self.skipTest("the manager's tools/package.py or build/nbt-verify is missing")
        if not shutil.which("openssl"):
            self.skipTest("openssl is missing")
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            key, public = tmp / "app.key", tmp / "app.pub"
            subprocess.run(["openssl", "genrsa", "-out", key, "3072"], check=True, capture_output=True)
            subprocess.run(["openssl", "rsa", "-in", key, "-pubout", "-out", public], check=True,
                           capture_output=True)
            # A stand-in for the module: an ARM ELF header with the SDK's NBT ABI note.
            elf = bytearray(52)
            elf[:7] = b"\x7fELF\x01\x01\x01"
            note = struct.pack("<III", 4, 12, 1) + b"NBT\0" + struct.pack("<III", 1, 1, 1)
            struct.pack_into("<HHI", elf, 16, 3, 40, 1)
            struct.pack_into("<I", elf, 28, 52)
            struct.pack_into("<HHH", elf, 40, 52, 32, 1)
            phdr = struct.pack("<IIIIIIII", 4, 84, 0, 0, len(note), len(note), 4, 4)
            binary = tmp / "stand-in.so"
            binary.write_bytes(bytes(elf) + phdr + note)
            made = subprocess.run(["make", "-s", "-C", str(ROOT), "package", f"BUILD_DIR={tmp}",
                            f"PACKAGE_INPUT={binary}", f"APP_KEY={key}", f"NBT_MGR_DIR={MGR_DIR}",
                            f"NBT_SDK_DIR={SDK_DIR}", "APP_VERSION=0.1.0", "APP_SEQ=1000"],
                           capture_output=True, text=True)
            self.assertEqual(made.returncode, 0, made.stderr[-2000:])
            out = subprocess.run([str(verify), str(tmp / "healthstudio-0.1.0.nbt"), str(public), "healthstudio",
                                  "nbt_6.5_armv7"], check=True, capture_output=True, text=True).stdout
            self.assertIn("app=healthstudio\n", out)
            self.assertIn("bridge=1.26\n", out)
            self.assertIn("bridge-uses=show,controller,runner\n", out)
            self.assertIn("bridge-diag=" + arg("--bridge-diag") + "\n", out)
            self.assertNotIn("clear", out)


class NoticeTest(unittest.TestCase):
    def test_the_notices_are_current(self):
        if not (SDK_DIR / "tools/third_party_notices.py").exists():
            self.skipTest("no SDK checkout for its notices")
        check = subprocess.run([sys.executable, str(ROOT / "tools/make_notice.py"), "--check"],
                               env=dict(os.environ, NBT_SDK_DIR=str(SDK_DIR)),
                               capture_output=True, text=True)
        if check.returncode and "no picolibc notices" in check.stderr:
            self.skipTest("no NBT toolchain for its notices")
        self.assertEqual(check.returncode, 0, check.stderr)


if __name__ == "__main__":
    unittest.main()
