<!-- SPDX-License-Identifier: MPL-2.0 -->
# Changelog

All notable changes. Format: [Keep a Changelog](https://keepachangelog.com/en/1.1.0/); versions: [SemVer](https://semver.org/).

## [Unreleased]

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
