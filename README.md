<!-- SPDX-License-Identifier: MPL-2.0 -->
<p align="center"><img src="release/icon.png" alt="" width="96"></p>

<h1 align="center">NBT Health Studio</h1>

<p align="center">
  <b>Vehicle health, live data, engineering detail and history on the BMW iDrive screen.</b><br>
  An open-source application for <a href="https://github.com/NBTFoundry/manager">NBT Manager</a> on the classic NBT (iDrive 4) and NBT EVO (iDrive 6).
</p>

<p align="center">
  <b>English</b> · <a href="README.zh-CN.md">简体中文</a>
</p>

> **Warning: installing software on a head unit can brick it.** Read the [risk and liability disclaimer](DISCLAIMER.md).
> Health Studio is **read only** by design: it never clears fault codes, codes, flashes or actuates anything. Detailed views and fault reading work **only while parked**.
> Not a BMW product. Not affiliated with or endorsed by BMW AG or NBTFoundry. BMW, iDrive and NBT are trademarks of BMW AG.

<p align="center">
  <img src="docs/screens/en/overview.png" alt="Overview: every system's health at a glance" width="720">
</p>

## What it is

Health Studio turns the iDrive screen into a calm, readable vehicle health console:

- **Overview**: one verdict and eleven systems (engine, cooling, lubrication, air & boost, fuel, electrical, exhaust & DPF, drivetrain, chassis, climate, vehicle), each judged only from **fresh** values. Missing data is shown as *No data*, never as *OK*.
- **Essential**: large, glanceable figures for daily driving: engine speed, coolant, oil, supply voltage, fuel.
- **Advanced**: eight values with ten-minute sparklines and session minimum/maximum, in three sets (engine, diesel, thermal).
- **Systems**: an interactive schematic of intake, turbo, engine, fuel, cooling, lubrication, exhaust, DPF, SCR, electrical, gearbox, chassis and OBD. Select a component to see its values and why it is judged as it is. It is a schematic, not a CAD drawing of your car.
- **Trends**: any value over the last ten minutes, with gaps where no fresh data came.
- **Expert** (parked): every value with its unit, quality (live / calculated / stale / unavailable / not on this car), age, exact source path (e.g. `UDS 22 F405 · DME/DDE 12`, `iDrive car data · engine.temperature`), session statistics and guidance.
- **Fault memory** (parked): emission codes (OBD 03/07) and the stored fault memory of seven control units (UDS 19 02), with ISO 14229 status decoding and a web search per code from the phone. **It never clears.**
- **Trip & service**: the current trip, recent trips, and an oil-service reminder you set yourself.
- **Share report**: a plain-text summary as a **QR code** that any phone camera reads offline, and a Markdown report saved on the head unit.
- **Data sources**: what the car granted and answered: iDrive car data, the diagnostic path (gateway or MOST tunnel), the engine computer's identity and the request rate.
- **Phone page**: through NBT Manager's own companion, the overview, every value with its quality, fault memory with searches, and trips. Local only: no cloud, no account.

Seven languages (English, 简体中文, Deutsch, Français, Italiano, Español, 日本語), NBT Manager's BMW, MINI and Supra themes, metric and imperial units, bar/kPa/psi, day and night.

| Essential (motorway) | Advanced, diesel set during a DPF regeneration |
| --- | --- |
| ![](docs/screens/en/essential-motorway.png) | ![](docs/screens/en/advanced-diesel-regen.png) |
| **Systems** | **Expert** |
| ![](docs/screens/en/systems.png) | ![](docs/screens/en/expert.png) |
| **Fault memory** | **Share report (offline QR)** |
| ![](docs/screens/en/faults.png) | ![](docs/screens/en/report-qr.png) |
| **Stale data is greyed and labelled** | **Locked while moving** |
| ![](docs/screens/en/essential-stale.png) | ![](docs/screens/en/locked-while-moving.png) |

Every picture is drawn by the application's own code from its **simulated drive** (`make shots`) and says DEMO. The real desktop window is in [docs/screens/desktop-app-gl.png](docs/screens/desktop-app-gl.png), and through the classic NBT's CPU-frame path in [desktop-app-cpu-frames.png](docs/screens/desktop-app-cpu-frames.png). No picture shows a real car.

## Where the data comes from

