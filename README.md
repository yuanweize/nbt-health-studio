<!-- SPDX-License-Identifier: MPL-2.0 -->
<p align="center"><img src="release/icon.png" alt="" width="96"></p>

<h1 align="center">NBT Health Studio</h1>

<p align="center">
  <b>Vehicle health, live data, engineering detail and history on the BMW iDrive screen.</b><br>
  An open-source application for <a href="https://github.com/NBTFoundry/manager">NBT Manager</a> on the classic NBT (iDrive 4) and NBT EVO (iDrive 6).
</p>

<p align="center">
  <b>English</b> · <a href="README.zh-CN.md">简体中文</a> · <a href="docs/locales/de.md">Deutsch</a> · <a href="docs/locales/fr.md">Français</a> · <a href="docs/locales/it.md">Italiano</a> · <a href="docs/locales/es.md">Español</a> · <a href="docs/locales/ja.md">日本語</a> · <a href="docs/locales/cs.md">Čeština</a> · <a href="docs/locales/pt.md">Português</a> · <a href="docs/locales/ko.md">한국어</a> · <a href="docs/locales/pl.md">Polski</a> · <a href="docs/locales/ru.md">Русский</a> · <a href="docs/locales/zh-TW.md">繁體中文</a>
</p>

[Language coverage: application UI vs. documentation](docs/locales/README.md)

<p align="center">
  <a href="https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1"><b>Community beta v0.4.1</b></a> · <a href="https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.1">Developer pre-release</a> ·
  <a href="#demo-video">Demo video</a> ·
  <a href="docs/user-guide.md">User guide</a>
</p>

> **Warning: installing software on a head unit can brick it.** Read the [risk and liability disclaimer](DISCLAIMER.md).
> Health Studio is **read only** by design: it never clears fault codes, codes, flashes or actuates anything. Detailed head-unit views and active fault reading work **only while parked**. The opted-in passenger phone page can show existing read-only values while moving.
> An independent project, not a BMW product. The NBTFoundry community signed and published v0.4.1 as a beta; this is not BMW endorsement or physical-vehicle validation. BMW, iDrive and NBT are trademarks of BMW AG.

<p align="center">
  <img src="docs/screens/v0.4.0/en/overview.png" alt="Overview: every system's health at a glance" width="720">
</p>

## Demo video

**v0.4.0 · Actual desktop SDK recording · Simulated vehicle data · 20 sec · Silent**

https://github.com/user-attachments/assets/918f7cea-bf75-4c37-be4e-f4dfb0eba06b

The recording shows the new instrument and actual parked consent. The final evidence card displays real Companion protocol responses from the desktop simulation; it is **not** a Manager phone UI mockup or a physical-car test.

