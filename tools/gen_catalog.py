#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Writes the signal table of docs/data-catalog.md (between its markers) from
src/core/signals.cpp, src/core/obd.cpp, src/core/cds.cpp and src/core/defs.cpp,
so the documentation never drifts from the code. `--check` fails when stale."""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
START, END = "<!-- catalog:start -->", "<!-- catalog:end -->"
UNIT = {"kQNone": "", "kQState": "state", "kQRpm": "1/min", "kQPercent": "%", "kQTemp": "°C", "kQPressure": "kPa",
        "kQPressureHi": "kPa (shown bar)", "kQSpeed": "km/h", "kQDistance": "km", "kQVolume": "L", "kQFuelRate": "L/h",
        "kQConsumption": "L/100 km", "kQTorque": "Nm", "kQVoltage": "V", "kQCurrent": "A", "kQMassFlow": "g/s",
        "kQMass": "g", "kQTime": "s", "kQCount": "count", "kQPpm": "ppm"}
SYS = {"kSysEngine": "Engine", "kSysCooling": "Cooling", "kSysLubrication": "Lubrication", "kSysAirBoost": "Air & boost",
       "kSysFuel": "Fuel", "kSysElectrical": "Electrical", "kSysExhaust": "Exhaust & DPF", "kSysDrivetrain": "Drivetrain",
       "kSysChassis": "Chassis", "kSysClimate": "Climate", "kSysVehicle": "Vehicle",
       "kSysScr": "SCR / AdBlue"}


def main():
    sig = (ROOT / "src/core/signals.cpp").read_text()
    enum = re.findall(r"^\s+(k[A-Z]\w+),", (ROOT / "src/core/signals.hpp").read_text().split("enum Signal {")[1].split("};")[0], re.M)
    rows = re.findall(r'\{"(\w+)",\s*(kSys\w+),\s*(kQ\w+),\s*(\d+),\s*(true|false),\s*([^,]+),\s*([^,]+),\s*([^,]+),\s*([^,]+),\s*([^,]+),\s*([^,]+),\s*(\d+)\}', sig)
    obd = (ROOT / "src/core/obd.cpp").read_text()
    pid_of = {}
    for pid, body in re.findall(r"case 0x([0-9A-F]{2}): ((?:out\[\d\] = \w+; )+)return", obd):
        for s in re.findall(r"= (\w+);", body):
            pid_of.setdefault(s, []).append(pid)
    cds = (ROOT / "src/ui/screens.cpp").read_text()
    names = re.findall(r'"([a-zA-Z]+\.[A-Za-z]+)"', (ROOT / "src/core/cds.cpp").read_text().split("kNames[kCdsCount]")[1].split("};")[0])
    cds_enum = re.findall(r"^\s+(kCds\w+),", (ROOT / "src/core/cds.hpp").read_text(), re.M)
    cds_of = {}
    for s, n in re.findall(r"\{(k\w+), (kCds\w+)\}", cds):
        cds_of.setdefault(s, []).append(names[cds_enum.index(n)])
    builtin = {}
    for s, ecu, did in re.findall(r"\{(k\w+), 0x([0-9A-F]{2}), 0x([0-9A-F]{4}),", (ROOT / "src/core/defs.cpp").read_text()):
        builtin[s] = f"22 {did} @ {ecu} (experimental)"
    lim = lambda v: "" if v.strip() == "N" else v.strip()
    out = ["| Key | System | Unit | Sources | Warn | Critical | Refresh ms |",
           "| --- | --- | --- | --- | --- | --- | --- |"]
    for name, row in zip(enum, rows):
        key, system, q, _dec, ess, lo, hi, wlo, whi, clo, chi, period = row
        if key.startswith("custom"):
            continue
        src = []
        if name in cds_of:
            src.append("CDS " + ", ".join(f"`{n}`" for n in cds_of[name]))
        if name in pid_of:
            src.append("OBD/UDS " + ", ".join(f"PID {p}" for p in pid_of[name]))
        if name in builtin:
            src.append("UDS " + builtin[name])
        if name in ("kBoost",):
            src.append("calculated: MAP − baro")
        if name == "kTorque":
            src.append("calculated: PID 62 × PID 63")
        if name == "kDpfRegen":
            src.append("calculated (estimated): filter inlet or exhaust ≥ 500 °C for 60 s, engine running; definition file")
        if not src:
            src.append("definition file only")
        warn = " / ".join(x for x in (("< " + lim(wlo)) if lim(wlo) else "", ("> " + lim(whi)) if lim(whi) else "") if x)
        crit = " / ".join(x for x in (("< " + lim(clo)) if lim(clo) else "", ("> " + lim(chi)) if lim(chi) else "") if x)
        out.append(f"| `{key}` | {SYS[system]} | {UNIT[q]} | {'; '.join(src)} | {warn} | {crit} | {period} |")
    table = "\n".join(out)
    doc = ROOT / "docs/data-catalog.md"
    text = doc.read_text()
    new = text.split(START)[0] + START + "\n" + table + "\n" + END + text.split(END)[1]
    if "--check" in sys.argv:
        sys.exit(0 if new == text else "docs/data-catalog.md is stale: run tools/gen_catalog.py")
    doc.write_text(new)
    print(f"docs/data-catalog.md: {len(out) - 2} values")


if __name__ == "__main__":
    main()