| Source | Through | What | Notes |
| --- | --- | --- | --- |
| iDrive car data (CDS) | NBT Manager capability `car-data` | rpm, coolant and oil temperature, torque, speed, gear, odometer, parking brake, battery charge, fuel and range, outside temperature, TPMS status, engine info | 13 names, no VIN, no position. Formats come from NBT EVO firmware; on the classic NBT they are **unverified**. |
| Engine computer, standard values | NBT Manager capability `diag`, UDS `22 F4xx` or OBD mode 01 | load, boost (MAP − baro), boost target, MAF, rail pressure, fuel rate, EGT, DPF pressure and temperatures, supply voltage, MIL and code count, and more | **Capability discovery**: only values listed in the engine computer's support bitmaps are requested. |
| Engine computer, manufacturer values | the same, `22` | DPF distance since and between regenerations, DPF inlet temperature, boost target (DDE 7.x incl. N57); 8HP oil temperature | Documented upstream (nf-gauges). **Experimental**: asked once, dropped for good when the unit says no. |
| Definition files | NBT Manager capability `files` (CSV from the phone) | anything else, e.g. IBS battery values | nf-gauges' CSV format, so one file serves both apps. |
| Fault memory | `diag`, UDS `19 02 0D`, OBD `03`/`07` | DME/DDE 12, EGS 18, VTG 19, DSC 29, CAS/FEM 40, KOMBI 60, IHKA 78 | Parked only. Codes and status are shown; BMW's fault texts are not public and not included. |

The full catalog, with units, thresholds and where each comes from, is in [docs/data-catalog.md](docs/data-catalog.md).

## Support and verification

Verification levels: **D** = desktop with simulated data · **B** = built for the head unit, checked by the SDK's `check_module.py`, signed and verified by NBT Manager's `nbt-verify` · **V** = QNX VM · **C** = in a car.

| Head unit | Package | D | B | V | C |
| --- | --- | --- | --- | --- | --- |
| NBT, iDrive 4, x86 (`NBT_…`), e.g. F10/F11 LCI with Navigation Professional | `healthstudio-0.1.0-x86.nbt` | ✅ (CPU-frame path) | ✅ | — | — |
| NBT EVO, iDrive 6, ARMv7 (`NBTevo_…`) | `healthstudio-0.1.0.nbt` | ✅ | ✅ | — | — |
| EntryNav2 | not packaged | — | — | — | — |

| Feature | D | B | C | Depends on |
| --- | --- | --- | --- | --- |
| Overview, Essential, Advanced, Systems, Trends, Expert | ✅ | ✅ | — | the data below |
| Data quality: live / calculated / stale / unavailable / not on this car | ✅ unit and launch tests | ✅ | — | |
| Driving lock (details only when parked; unknown speed is never "parked") | ✅ unit tests, screenshot | ✅ | — | a speed source |
| iDrive car data | simulated | ✅ | — | NBT Manager with `car-data`; names on NBT unverified |
| Standard engine values (22 F4xx / OBD 01) | simulated; decoder unit-tested | ✅ | — | NBT Manager with the bridge 1.26 runner; a route to the DME (gateway with ENET in the OBD port, or the MOST tunnel) |
| DDE manufacturer values (DPF regeneration) | simulated | ✅ | — | the same, with the DDE index recognised |
| Fault memory read (never clear) | simulated; parser unit-tested | ✅ | — | the same |
| Phone page (companion) | builds; not run without a phone | ✅ | — | NBT Manager 0.8.0 or later, a paired phone |
| QR report, history, trips, oil reminder | ✅ | ✅ | — | |
| Split screen / iDrive status bar | — | — | — | Not offered by the SDK on NBT. NBT Manager's **status line** is used instead (`OK 92C 14.1V`). |

Nothing has run in a car yet. [docs/compatibility.md](docs/compatibility.md) lists what each unit and model is known or expected to give, and [docs/car-validation.md](docs/car-validation.md) gives the steps for a first, safe test.

## Quick start (desktop, no car)

```sh
git clone <this repository> nbt-health-studio && cd nbt-health-studio
tools/dev.sh bootstrap        # NBTFoundry SDK + manager at the pinned commits, the NBT toolchain
tools/dev.sh image            # macOS/Windows: the Docker image for the Linux desktop build
tools/dev.sh test             # desktop build, 260 unit checks, 16 launch/policy/package tests
tools/dev.sh shots            # docs/screens/*.png from the simulated drive
tools/dev.sh run demo-parked  # the app in a window (Linux X11, or XQuartz on macOS)
```

Keys on the desktop: arrows = tilt, Return = push, Backspace = BACK, Tab = OPTION, Escape = quit.
Simulated sources (setting `source`, or `NBT_SETTING_SOURCE`): `demo`, `demo-parked`, `demo-warning`, `demo-nodata`, plus `demo-stale` and `demo-cardata` for tests.

## Install on the head unit