[Download MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.4.0/healthstudio-0.4.0-demo-en.mp4) · [中文演示](README.zh-CN.md#演示视频) · [Media archive](https://github.com/yuanweize/nbt-health-studio/issues/1#issuecomment-8042517871) · [Earlier v0.3.0 full demo](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-en.mp4)

## Maintenance update v0.4.1

Each of the three summary CSVs retains the most recent 256 valid, complete rows. Normal legacy files migrate automatically and older records are retired; a severely damaged file that cannot be safely migrated is preserved. The UI and read-only permissions are unchanged. See [release verification](docs/evidence/release-0.4.1.md) and [the community release](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1).

## What's new in v0.4.0

A speed-first, motorsport-inspired interface with precise RPM graduations, distinct gear and health status, and a dimmed night variant. The optional passenger diagnostics mode is off until explicitly enabled while parked. The head-unit parked-only detail and active fault-reading restrictions remain unchanged. The paired Manager phone page groups the existing read-only catalog by 12 systems, with quality and source details; no additional diagnostic requests or mobile background service.

| Current Essential (simulated) | Parked consent (simulated) |
| --- | --- |
| ![New instrument](docs/screens/v0.4.0/en/essential-motorway.png) | ![Opt-in](docs/screens/v0.4.0/en/developer-opt-in.png) |

[Night instrument](docs/screens/v0.4.0/night-en/essential-motorway.png) · [Verification and review](docs/evidence/hmi-developer-v0.4.0.md)

## Interface gallery

These are the v0.4.0 English screens drawn by the app itself (`make shots`), marked DEMO and using simulated vehicle data, not concept mockups. Open any image to enlarge it. Detailed diagnostic views are parked-only.

| Overview: SCR fitted but not monitored, Electrical partly checked | Overview with findings |
| --- | --- |
| ![Coverage-aware overview](docs/screens/v0.4.0/en/overview-standard.png) | ![Overview with findings](docs/screens/v0.4.0/en/overview-warning.png) |
| **Battery & charging** | **Diesel aftertreatment** |
| ![Battery and charging](docs/screens/v0.4.0/en/battery.png) | ![Diesel aftertreatment](docs/screens/v0.4.0/en/diesel.png) |
| **Essential during a regeneration** | **Systems** |
| ![Essential view with regeneration](docs/screens/v0.4.0/en/essential-regen.png) | ![Vehicle system schematic](docs/screens/v0.4.0/en/systems-standard.png) |
| **Advanced, diesel set** | **Trends with guidance** |
| ![Advanced diesel parameters](docs/screens/v0.4.0/en/advanced-diesel-regen.png) | ![Trends with guidance](docs/screens/v0.4.0/en/trends.png) |
| **A fault explained** | **Data sources and profile** |
| ![Fault explanation](docs/screens/v0.4.0/en/faults-explain.png) | ![Data sources and profile](docs/screens/v0.4.0/en/sources.png) |
| **Stale data is greyed and labelled** | **Locked while moving** |
| ![Stale data visibly marked](docs/screens/v0.4.0/en/essential-stale.png) | ![Detailed view locked while moving](docs/screens/v0.4.0/en/locked-while-moving.png) |

Actual desktop windows: [GL window](docs/screens/desktop-app-gl.png) · [Classic NBT CPU-frame path](docs/screens/desktop-app-cpu-frames.png). The demonstration uses the iDrive-controller socket (`tools/dev.sh demo`) to show a motorway drive with DPF regeneration, followed by the parked views. **No real-car or QNX VM verification yet.**

## What it is

Health Studio turns the iDrive screen into a calm, readable vehicle health console:

- **Overview**: a health verdict that **states its coverage** ("No findings in what was checked · 10/12") and twelve systems (engine, air & boost, fuel, cooling, lubrication, exhaust & DPF, SCR / AdBlue, electrical, drivetrain, chassis, climate, vehicle). Each tile says *Checked OK*, *Partly checked*, *Stale*, *No data*, *Not monitored* or a finding, by colour **and** shape, with a coverage bar: a system is never shown as checked when its key values are missing.
- **Essential**: large, glanceable figures for daily driving: a tacho with red zone, gear and speed, coolant, oil, voltage, fuel; a badge while the particulate filter regenerates.
- **Advanced**: eight values with sparklines, session min/max and guidance marks, in five sets (engine, diesel, thermal, electrical, SCR). Push for the next set.
- **Battery & charging** (parked): state of charge and health, charge state (*measured* from the battery sensor's current, or *estimated* from the voltage), current, temperature, alternator load, the session's lowest voltage and a ten-minute voltage chart with its bands.
- **Diesel aftertreatment** (parked): particulate filter load (the DDE's own, or the share of its usual interval), regeneration state, the last regenerations with their evidence (DDE counter, DDE flag or temperature estimate), and the SCR / AdBlue tank, range, temperature, pressure and NOx reduction where a source gives them.
- **Systems**: a flow schematic (outside air → intake → turbo → engine → exhaust → DPF → SCR; fuel, cooling, battery, oil, gearbox → chassis) with status per component and a detail panel with the evidence for what is fitted. A schematic, not a drawing of your car.
- **Trends**: any value over ten minutes, gaps where no fresh data came, guidance limits as dashed lines, the trend of the last five minutes.
- **Expert** (parked): every value with its unit, quality (live / calculated / stale / unavailable / not on this car / replayed), age, exact source path (e.g. `UDS 22 F405 · DME/DDE 12`), session statistics and guidance.
- **Fault memory** (parked): emission codes (OBD 03/07) and the stored fault memory of seven control units (UDS 19 02), each with an **explanation**: meaning and its evidence, the status in words, the system concerned and where to check, never "replace this part". **It never clears.**
- **Trip, history & maintenance**: the current trip, trips, recorded sessions and regenerations; the oil-service and brake-fluid reminders. They are **your own marks**, never presented as BMW's Condition Based Service, which the head unit does not give to applications.
- **Share report**: a plain-text summary as an offline **QR code**, and a Markdown report on the head unit; `tools/hs_report.py` turns the app's data folder into an offline HTML report with charts.
- **Data sources**: the vehicle profile and what is fitted on what evidence, what the car granted and answered, the diagnostic path and request rate.
- **Vehicle profiles**: `auto` assumes nothing; `f1x-n57` (F10/F11 with N57); `f11-n57-scr` (an F11 530d xDrive whose workshop tool lists an SCR unit). Discovery on the car adds evidence, never removes a system.
- **Phone page** (NBT Manager's companion): coverage, every value with its quality and trend, diesel, battery, fault memory with explanations and searches, trips and sessions, the vehicle profile. Local only.

Seven languages (English, 简体中文, Deutsch, Français, Italiano, Español, 日本語), NBT Manager's BMW, MINI and Supra themes, metric and imperial units, bar/kPa/psi, day and night.

**Unreleased v0.5.0 candidate:** pinning SDK 0.27.0 and Manager 0.56.0 beta adds six app UI catalogs: Czech, Polish, European Portuguese, Russian, Korean and Traditional Chinese (Taiwan), for 13 languages in total. The six new locales require Manager 0.56.0 or later. They follow Manager's setting, with English fallback. The published v0.4.x releases remain seven-language versions. [Language coverage and verification](docs/locales/README.md). The candidate also refines the motorsport-inspired HMI into a flatter instrument-first design. [Actual before/after](docs/screens/v0.5.0-candidate/before-after-en.png).

## Where the data comes from

| Source | Through | What | Notes |
| --- | --- | --- | --- |
| iDrive car data (CDS) | NBT Manager capability `car-data` | rpm, coolant and oil temperature, torque, speed, gear, odometer, parking brake, battery charge, fuel and range, outside temperature, TPMS status, engine info | 13 names, no VIN, no position. Formats come from NBT EVO firmware; on the classic NBT they are **unverified**. |
| Engine computer, standard values | NBT Manager capability `diag`, UDS `22 F4xx` or OBD mode 01 | load, boost (MAP − baro), boost target, MAF, rail pressure, fuel rate, EGT, DPF pressure and temperatures, supply voltage, MIL and code count, and more | **Capability discovery**: only values listed in the engine computer's support bitmaps are requested. |
| Engine computer, manufacturer values | the same, `22` | DPF distance since and between regenerations, DPF inlet temperature, boost target (DDE 7.x incl. N57); 8HP oil temperature | Documented upstream (nf-gauges). **Experimental**: asked once, dropped for good when the unit says no. |
| Engine computer, SCR standard values | the same, PID `85` / `9B` | AdBlue level | Only where the bitmap lists them (rare on EU cars); only the level byte is decoded. |
| Definition files | NBT Manager capability `files` (CSV from the phone) | anything else: AdBlue temperature/pressure/heater/NOx, IBS current/health/temperature, DPF load | nf-gauges' CSV format. `examples/definitions/scr-ibs-template.csv` has the lines with placeholders: identifiers must be verified by the owner. |
| Fault memory | `diag`, UDS `19 02 0D`, OBD `03`/`07` | DME/DDE 12, EGS 18, VTG 19, DSC 29, CAS/FEM 40, KOMBI 60, IHKA 78 | Parked only. Codes and status are shown; BMW's fault texts are not public and not included. |

The full catalog, with units, thresholds and where each comes from, is in [docs/data-catalog.md](docs/data-catalog.md).

## Support and verification

Verification levels: **D** = desktop with simulated data · **B** = built for the head unit, checked by the SDK's `check_module.py`, signed and verified by NBT Manager's `nbt-verify` · **V** = QNX VM or the [NBTFoundry simulator](https://github.com/NBTFoundry/simulator) (both need a licensed QNX SDP 6.5; the simulator also an x86-64 Linux PC and your own firmware: not available to this project yet) · **C** = in a car.

| Head unit | Package | D | B | V | C |
| --- | --- | --- | --- | --- | --- |
| NBT, iDrive 4, x86 (`NBT_…`), e.g. F10/F11 LCI with Navigation Professional | `healthstudio-0.4.1-x86.nbt` | ✅ (CPU-frame path) | ✅ | Maintainer simulator | — |
| NBT EVO, iDrive 6, ARMv7 (`NBTevo_…`) | `healthstudio-0.4.1.nbt` | ✅ | ✅ | Maintainer simulator | — |
| EntryNav2 | no separate package | — | — | Maintainer simulator | — |

| Feature | D | B | C | Depends on |
| --- | --- | --- | --- | --- |
| Overview, Essential, Advanced, Battery, Diesel, Systems, Trends, Expert | ✅ | ✅ | — | the data below |
| Coverage-aware health, vehicle profiles | ✅ unit tests, screenshots | ✅ | — | |
| Regeneration tracking | ✅ unit tests (counter, temperature, interrupted) | ✅ | — | DDE counter `44BF` or DPF temperatures |
| SCR / AdBlue, IBS values | simulated only | ✅ | — | definition files with verified identifiers (or PID 85/9B for the level) |
| Desktop replay, offline HTML report | ✅ launch test; tool run on a simulated data folder | — | — | |
| Data quality: live / calculated / stale / unavailable / not on this car | ✅ unit and launch tests | ✅ | — | |
| Driving lock (details only when parked; unknown speed is never "parked") | ✅ unit tests, screenshot | ✅ | — | a speed source |
| iDrive car data | simulated | ✅ | — | NBT Manager with `car-data`; names on NBT unverified |
| Standard engine values (22 F4xx / OBD 01) | simulated; decoder unit-tested | ✅ | — | NBT Manager with the bridge 1.26 runner; a route to the DME (gateway with ENET in the OBD port, or the MOST tunnel) |
| DDE manufacturer values (DPF regeneration) | simulated | ✅ | — | the same, with the DDE index recognised |
| Fault memory read (never clear) | simulated; parser unit-tested | ✅ | — | the same |
| Phone page (companion) | builds; not run without a phone | ✅ | — | NBT Manager 0.8.0 or later, a paired phone |
| QR report, history, trips, oil and brake-fluid reminders | ✅ | ✅ | — | brake fluid: the head unit's clock |
| Split screen / iDrive status bar | — | — | — | Not offered by the SDK on NBT. NBT Manager's **status line** is used instead (`NO FINDING 10/12`, or `CHECK 92C 12.0V` with a finding). |

The [NBTFoundry maintainer confirmed](https://github.com/NBTFoundry/community-apps/pull/33#issuecomment-8063228804) community v0.4.1 installation, startup, rendering and closing on NBT, NBT EVO and EntryNav2 in their simulator. This is limited external V evidence, not an ECU, paired-phone or real-car test. Local verification is recorded per release in [docs/evidence/](docs/evidence/); the CI workflow is in place but has not run on this repository yet. Nothing has run in a car yet. [docs/compatibility.md](docs/compatibility.md) lists what each unit and model is known or expected to give, and [docs/car-validation.md](docs/car-validation.md) gives the steps for a first, safe test.

## Quick start (desktop, no car)

```sh
git clone https://github.com/yuanweize/nbt-health-studio && cd nbt-health-studio
tools/dev.sh bootstrap        # NBTFoundry SDK + manager at the pinned commits, the NBT toolchain
tools/dev.sh image            # macOS/Windows: the Docker image for the Linux desktop build
tools/dev.sh test             # desktop build and automated core, integration, policy and package checks
tools/dev.sh shots            # docs/screens/*.png from the simulated drive
tools/dev.sh run demo-parked  # the app in a window (Linux X11, or XQuartz on macOS)
tools/dev.sh demo             # the demo videos (en, zh) into dist/
```

Keys on the desktop: arrows = tilt, Return = push, Backspace = BACK, Tab = OPTION, Escape = quit.
Simulated sources (setting `source`, or `NBT_SETTING_SOURCE`): `demo`, `demo-parked`, `demo-std` (what the classic NBT can be expected to give the F11 without definition files), `demo-warning`, plus `demo-nodata`, `demo-stale` and `demo-cardata` for tests.
Replay a recorded session on the desktop: `NBT_HS_REPLAY=path/to/session-0001.csv` with source `demo` (shown as REPLAY). Offline report from a data folder: `python3 tools/hs_report.py <folder> -o report.html`.

## Install on the head unit

You need NBT Manager installed and working on the head unit ([NBTFoundry install guide](https://nbtfoundry.github.io/install.html)), and the head unit coded for apps. **Park first. Do not install while driving.**

1. For ordinary installation or updates select [Health Studio v0.4.1, the NBTFoundry-signed beta](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) in the NBT Manager phone app’s Apps tab. No developer key is required. If downloading a package manually, verify the release checksums: `shasum -a 256 -c SHA256SUMS --ignore-missing`.
   - classic NBT (e.g. F11 LCI, `NBT_…` software): `healthstudio-0.4.1-x86.nbt`
   - NBT EVO (`NBTevo_…`): `healthstudio-0.4.1.nbt`
2. For independent development testing only, download the [developer-signed pre-release](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.1) with its own checksums and public key, or build/sign locally: `tools/dev.sh modules && tools/dev.sh package ~/.nbt/your-key.pem` (into `dist/`). Add its developer key once. Copy `release/developer-public.pem` (or your own) to the phone; in the NBT Manager app go to Car › Manage › Developer keys › Pick a key file, then confirm the same fingerprint on the car.
3. Open App Manager on the car (NBT: MENU › Multimedia › App Manager), send the `.nbt` from the NBT Manager phone app and approve the install on the car screen.
4. NBT Manager runs a health check (no screen) before it lists the app. Start it from App Manager.

**Uninstall:** remove Health Studio in NBT Manager (phone app or car screen). This also deletes its data on the head unit: history, trips, service mark and reports.
**Roll back:** stay on the same signing channel. Community 0.4.1 sequence 4001 follows community 0.4.0 sequence 4000; the developer-signed 0.4.1 sequence 5 is not a direct upgrade from the community package. Update community installs through Apps and do not uninstall just to upgrade (that deletes data). For developer-channel installations, the [0.3.0 developer release](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.3.0) keeps its packages. With **NBT Manager 0.55.0 or later**, send the older package from the phone the same way and approve it on the car. Older managers refuse it from the phone ("not newer than the installed", fixed upstream in 0.55.0, commit `0d7cd85`): remove Health Studio first, which deletes its data, then install 0.3.0. The v0.4.0 local developer-mode preference is ignored by v0.3.0.
**Nothing else changes:** Health Studio adds no plugin, coding, service or startup entry of its own. NBT Manager owns installation.

## Settings

Change these in the NBT Manager phone app. Most apply live; the data source applies at the next start.

| Setting | Choices |
| --- | --- |
| Data source | `auto` (iDrive car data + diagnostics), `cardata` (no diagnostic requests at all), `demo`, `demo-parked`, `demo-std`, `demo-warning` |
| Vehicle profile | `auto` (no assumptions), `f1x-n57`, `f11-n57-scr` |
| Units; boost pressure in | metric/imperial; bar/kPa/psi |
| Start with; Advanced set | overview/essential/advanced; engine/diesel/thermal/electrical/scr |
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
