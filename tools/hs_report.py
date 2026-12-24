#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Health Studio's offline report: one self-contained HTML file from the
application's data folder (copied from the head unit, or a desktop run).

    python3 tools/hs_report.py <data-folder> [-o report.html] [--session N]

Reads what the journal writes (src/core/journal.hpp): history/session-*.csv,
history/sessions.csv, trips.csv, regen.csv and report.md. Charts are inline
SVG; nothing is fetched, nothing is sent. Missing values stay gaps: a chart
never draws a line through a time without data. Standard library only.

The output contains whatever the data folder contains: keep reports of your
own car private (no VIN or position is ever recorded, but times and distances
are)."""
import argparse
import csv
import html
import math
import pathlib
import sys
import time

# The values charted per session, with their axis label (base units).
CHARTS = [
    ("coolant", "Coolant °C"), ("oil_temp", "Engine oil °C"), ("module_voltage", "Supply voltage V"),
    ("battery_current", "Battery current A"), ("boost", "Boost kPa"), ("egt", "Exhaust gas °C"),
    ("dpf_in", "DPF inlet °C"), ("dpf_since", "Since regeneration km"), ("adblue_level", "AdBlue level %"),
    ("speed", "Speed km/h"), ("rpm", "Engine speed 1/min"),
]
EVIDENCE = ["temperature (estimated)", "DDE counter", "DDE flag"]
OUTCOME = ["ongoing", "completed", "unconfirmed", "interrupted"]


def utc(ts):
    try:
        ts = int(float(ts))
    except (TypeError, ValueError):
        return "-"
    return time.strftime("%Y-%m-%d %H:%M", time.gmtime(ts)) if ts > 0 else "-"


def read_history(path):
    """Rows of (utc, {key: float}) from a session file; empty fields skipped."""
    rows, header = [], None
    with open(path, newline="", encoding="utf-8", errors="replace") as f:
        for raw in csv.reader(f):
            if not raw or raw[0].startswith("#"):
                continue
            if raw[0] == "utc":
                header = raw
                continue
            if not header or not raw[0].isdigit():
                continue
            values = {}
            for key, cell in zip(header[1:], raw[1:]):
                if cell.strip():
                    try:
                        values[key] = float(cell)
                    except ValueError:
                        pass
            rows.append((int(raw[0]), values))
    return rows


def read_csv(path):
    if not path.exists():
        return []
    with open(path, newline="", encoding="utf-8", errors="replace") as f:
        return list(csv.DictReader(f))


def svg_chart(rows, key, label, width=720, height=150):
    """A line chart of one value; a gap longer than 15 s breaks the line."""
    pts = [(t, v[key]) for t, v in rows if key in v]
    if len(pts) < 2:
        return ""
    t0, t1 = rows[0][0], rows[-1][0]
    lo, hi = min(p[1] for p in pts), max(p[1] for p in pts)
    if hi - lo < 1e-6:
        lo, hi = lo - 1, hi + 1
    pad = (hi - lo) * 0.08
    lo, hi = lo - pad, hi + pad
    x = lambda t: 48 + (width - 56) * ((t - t0) / max(1, t1 - t0))
    y = lambda v: 10 + (height - 34) * (1 - (v - lo) / (hi - lo))
    paths, run, last = [], [], None
    for t, v in pts:
        if last is not None and t - last > 15:
            paths.append(run)
            run = []
        run.append(f"{x(t):.1f},{y(v):.1f}")
        last = t
    paths.append(run)
    lines = "".join(f'<polyline points="{" ".join(r)}"/>' for r in paths if len(r) > 1)
    dots = "".join(f'<circle cx="{r[0].split(",")[0]}" cy="{r[0].split(",")[1]}" r="1.5"/>' for r in paths if len(r) == 1)
    vals = [p[1] for p in pts]
    stats = f"min {min(vals):.2f} · mean {sum(vals) / len(vals):.2f} · max {max(vals):.2f} · {len(vals)} points"
    return (f'<figure><figcaption>{html.escape(label)} <span>{stats}</span></figcaption>'
            f'<svg viewBox="0 0 {width} {height}" role="img" aria-label="{html.escape(label)}">'
            f'<line x1="48" y1="10" x2="{width - 8}" y2="10" class="g"/>'
            f'<line x1="48" y1="{height - 24}" x2="{width - 8}" y2="{height - 24}" class="g"/>'
            f'<text x="44" y="14" class="a">{hi:.1f}</text><text x="44" y="{height - 20}" class="a">{lo:.1f}</text>'
            f'<text x="48" y="{height - 6}" class="t">{utc(t0)[11:]}</text>'
            f'<text x="{width - 8}" y="{height - 6}" class="t e">{utc(t1)[11:]}</text>'
            f'<g class="l">{lines}{dots}</g></svg></figure>')


def table(rows, cols):
    head = "".join(f"<th>{html.escape(c)}</th>" for c in cols)
    body = "".join("<tr>" + "".join(f"<td>{html.escape(str(c))}</td>" for c in r) + "</tr>" for r in rows)
    return f"<table><thead><tr>{head}</tr></thead><tbody>{body}</tbody></table>"


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("folder", type=pathlib.Path)
    ap.add_argument("-o", "--output", type=pathlib.Path, default=pathlib.Path("healthstudio-report.html"))
    ap.add_argument("--session", type=int, help="chart this session (default: the newest)")
    ap.add_argument("--note", help="a banner at the top, e.g. 'Simulated data (demo)'")
    a = ap.parse_args()
    folder = a.folder
    sessions = sorted((folder / "history").glob("session-*.csv"))
    if not sessions and not (folder / "report.md").exists():
        sys.exit(f"{folder}: no history/session-*.csv and no report.md: not a Health Studio data folder")
    parts = []
    # Summary of the last report saved on the car, verbatim.
    rep = folder / "report.md"
    if rep.exists():
        parts.append("<h2>Last report saved on the head unit</h2><pre>" + html.escape(rep.read_text(errors="replace")) + "</pre>")
    # Sessions.
    summ = read_csv(folder / "history" / "sessions.csv")
    if summ:
        rows = [(s["session"], utc(s["utc_start"]), f'{(int(s["utc_end"]) - int(s["utc_start"])) // 60} min', s["rows"],
                 s["max_coolant"], s["max_oil"], s["min_voltage"], "yes" if s["regen_hot"] == "1" else "no") for s in summ]
        parts.append("<h2>Sessions</h2>" + table(rows[::-1], ["#", "Start (UTC)", "Length", "Rows", "Max coolant", "Max oil", "Min voltage", "Hot filter"]))
    # Regenerations.
    reg = read_csv(folder / "regen.csv")
    if reg:
        rows = []
        for r in reg[::-1]:
            ev, oc = int(r["evidence"]), int(r["outcome"])
            rows.append((utc(r["utc_start"]), f'{int(r["duration_s"]) // 60} min', f'{float(r["distance_km"]):.1f} km',
                         f'{float(r["max_temp"]):.0f} °C' if float(r["max_temp"]) > -900 else "-",
                         f'{float(r["since_before_km"]):.0f} km' if float(r["since_before_km"]) >= 0 else "-",
                         EVIDENCE[ev] if 0 <= ev < 3 else ev, OUTCOME[oc] if 0 <= oc < 4 else oc))
        parts.append("<h2>Particulate filter regenerations</h2>" +
                     table(rows, ["Start (UTC)", "Duration", "Distance", "Max. temperature", "Counter before", "Evidence", "Outcome"]) +
                     "<p class=n>\"temperature (estimated)\" is a heuristic; \"DDE counter\" means the engine computer's own counter went back.</p>")
    trips = read_csv(folder / "trips.csv")
    if trips:
        rows = [(utc(t["utc_start"]), f'{int(t["duration_s"]) // 60} min', f'{t["distance_km"]} km' + (" (est.)" if t["estimated"] == "1" else ""),
                 t["fuel_l"] if float(t["fuel_l"]) >= 0 else "-", t["max_coolant"], t["min_voltage"], "yes" if t["regen"] == "1" else "no") for t in trips[::-1]]
        parts.append("<h2>Trips</h2>" + table(rows, ["Start (UTC)", "Duration", "Distance", "Fuel L", "Max coolant", "Min voltage", "Regeneration"]))
    # Charts of one session.
    if sessions:
        pick = sessions[-1]
        if a.session is not None:
            want = folder / "history" / f"session-{a.session:04d}.csv"
            if not want.exists():
                sys.exit(f"{want}: not found")
            pick = want
        rows = read_history(pick)
        charts = "".join(svg_chart(rows, k, lab) for k, lab in CHARTS)
        parts.append(f"<h2>{html.escape(pick.name)}: {len(rows)} rows, {utc(rows[0][0]) if rows else '-'} to "
                     f"{utc(rows[-1][0]) if rows else '-'} UTC</h2>" + (charts or "<p>No charted value has data in this session.</p>") +
                     "<p class=n>Gaps are times without a live value; they are never filled in.</p>")
    style = ("body{font:15px/1.45 system-ui,sans-serif;background:#0b0d10;color:#e8eaed;max-width:860px;margin:2em auto;padding:0 1em}"
             "h1{font-size:1.5em}h2{font-size:1.1em;margin-top:2em;border-bottom:1px solid #2a2f36;padding-bottom:.3em}"
             "table{border-collapse:collapse;width:100%;font-size:.9em}td,th{padding:.3em .5em;border-bottom:1px solid #22272e;text-align:left}"
             "th{color:#9aa3ad;font-weight:500}pre{background:#12161c;padding:1em;overflow:auto;font-size:.85em;white-space:pre-wrap}"
             "figure{margin:1em 0;background:#12161c;padding:.5em;border-radius:6px}figcaption{color:#c8ccd2}figcaption span{color:#7d8792;font-size:.85em;margin-left:.5em}"
             "svg{width:100%;height:auto}.l polyline{fill:none;stroke:#6fb4ff;stroke-width:1.6}.l circle{fill:#6fb4ff}.g{stroke:#2a2f36}"
             ".b{background:#3b2f63;color:#e6dcff;padding:.5em .8em;border-radius:6px;font-weight:600}.a{fill:#7d8792;font-size:10px;text-anchor:end}.t{fill:#7d8792;font-size:10px}.e{text-anchor:end}.n{color:#7d8792;font-size:.85em}")
    banner = f'<p class=b>{html.escape(a.note)}</p>' if a.note else ""
    page = (f"<!doctype html><html lang=en><meta charset=utf-8><title>Health Studio report</title><style>{style}</style>"
            f"<h1>Health Studio report</h1><p class=n>Made offline on {time.strftime('%Y-%m-%d %H:%M UTC', time.gmtime())} from "
            f"{html.escape(folder.name)}. Read only; not a diagnosis. Thresholds are generic guidance (docs/data-catalog.md). "
            f"Not a BMW product.</p>{banner}{''.join(parts)}</html>")
    a.output.write_text(page, encoding="utf-8")
    print(f"{a.output}: {len(page)} bytes, {len(sessions)} sessions, {len(reg)} regenerations, {len(trips)} trips")


if __name__ == "__main__":
    main()
