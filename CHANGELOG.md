<!-- SPDX-License-Identifier: MPL-2.0 -->
# Changelog

All notable changes. Format: [Keep a Changelog](https://keepachangelog.com/en/1.1.0/); versions: [SemVer](https://semver.org/).

## [Unreleased 0.5.0]

### Added
- Six full application UI catalogs (Czech, Polish, European Portuguese, Russian, Korean and Traditional Chinese/Taiwan), with 399 keys each and 13 languages in total.
- Pin official SDK 0.27.0 and Manager 0.56.0 beta; use the SDK language IDs without a local override. The new languages need Manager 0.56.0+.
- Generate application-specific Hangul and Traditional Chinese CJK font faces, retain the SDK Latin/Cyrillic font, and test complete catalog parity, byte limits, placeholders, actual localized Companion launch and unknown-code fallback.
- Translation drafts welcome native review. No new diagnostic requests, permissions, vehicle operations or changes to history retention.
- Flat motorsport-inspired header, Overview and Essential telemetry polish: calm healthy panels, thin coverage/data strips, distinct finding and focus treatment, and separate numerical gear display. Existing interaction and safety policy unchanged.

## [0.4.1] - 2026-12-24

### Fixed
- Bound local trip, regeneration and finished-session summary CSVs to the latest 256 valid, complete rows each. Upgrade compacts legacy files in place with atomic replacement, preserves chronological append order even without a valid clock, and reads only recent rows for the UI. A severely damaged file beyond the 1 MiB scan budget is preserved rather than silently discarded.

## [0.4.0] - 2026-12-24

### Added
- Optional developer diagnostics for passengers, initially disabled until explicit consent. The parked head-unit prompt and Sources setting offer Enable, Keep off and Later; an explicit choice is stored locally, Later is not. The paired Manager phone page offers the same settings only while parked.
- Developer phone page: system categories, paged existing signal catalog, data quality, stable key, unit and source. No additional polling, ECU requests or permissions. Phone can show previously enabled diagnostics while the vehicle is moving; head-unit detail locks remain unchanged.
- The Companion protocol exposes a page while Health Studio is running. It does not expose a native background phone app, free-text search or a separate always-on vehicle service.

### Changed
- Speed-first Essential instrument, numeric RPM scale and gear, subtle motorsport-inspired bezel, blue telemetry and clear health warnings. No vehicle-specific redline or shift-light claim.
- More distinct warning/critical Overview borders and clearer stale/unavailable states.

## [0.3.0] - 2026-12-24

First public pre-release. Desktop-tested with simulated data; built, signed with the developer key and verified for both head units; **not yet run in a QNX VM, the NBTFoundry simulator or a car**. 0.2.0 stays the rollback.

### Added
- **Maintenance:** a brake-fluid reminder beside the oil service: mark the change on the car (parked, with the head unit's clock set); Trip & history and the phone show when it was changed and when generic two-year guidance says it is due. Both are the owner's marks, labelled as such: BMW's Condition Based Service data is not offered to applications and is not imitated. `service.txt` gains a `brake` line; older files still load.
- **Demo videos** of the real desktop application, driven through the controller socket as NBT Manager drives it (`tools/record_demo.py`, `tools/dev.sh demo`): a motorway drive with a regeneration, then every view parked. English and Chinese.
- `NBT_HS_DEMO_AT` (desktop only): start the simulated drive part-way, for demonstrations.

### Changed
- **HMI layout pass** (checked in every English and Chinese picture): the tier is an outlined pill after the title; the tacho is smaller with gear and speed below the ring, clear of its ends and ticks, and four digits clear of the ring; the particulate-filter dial is larger with its figure inside; the overview legend is packed after its text; the coverage bar sits on each tile's bottom edge.
- Texts that were cut: the battery-sensor note, the regeneration evidence ("estimated"), "Health" without a value, the fault count ("Entries: 1 · units answering: 3", no "1 entries"); shorter voltage-band note in five languages.
- Demo drive: the alternator's low-voltage phases are long (50 s in 150 s), as with BMW's intelligent alternator control, instead of a 6-second square wave.
- Release workflow: started by hand on a tag; this repository holds no signing key (docs/release.md).

### Verification
- 429 core checks; 17 launch/policy/safety/package/notice tests; 9 launches under ASan/UBSan; no static constructors; both modules `check_module.py` OK; both packages `nbt-verify` OK.

## [0.2.0] - 2026-12-24

Desktop-tested with simulated data; built, signed and verified for both head units; **not yet run in a car**. 0.1.0's packages stay in `dist/` as the rollback.

### Fixed
- **Vehicle facts:** 0.1.0 said the F11 530d (11/2013) has no SCR. The owner's ISTA+ control-unit tree lists an SCR unit; the claim is withdrawn and the car's profile says SCR fitted (evidence: workshop tool).
- **Overview overstated health:** "All monitored systems OK" appeared with a single live value per system. Health now states coverage; only fully checked systems are green (ADR 0009).
- Truncated names on Overview, Systems and tiles (short names, new layouts).

### Added
- Vehicle profiles with evidence and capability discovery (`profile` setting: auto, f1x-n57, f11-n57-scr); discovery never concludes "not fitted"; unknown unit addresses never asked (ADR 0008).
- Coverage per system (key value slots) and statuses: Checked OK, Partly checked, Stale, No data, Not monitored, Not reported, Not fitted, Note, Attention, Critical; counts in the verdict, status line, QR summary, report and phone page.
- Views **Battery & charging** (state of charge, health, charge state measured or estimated, current, temperature, alternator load, session low, voltage chart with bands) and **Diesel aftertreatment** (DPF load or share of the usual interval, regeneration state, last regenerations, AdBlue tank, range, temperature, pressure, NOx reduction).
- SCR / AdBlue as a system; 12 values (AdBlue temperature, pressure, heater, range; NOx before/after SCR; battery temperature and sensor voltage; alternator load; DPF load; DPF regeneration; fuel temperature); AdBlue level from standard PIDs 85/9B where offered.
- Regeneration tracking (DDE flag, DDE counter, temperature estimate), `regen.csv`, history in Trip & history, the report and the phone.
- Session summaries (`history/sessions.csv`); Trip & history lists trips, sessions and regenerations.
- Fault explanations: meaning with evidence (a small list of generic SAE codes; groups otherwise; BMW unit codes not decoded), status in words, the system concerned, where to check.
- Desktop replay of a recorded session (`NBT_HS_REPLAY`), shown as REPLAY; `tools/hs_report.py` for an offline HTML report with charts.
- Phone page tabs: Overview (coverage), Live (with trends), Diesel, Battery, Fault memory (explanations), Trip & history, Vehicle profile.
- HMI: three tiers in the header; coverage banner; status icons by shape and colour; flow-lane schematic; tacho ticks and red zone; regeneration badge while driving; guidance marks on bars and dashed limits on charts; 5-minute trends.
- Demo scenario `demo-std` (what the classic NBT can be expected to give the F11 without definition files); Advanced sets electrical and SCR.
- `examples/definitions/scr-ibs-template.csv`; ADRs 0008, 0009; texts in seven languages (English, Chinese complete; five drafts unreviewed).
- Tests: 424 core checks (was 260); launch tests for all twelve views, the F11 profile, replay and session summaries.

## [0.1.0] - 2026-12-24

First development release. Desktop-tested with simulated data; built, signed and verified for both head units; **not yet run in a car**.

### Added
- Views: Overview, Essential, Advanced (engine, diesel, thermal sets), Systems (schematic), Trends, Expert, Trip & service, Fault memory, Share report (offline QR), Data sources.
- Data: iDrive car data (13 names, no VIN, no position); standard engine values through UDS `22 F4xx` or OBD mode 01 with support-bitmap discovery; experimental DDE 7.x and 8HP identifiers documented by nf-gauges; definition files in nf-gauges' CSV format.
- Fault memory, read only: OBD 03/07 and UDS 19 02 0D from seven control units, ISO 14229 status decoding, parked only.
- Data quality model: live, calculated, stale (with age), unavailable, not on this car, simulated; unknown is never "OK"; stale values are not judged.
- Health rules per system, context-aware supply voltage (engine running vs. at rest), heuristics labelled as such.
- Driving lock: details and fault reading only parked; unknown speed is never parked.
- Phone page through NBT Manager's companion; QR fallback without it.
- Local history (5 s rows, 20 sessions × 1 MiB), trips, oil-service reminder, Markdown report.
- Seven languages, NBT Manager themes, metric/imperial, bar/kPa/psi, day/night.
- Packages: `healthstudio-0.1.0.nbt` (NBT EVO, ARMv7) and `healthstudio-0.1.0-x86.nbt` (NBT, x86).
- Tests: 260 core checks; 16 launch, policy, source-safety, package and notice tests; the same launches under ASan/UBSan.

### Fixed during development
- The live screens were rebuilt empty before every frame: `Surface::bind()` only ever sets its `rebound` flag; the caller now clears it (regression test added).