You need NBT Manager installed and working on the head unit ([NBTFoundry install guide](https://nbtfoundry.github.io/install.html)), and the head unit coded for apps. **Park first. Do not install while driving.**

1. Build and sign (or take a release): `tools/dev.sh modules && tools/dev.sh package ~/.nbt/your-key.pem`. The packages land in `dist/`:
   - classic NBT (e.g. F11 LCI): `healthstudio-0.1.0-x86.nbt`
   - NBT EVO: `healthstudio-0.1.0.nbt`
2. Until NBTFoundry's catalog signs it, add your developer key once. Copy `release/developer-public.pem` (or your own) to the phone; in the NBT Manager app go to Car › Manage › Developer keys › Pick a key file, then confirm the same fingerprint on the car.
3. Open App Manager on the car (NBT: MENU › Multimedia › App Manager), send the `.nbt` from the NBT Manager phone app and approve the install on the car screen.
4. NBT Manager runs a health check (no screen) before it lists the app. Start it from App Manager.

**Uninstall:** remove Health Studio in NBT Manager (phone app or car screen). This also deletes its data on the head unit: history, trips, service mark and reports.
**Roll back:** install the older package the same way. NBT Manager accepts an application at any sequence, older ones included.
**Nothing else changes:** Health Studio adds no plugin, coding, service or startup entry of its own. NBT Manager owns installation.

## Settings

Change these in the NBT Manager phone app. Most apply live; the data source applies at the next start.

| Setting | Choices |
| --- | --- |
| Data source | `auto` (iDrive car data + diagnostics), `cardata` (no diagnostic requests at all), `demo`, `demo-parked`, `demo-warning`, `demo-nodata` |
| Units; boost pressure in | metric/imperial; bar/kPa/psi |
| Start with; Advanced set | overview/essential/advanced; engine/diesel/thermal |
| Display | auto/day/night |
| Diagnostic requests | `gentle` (2/s, 1/s while moving) or `normal` (4/s, 2/s while moving) |
| Oil service every km; keep history; manufacturer values; debug log | |

## Privacy and safety

- Everything stays on the head unit, in the app's private folder. Nothing is sent anywhere: no VIN, no position, no account, no cloud ([docs/privacy.md](docs/privacy.md)).
- The signed package can only ask NBT Manager for reads: the `read` and `codes` classes, never `clear`, `control` or `drive`. The source builds only `22`, `01`, `03`, `07` and `19` requests, and tests enforce both ([docs/safety.md](docs/safety.md)).
- It sends few requests a second, fewer while moving, and backs off when another tester is connected.

## FAQ

**Does it need extra hardware?** No. It uses what the head unit can read through NBT Manager. Whether the engine computer answers without an ENET cable in the OBD port depends on the car (MOST tunnel). iDrive car data does not need one.

**Why do some values say "Not on this car"?** The engine computer reported that it has no such value. Health Studio asks; it never assumes.

**Why is Expert locked?** The car is moving, or its speed is unknown. Details are for parked use only.

**Can it clear my fault codes?** No, both by design and by its signed policy. Use a proper diagnostic tool, parked, if you need to.

**Does it replace ISTA or a workshop?** No. Thresholds are generic guidance, not BMW specifications. Trust the car's own warnings.

**Will a firmware update remove it?** Follow NBT Manager's advice: remove NBT Manager before a BMW firmware update and reinstall it afterwards.

## Documentation

[Architecture](docs/architecture.md) · [ADRs](docs/adr/) · [Data catalog](docs/data-catalog.md) · [Compatibility](docs/compatibility.md) · [Car validation](docs/car-validation.md) · [Development](docs/development.md) · [Release](docs/release.md) · [Community catalog submission](docs/community-submission.md) · [Engineering log](docs/engineering-log.md) · [Agent guide](docs/agent-guide.md) · [User guide](docs/user-guide.md)

Project: [CHANGELOG](CHANGELOG.md) · [ROADMAP](ROADMAP.md) · [CONTRIBUTING](CONTRIBUTING.md) · [SECURITY](SECURITY.md) · [ACKNOWLEDGMENTS](ACKNOWLEDGMENTS.md) · [AGENTS](AGENTS.md)

## License

Copyright (c) 2026 NBT Health Studio contributors. Licensed under the **Mozilla Public License 2.0** ([LICENSE](LICENSE)). Portions are adapted from [NBTFoundry/template](https://github.com/NBTFoundry/template) (MPL-2.0). Third-party components keep their own licences: LVGL (MIT), Montserrat and Noto Sans CJK (OFL-1.1), picolibc (BSD-style), the NBT App SDK (MPL-2.0) and others, all listed in [legal/NOTICE.txt](legal/NOTICE.txt). See [ACKNOWLEDGMENTS.md](ACKNOWLEDGMENTS.md).
